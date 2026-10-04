#include <utility>
#include <variant>
#include <vector>

#include <fixture.h>

#include <roo/bind.h>
#include <roo/context.h>
#include <roo/exception.h>
#include <roo/form.h>
#include <roo/runtime/exec_node.h>
#include <roo/runtime/lower.h>

#include <binding/syntax/fixture_namespace.h>

namespace Roo::Proof
{
  namespace Function
  {
    /** DefFixtureForm - proof.syntax.fixture/deffixture */
    SPECIAL_FORM_IMPL(DefFixtureForm,
                      SIG((FN_ARGS((&Type::SYMBOL, DATA), (VARARG, &Type::ANY, NO_EVAL)),
                           EXEC_DISPATCH(&DefFixtureForm::execnode_deffixture))))

    SFORM_LOWER_IMPL(DefFixtureForm)
    {
      auto& elements = ast_node->get_children();
      if (elements.size() < 4 || elements[1]->get_type() != Form::SYMBOL ||
          elements[2]->get_type() != Form::MAP)
      {
        throw RooException("Invalid deffixture form: " + ast_node->to_string());
      }

      if (!ctx.ctx)
      {
        throw RooException("deffixture requires an active lowering context.");
      }

      const size_t body_start = 3;
      sptr_val name = std::get<LiteralNode>(lower_literal(ctx, elements[1])->data).value;

      sptr_ast_node_v body;
      body.reserve(elements.size() - body_start);
      for (size_t i = body_start; i < elements.size(); i++)
      {
        body.push_back(elements[i]);
      }

      auto declaration = rewrite_fixture_declaration(elements[2], body);
      auto parameters = AST::Vector::make({});
      std::shared_ptr<UserFunction> generate_fn =
        create_function("fixture:" + name->to_string(),
                        *ctx.ctx,
                        ctx.ctx->get_current_namespace(),
                        parameters->as<AST::Vector>(),
                        declaration.body);

      uptr_exec_node_v options;
      options.push_back(lower_expr(ctx, declaration.options));
      return std::make_unique<ExecNode>(
        SpecialFormNode(this, {name, Value::executable(generate_fn)}, std::move(options)));
    }

    EXECNODE_BODY(DefFixtureForm, execnode_deffixture)
    {
      if (snode.values.size() != 2 || snode.exec_nodes.size() != 1)
      {
        throw InvocationException("Invalid deffixture execution node.");
      }

      ctx.call("proof.fixture/register-fixture!",
               {snode.values[0], snode.values[1], exec(ctx, *snode.exec_nodes[0])});
      return snode.values.front();
    }

    FixtureBindingForm::FixtureBindingForm(std::string form_name, std::string value_function)
      : SpecialForm(SIG((FN_ARGS((&Type::VECTOR, DATA), (VARARG, &Type::ANY, NO_EVAL)),
                         EXEC_DISPATCH(&FixtureBindingForm::execnode_fixture))))
      , form_name(std::move(form_name))
      , value_function(std::move(value_function))
    {
    }

    UsingCacheFixtureForm::UsingCacheFixtureForm()
      : FixtureBindingForm("using-cache-fixture", "proof.fixture/cache-fixture-value")
    {
    }

    UsingPersistentFixtureForm::UsingPersistentFixtureForm()
      : FixtureBindingForm("using-persistent-fixture",
                           "proof.fixture/persistent-fixture-value")
    {
    }

    SFORM_LOWER_IMPL(FixtureBindingForm)
    {
      auto& elements = ast_node->get_children();
      if (elements.size() < 3 || elements[1]->get_type() != Form::VECTOR)
      {
        throw RooException("Invalid " + form_name + " form: " + ast_node->to_string());
      }

      auto& bind_forms = elements[1]->get_children();
      if (bind_forms.size() < 3 || bind_forms.size() > 4)
      {
        throw RooException("Invalid " + form_name +
                           " binding vector, expected [binding key generator] or "
                           "[binding key generator options]: " +
                           elements[1]->to_string());
      }

      uptr_exec_node_v exec_nodes;
      exec_nodes.reserve(elements.size() + 1);
      exec_nodes.push_back(lower_expr(ctx, bind_forms[1]));
      exec_nodes.push_back(lower_expr(ctx, bind_forms[2]));
      if (bind_forms.size() == 4)
      {
        exec_nodes.push_back(lower_expr(ctx, bind_forms[3]));
      }
      else
      {
        exec_nodes.push_back(lower_literal(ctx, AST::NIL));
      }

      auto bind_node = lower_literal(ctx, bind_forms[0]);
      std::vector<std::pair<std::unique_ptr<LexicalBinding>, uptr_exec_node>> bindings;
      bindings.push_back(
        std::make_pair(LexicalBinding::create(std::get<LiteralNode>(bind_node->data)),
                       lower_literal(ctx, AST::NIL)));

      ctx.push({});
      ctx.add_lexical_binding(*bindings.back().first);
      for (size_t i = 2; i < elements.size(); i++)
      {
        exec_nodes.push_back(lower_expr(ctx, elements[i]));
      }
      ctx.pop();

      return std::make_unique<ExecNode>(
        SpecialFormNode(this, std::move(bindings), std::move(exec_nodes)));
    }

    EXECNODE_BODY(FixtureBindingForm, execnode_fixture)
    {
      if (snode.bind_forms.size() != 1)
      {
        throw InvocationException("Invalid " + form_name + " execution node.");
      }

      const size_t body_start = 3;
      if (snode.exec_nodes.size() < body_start)
      {
        throw InvocationException("Invalid " + form_name + " execution body.");
      }

      sptr_val_v fixture_args;
      fixture_args.reserve(body_start);
      for (size_t i = 0; i < body_start; i++)
      {
        fixture_args.push_back(exec(ctx, *snode.exec_nodes[i]));
      }

      Scope bind_scope;
      snode.bind_forms.front().first->apply(bind_scope,
                                            ctx.call(value_function, fixture_args));
      ctx.push_context(true, bind_scope);

      sptr_val result = Constant::NIL;
      for (size_t i = body_start; i < snode.exec_nodes.size(); i++)
      {
        result = exec(ctx, *snode.exec_nodes[i]);
      }

      ctx.pop_context();
      return result;
    }

    /** UsingFixturesForm - proof.syntax.fixture/using-fixtures */
    SPECIAL_FORM_IMPL(UsingFixturesForm,
                      SIG((FN_ARGS((&Type::ANY, NO_EVAL), (VARARG, &Type::ANY, NO_EVAL)),
                           EXEC_DISPATCH(&UsingFixturesForm::execnode_using_fixtures))))

    SFORM_LOWER_IMPL(UsingFixturesForm)
    {
      return lower_expr(ctx, rewrite_fixture_scope(ast_node));
    }

    EXECNODE_BODY(UsingFixturesForm, execnode_using_fixtures)
    {
      throw InvocationException("using-fixtures must be lowered to lifecycle calls.");
    }
  } // namespace Function

  FixtureNamespace::FixtureNamespace()
    : Roo::Namespace(std::string(NS__PROOF__SYNTAX__FIXTURE))
  {
    set_origin(Namespace::Origin::native());
    store("deffixture", Function::DefFixtureForm::make());
    store("using-fixtures", Function::UsingFixturesForm::make());

    /*!
     * @roo.symbol proof.syntax.fixture/using-cache-fixture
     * @roo.kind special-form
     * @brief Bind an in-process cached fixture value while evaluating a body.
     *
     * The generator runs only when the key is absent from the fixture cache.
     * Options may select stable paths from the generated value.
     *
     * @code
     * (using-cache-fixture [account "account/default" create-account]
     *   (is account))
     * @endcode
     *
     * | Arg     | Description                                                |
     * | ------- | ---------------------------------------------------------- |
     * | binding | Vector of binding, cache key, generator, and optional opts. |
     * | body... | Forms evaluated with the generated value bound.            |
     *
     * @return The value of the final body form.
     * @see proof.fixture/using-persistent-fixture
     * @since 0.1.0
     */
    store("using-cache-fixture", Function::UsingCacheFixtureForm::make());

    /*!
     * @roo.symbol proof.syntax.fixture/using-persistent-fixture
     * @roo.kind special-form
     * @brief Bind a filesystem-backed fixture value while evaluating a body.
     *
     * The generator creates or refreshes a persisted fixture document. Options
     * may control versioning, refresh behavior, and projected paths.
     *
     * @code
     * (using-persistent-fixture
     *   [world "world/default.edn" create-world {:version 1}]
     *   (is world))
     * @endcode
     *
     * | Arg     | Description                                                   |
     * | ------- | ------------------------------------------------------------- |
     * | binding | Vector of binding, relative path, generator, and optional opts. |
     * | body... | Forms evaluated with the persisted value bound.               |
     *
     * @return The value of the final body form.
     * @see proof.fixture/using-cache-fixture
     * @since 0.1.0
     */
    store("using-persistent-fixture", Function::UsingPersistentFixtureForm::make());
  }
} // namespace Roo::Proof
