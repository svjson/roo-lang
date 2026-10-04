#include <fixture.h>
#include <map>
#include <set>
#include <string>
#include <vector>

#include <roo/exception.h>

namespace Roo::Proof
{
  namespace
  {
    struct FixtureSpec
    {
      sptr_ast_node binding;
      sptr_ast_node name;
      sptr_ast_node options;
    };

    sptr_ast_node quoted(const sptr_ast_node& symbol)
    {
      return std::make_shared<AST::QuotedSymbol>(symbol->as<AST::Symbol>().get_identifier());
    }

    FixtureSpec parse_spec(const sptr_ast_node& spec)
    {
      FixtureSpec fixture{spec, spec, AST::NIL};
      if (spec->get_type() != Form::SYMBOL)
      {
        if (spec->get_type() != Form::VECTOR)
        {
          throw RooException("Invalid fixture binding spec: " + spec->to_string());
        }
        const auto& parts = spec->get_children();
        if (parts.size() < 2 || parts.size() > 3)
        {
          throw RooException("Invalid fixture binding spec: " + spec->to_string());
        }
        fixture = {parts[0], parts[1], parts.size() == 3 ? parts[2] : AST::NIL};
      }
      if (fixture.name->get_type() != Form::SYMBOL)
      {
        throw RooException("Expected a fixture name symbol: " + fixture.name->to_string());
      }
      return fixture;
    }

    sptr_ast_node configuration(const sptr_ast_node& form)
    {
      if (form->get_type() != Form::MAP)
      {
        throw RooException("Fixture configuration requires a map: " + form->to_string());
      }
      sptr_ast_node_v configuration;
      const auto& entries = form->get_children();
      for (size_t i = 0; i < entries.size(); i += 2)
      {
        const auto& key = entries[i];
        if (key->get_type() != Form::SYMBOL)
        {
          throw RooException("Invalid fixture configuration binding: " + key->to_string());
        }
        configuration.push_back(quoted(key));
        configuration.push_back(entries[i + 1]);
      }
      return AST::Map::make(configuration);
    }

    void collect_symbols(const sptr_ast_node& form, std::set<std::string>& symbols)
    {
      if (form->get_type() == Form::SYMBOL)
      {
        symbols.insert(form->as<AST::Symbol>().get_identifier());
      }
      if (form->get_type() != Form::LIST && form->get_type() != Form::VECTOR &&
          form->get_type() != Form::MAP)
      {
        return;
      }
      for (const auto& child : form->get_children())
      {
        collect_symbols(child, symbols);
      }
    }
  } // namespace

  static FixtureDeclaration rewrite_scoped_declaration(const sptr_ast_node& options,
                                                 const sptr_ast_node_v& body)
  {
    sptr_ast_node_v rewritten;
    sptr_ast_node_v rewritten_body = body;
    const auto& entries = options->get_children();
    for (size_t i = 0; i < entries.size(); i += 2)
    {
      const auto& key = entries[i];
      auto value = entries[i + 1];
      if (key->get_type() == Form::KEYWORD)
      {
        if (key->has_value("depends-on") || key->has_value("dependencies"))
        {
          throw RooException("Declare fixture dependencies in the producer's parameter vector.");
        }
        if (key->has_value("fixture")) value = configuration(value);
      }
      rewritten.push_back(key);
      rewritten.push_back(value);
    }

    // Only an inline scoped producer has fixture-specific parameter syntax.
    // Literal bodies and computed function results retain ordinary evaluation.
    const auto& producer = body.back();
    if (producer->get_type() == Form::LIST)
    {
      const auto& forms = producer->get_children();
      if (forms.size() >= 3 && forms[0]->get_type() == Form::SYMBOL &&
          (forms[0]->has_value("fn") || forms[0]->has_value("roo/fn")) &&
          forms[1]->get_type() == Form::VECTOR)
      {
        const auto& arguments = forms[1]->get_children();
        for (const auto& argument : arguments)
        {
          if (argument->get_type() == Form::SYMBOL &&
              (argument->has_value("&") || argument->has_value("...")))
          {
            return {rewritten_body, AST::Map::make(rewritten)};
          }
        }
        sptr_ast_node_v parameters;
        sptr_ast_node_v dependencies;
        std::set<std::string> config_bindings;
        std::set<std::string> dependency_bindings;
        std::set<std::string> symbols;
        collect_symbols(producer, symbols);
        if (!arguments.empty())
        {
          parameters.push_back(arguments[0]);
          collect_symbols(arguments[0], config_bindings);
        }
        for (size_t i = 1; i < arguments.size(); ++i)
        {
          const auto fixture = parse_spec(arguments[i]);
          if (fixture.binding->get_type() != Form::SYMBOL)
          {
            throw RooException("Fixture dependency binding must be a symbol: " +
                               fixture.binding->to_string());
          }
          if (config_bindings.count(fixture.binding->as<AST::Symbol>().get_identifier()))
          {
            throw RooException("Fixture dependency binding shadows configuration: " +
                               fixture.binding->to_string());
          }
          const auto& binding = fixture.binding->as<AST::Symbol>().get_identifier();
          if (dependency_bindings.insert(binding).second)
          {
            parameters.push_back(fixture.binding);
          }
          else
          {
            // Repeated requests receive the same instance without redefining
            // the authored lexical binding in Roo's function scope.
            std::string argument = "__proof-fixture-argument" + std::to_string(i);
            while (symbols.count(argument)) argument += "_";
            symbols.insert(argument);
            parameters.push_back(AST::Symbol::make(argument));
          }
          dependencies.push_back(AST::Vector::make(
            {quoted(fixture.binding), quoted(fixture.name), fixture.options}));
        }
        auto function = forms;
        function[1] = AST::Vector::make(parameters);
        rewritten_body.back() = AST::List::make(function);
        rewritten.push_back(AST::Keyword::make("dependencies"));
        rewritten.push_back(AST::Vector::make(dependencies));
      }
    }
    return {rewritten_body, AST::Map::make(rewritten)};
  }

  FixtureDeclaration rewrite_fixture_declaration(const sptr_ast_node& options,
                                                 const sptr_ast_node_v& body)
  {
    using Rewrite = FixtureDeclaration (*)(const sptr_ast_node&, const sptr_ast_node_v&);
    static const std::map<std::string, Rewrite> implementations{
      {"value", [](const sptr_ast_node& options, const sptr_ast_node_v& body) -> FixtureDeclaration {
         return {body, options};
       }},
      {"scoped", rewrite_scoped_declaration}};

    std::string kind = "value";
    const auto& entries = options->get_children();
    for (size_t i = 0; i < entries.size(); i += 2)
    {
      if (entries[i]->get_type() == Form::KEYWORD && entries[i]->has_value("kind"))
      {
        // Computed kinds retain ordinary lowering and resolve at registration.
        if (entries[i + 1]->get_type() != Form::KEYWORD) return {body, options};
        kind = entries[i + 1]->as<AST::Keyword>().get_identifier();
      }
    }
    const auto implementation = implementations.find(kind);
    if (implementation == implementations.end())
    {
      throw RooException("Unknown fixture kind: " + kind);
    }
    return implementation->second(options, body);
  }

  sptr_ast_node rewrite_fixture_scope(const sptr_ast_node& form)
  {
    const auto& elements = form->get_children();
    const bool configured = elements.size() > 1 && elements[1]->get_type() == Form::MAP;
    const size_t fixture_index = configured ? 2 : 1;
    const size_t body_start = fixture_index + 1;
    if (elements.size() <= body_start || elements[fixture_index]->get_type() != Form::VECTOR)
    {
      throw RooException("Invalid using-fixtures form: " + form->to_string());
    }

    std::set<std::string> symbols;
    collect_symbols(form, symbols);
    std::string values_name = "__proof-fixture-values";
    while (symbols.count(values_name)) values_name += "_";
    const auto values = AST::Symbol::make(values_name);

    sptr_ast_node_v requests;
    sptr_ast_node_v bindings;
    sptr_ast_node_v preceding;
    std::set<std::string> names;
    for (const auto& spec : elements[fixture_index]->get_children())
    {
      const auto fixture = parse_spec(spec);
      const bool named = fixture.binding->get_type() == Form::SYMBOL;
      if (named && !names.insert(fixture.binding->as<AST::Symbol>().get_identifier()).second)
      {
        throw RooException("Duplicate fixture binding: " + fixture.binding->to_string());
      }
      const auto binding = named ? quoted(fixture.binding)
                                 : AST::String::make("fixture@" + std::to_string(requests.size()));
      sptr_ast_node_v request{AST::Keyword::make("binding"), binding,
                              AST::Keyword::make("name"), quoted(fixture.name)};
      if (!named)
      {
        request.push_back(AST::Keyword::make("label"));
        request.push_back(AST::String::make(fixture.binding->to_string()));
      }
      if (fixture.options != AST::NIL)
      {
        // Option expressions retain access to preceding lexical bindings.
        const auto options = AST::List::make(
          {AST::Symbol::make("roo/let"), AST::Vector::make(bindings), fixture.options});
        request.push_back(AST::Keyword::make("override"));
        request.push_back(AST::List::make(
          {AST::Symbol::make("roo/fn"), AST::Vector::make({values}), options}));
        request.push_back(AST::Keyword::make("context"));
        request.push_back(AST::Vector::make(preceding));
      }
      requests.push_back(AST::Map::make(request));
      bindings.push_back(fixture.binding);
      bindings.push_back(AST::List::make({AST::Symbol::make("roo/get"), values, binding}));
      preceding.push_back(binding);
    }

    sptr_ast_node_v body{AST::Symbol::make("roo/let"), AST::Vector::make(bindings)};
    body.insert(body.end(), elements.begin() + body_start, elements.end());
    return AST::List::make(
      {AST::Symbol::make("proof.fixture/run"), AST::Vector::make(requests),
       configured ? configuration(elements[1]) : AST::Map::make({}),
       AST::List::make({AST::Symbol::make("roo/fn"), AST::Vector::make({values}),
                        AST::List::make(body)})});
  }
} // namespace Roo::Proof
