#include <fixture.h>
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

    std::vector<FixtureSpec> fixtures;
    std::set<std::string> bindings;
    for (const auto& spec : elements[fixture_index]->get_children())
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
      if (fixture.binding->get_type() == Form::SYMBOL)
      {
        const auto& name = fixture.binding->as<AST::Symbol>().get_identifier();
        if (!bindings.insert(name).second)
        {
          throw RooException("Duplicate fixture binding: " + name);
        }
      }
      fixtures.push_back(fixture);
    }

    sptr_ast_node_v configuration;
    if (configured)
    {
      const auto& entries = elements[1]->get_children();
      for (size_t i = 0; i < entries.size(); i += 2)
      {
        const auto& key = entries[i];
        if (key->get_type() != Form::SYMBOL ||
            bindings.count(key->as<AST::Symbol>().get_identifier()) == 0)
        {
          throw RooException("Unknown fixture configuration binding: " + key->to_string());
        }
        configuration.push_back(quoted(key));
        configuration.push_back(entries[i + 1]);
      }
    }

    // Choose a lexical name absent from the authored forms, including nested scopes.
    std::set<std::string> symbols;
    collect_symbols(form, symbols);
    std::string config_name = "__proof-fixture-config";
    while (symbols.count(config_name))
      config_name += "_";
    const auto config = AST::Symbol::make(config_name);

    sptr_ast_node_v body(elements.begin() + body_start, elements.end());
    for (auto it = fixtures.rbegin(); it != fixtures.rend(); ++it)
    {
      sptr_ast_node_v callback{AST::Symbol::make("roo/fn"),
                               AST::Vector::make({it->binding})};
      callback.insert(callback.end(), body.begin(), body.end());
      const bool named = it->binding->get_type() == Form::SYMBOL;
      const auto binding =
        named ? quoted(it->binding) : AST::String::make(it->binding->to_string());
      const auto options =
        named ? AST::List::make({AST::Symbol::make("roo/get"), config, binding}) : AST::NIL;
      body = {AST::List::make({AST::Symbol::make("proof.fixture/run"),
                               quoted(it->name),
                               it->options,
                               options,
                               binding,
                               AST::List::make(callback)})};
    }

    sptr_ast_node_v scope{AST::Symbol::make("roo/let"),
                          AST::Vector::make({config, AST::Map::make(configuration)})};
    scope.insert(scope.end(), body.begin(), body.end());
    return AST::List::make(scope);
  }
} // namespace Roo::Proof
