#include <scenario.h>
#include <string>
#include <utility>
#include <variant>
#include <vector>

#include <roo/context.h>
#include <roo/exception.h>
#include <roo/form.h>
#include <roo/io/file_system.h>
#include <roo/reader.h>
#include <roo/runtime/comparison.h>
#include <roo/runtime/dict.h>
#include <roo/runtime/exec_node.h>
#include <roo/runtime/lower.h>

#include <binding/syntax_namespace.h>

namespace Roo::Proof
{
  namespace
  {
    std::string assertion_kind(const sptr_ast_node& node)
    {
      if (node->get_type() != Form::LIST)
      {
        return "truthy";
      }

      auto& children = node->get_children();
      if (children.size() == 3 && children[0]->get_type() == Form::SYMBOL)
      {
        const auto& name = children[0]->as<AST::Symbol>().get_identifier();
        if (name == "=") return "equality";
        if (name == "~=") return "approx-equality";
      }
      return "truthy";
    }

    sptr_val record_failure(Context& ctx, const sptr_val& failure)
    {
      return ctx.call("proof.core/record-failure!", failure);
    }

    sptr_val assertion_failure(Context& ctx,
                               const std::string& kind,
                               const std::string& expr,
                               const sptr_val& expected,
                               const sptr_val& actual)
    {
      sptr_val failure =
        ctx.call("proof.assertion/failure",
                 {Value::keyword(kind), Value::string(expr), expected, actual});
      if (failure->type != Value::Type::MAP)
      {
        throw InvocationException("proof.assertion/failure must return a map.");
      }
      return failure;
    }

    std::string failure_message(const sptr_val& failure)
    {
      sptr_val message = Dict::get_property(failure, *Value::keyword("message"));
      if (message->type != Value::Type::STRING)
      {
        throw InvocationException("proof.assertion/failure must return a string :message.");
      }
      return message->str();
    }
  } // namespace

  namespace Function
  {
    AssertionForm::AssertionForm(std::string form_name, bool abort_on_failure)
      : SpecialForm(SIG((FN_ARGS((&Type::ANY, NO_EVAL)),
                         EXEC_DISPATCH(&AssertionForm::execnode_assertion))))
      , form_name(std::move(form_name))
      , abort_on_failure(abort_on_failure)
    {
    }

    IsForm::IsForm()
      : AssertionForm("is", true)
    {
    }

    ShouldForm::ShouldForm()
      : AssertionForm("should", true)
    {
    }

    AssertForm::AssertForm()
      : AssertionForm("assert", true)
    {
    }

    ExpectForm::ExpectForm()
      : AssertionForm("expect", false)
    {
    }

    SFORM_LOWER_IMPL(AssertionForm)
    {
      auto& elements = ast_node->get_children();
      if (elements.size() != 2)
      {
        throw RooException("Invalid " + form_name + " form: " + ast_node->to_string());
      }

      sptr_ast_node expr = elements[1];
      const std::string kind = assertion_kind(expr);
      sptr_val_v values{
        Value::boolean(abort_on_failure),
        Value::string(expr->to_string()),
        Value::keyword(kind),
      };

      uptr_exec_node_v exec_nodes;
      if (kind == "equality" || kind == "approx-equality")
      {
        auto& equality_children = expr->get_children();
        exec_nodes.push_back(lower_expr(ctx, equality_children[1]));
        exec_nodes.push_back(lower_expr(ctx, equality_children[2]));
      }
      else
      {
        exec_nodes.push_back(lower_expr(ctx, expr));
      }

      return std::make_unique<ExecNode>(
        SpecialFormNode(this, values, std::move(exec_nodes)));
    }

    EXECNODE_BODY(AssertionForm, execnode_assertion)
    {
      if (snode.values.size() != 3)
      {
        throw InvocationException("Invalid " + form_name + " execution node.");
      }

      const bool should_abort = std::get<bool>(snode.values[0]->value);
      const std::string& expr = snode.values[1]->str();
      const std::string& assertion_kind = snode.values[2]->str();

      bool passed = false;
      sptr_val failure;

      if (assertion_kind == "equality" || assertion_kind == "approx-equality")
      {
        if (snode.exec_nodes.size() != 2)
        {
          throw InvocationException("Invalid equality assertion execution node.");
        }
        sptr_val expected = exec(ctx, *snode.exec_nodes[0]);
        sptr_val actual = exec(ctx, *snode.exec_nodes[1]);
        passed = assertion_kind == "approx-equality"
                   ? approx_equal(*expected, *actual)
                   : *expected == *actual;
        if (!passed)
        {
          failure = assertion_failure(ctx, assertion_kind, expr, expected, actual);
        }
      }
      else
      {
        if (snode.exec_nodes.size() != 1)
        {
          throw InvocationException("Invalid truthy assertion execution node.");
        }
        sptr_val value = exec(ctx, *snode.exec_nodes[0]);
        passed = is_truthy(*value);
        if (!passed)
        {
          failure = assertion_failure(ctx, assertion_kind, expr, Constant::NIL, value);
        }
      }

      if (passed)
      {
        return Constant::BOOL_TRUE;
      }

      const std::string message = failure_message(failure);
      sptr_val recorded_failure = record_failure(ctx, failure);
      if (should_abort)
      {
        return ctx.call("raise",
                        {
                          Value::keyword("proof/assertion-abort"),
                          Value::string(message),
                        });
      }
      return recorded_failure;
    }

    /** DefTestForm - proof.syntax/deftest */
    SPECIAL_FORM_IMPL(DefTestForm,
                      SIG((FN_ARGS((&Type::ANY, DATA), (VARARG, &Type::ANY, NO_EVAL)),
                           EXEC_DISPATCH(&DefTestForm::execnode_deftest))))

    SFORM_LOWER_IMPL(DefTestForm)
    {
      auto& elements = ast_node->get_children();
      if (elements.size() < 3)
      {
        throw RooException("Invalid deftest form: " + ast_node->to_string());
      }

      if (!ctx.ctx)
      {
        throw RooException("deftest requires an active lowering context.");
      }

      sptr_val name = std::get<LiteralNode>(lower_literal(ctx, elements[1])->data).value;
      auto arg_vec = std::make_shared<AST::Vector>();
      const bool has_annotations = elements.size() >= 4 &&
                                   elements[2]->get_type() == Form::MAP &&
                                   elements[3]->get_type() == Form::VECTOR;
      const bool has_fixtures = has_annotations || elements[2]->get_type() == Form::VECTOR;
      const size_t fixture_index = has_annotations ? 3 : 2;
      const size_t body_start = has_annotations ? 4 : has_fixtures ? 3 : 2;

      if (body_start >= elements.size())
      {
        throw RooException("Invalid deftest form: " + ast_node->to_string());
      }

      sptr_ast_node_v body;
      body.reserve(elements.size() - body_start);
      for (size_t i = body_start; i < elements.size(); i++)
      {
        body.push_back(elements[i]);
      }
      body = rewrite_scenario_body(body);

      sptr_val tags = Value::vector({});
      sptr_ast_node fixture_config = AST::Map::make({});
      if (has_annotations)
      {
        sptr_ast_node before = AST::NIL;
        sptr_ast_node after = AST::NIL;
        auto& annotations = elements[2]->get_children();
        for (size_t i = 0; i < annotations.size(); i += 2)
        {
          const auto& key = annotations[i];
          if (key->get_type() != Form::KEYWORD ||
              (!key->has_value("before") && !key->has_value("after") &&
               !key->has_value("tags") && !key->has_value("fixture")))
          {
            throw RooException("Invalid deftest annotation " + key->to_string() +
                               ", expected :before, :after, :tags, or :fixture.");
          }

          sptr_ast_node annotation = annotations[i + 1];
          if (key->has_value("fixture"))
          {
            if (annotation->get_type() != Form::MAP)
            {
              throw RooException("Invalid deftest :fixture, expected a configuration map.");
            }
            fixture_config = annotation;
            continue;
          }
          if (key->has_value("tags"))
          {
            if (annotation->get_type() != Form::VECTOR)
            {
              throw RooException("Invalid deftest :tags " + annotation->to_string() +
                                 ", expected a vector of keywords.");
            }
            for (const auto& tag : annotation->get_children())
            {
              if (tag->get_type() != Form::KEYWORD)
              {
                throw RooException("Invalid deftest :tags " + annotation->to_string() +
                                   ", expected a vector of keywords.");
              }
            }
            tags = std::get<LiteralNode>(lower_literal(ctx, annotation)->data).value;
            continue;
          }

          sptr_ast_node directive = annotation;
          const bool lambda = directive->get_type() == Form::LIST &&
                              !directive->get_children().empty() &&
                              directive->get_children()[0]->get_type() == Form::SYMBOL &&
                              directive->get_children()[0]->has_value("fn");
          if (directive->get_type() == Form::SYMBOL || lambda)
          {
            directive = AST::List::make({directive});
          }

          sptr_ast_node_v function_elements{
            AST::Symbol::make("fn"),
            std::make_shared<AST::Vector>(),
            directive,
          };
          if (key->has_value("before"))
          {
            before = AST::List::make(function_elements);
          }
          else
          {
            after = AST::List::make(function_elements);
          }
        }

        sptr_ast_node_v body_function_elements{
          AST::Symbol::make("fn"),
          std::make_shared<AST::Vector>(),
        };
        body_function_elements.insert(body_function_elements.end(),
                                      body.begin(),
                                      body.end());
        body = {AST::List::make({
          AST::Symbol::make("proof.core/run-test-lifecycle"),
          before,
          AST::List::make(body_function_elements),
          after,
        })};
      }

      if (has_fixtures)
      {
        sptr_ast_node_v fixture_body{AST::Symbol::make("proof.fixture/using-fixtures"),
                                     fixture_config,
                                     elements[fixture_index]};
        fixture_body.insert(fixture_body.end(), body.begin(), body.end());
        body = {AST::List::make(fixture_body)};
      }

      std::shared_ptr<UserFunction> body_fn =
        create_function("test:" + name->to_string(),
                        *ctx.ctx,
                        ctx.ctx->get_current_namespace(),
                        *arg_vec,
                        body);

      return std::make_unique<ExecNode>(
        SpecialFormNode(this, {name, Value::executable(body_fn), tags}, {}));
    }

    EXECNODE_BODY(DefTestForm, execnode_deftest)
    {
      if (snode.values.size() != 3)
      {
        throw InvocationException("Invalid deftest execution node.");
      }

      sptr_val_v args{
        snode.values[0],
        snode.values[1],
        Value::string(ctx.get_current_namespace()->get_name()),
        snode.values[2],
      };
      ctx.call("proof.core/register-test!", args);
      return snode.values.front();
    }

    /** DeclaredNamespaceFunction - proof.syntax/declared-namespace */
    FUNC_IMPL(DeclaredNamespaceFunction,
              SIG((FN_ARGS((&Type::STRING)),
                   EXEC_DISPATCH(&DeclaredNamespaceFunction::exec_declared_namespace))))

    EXEC_BODY(DeclaredNamespaceFunction, exec_declared_namespace)
    {
      const std::string& path = args[0]->str();
      Reader reader;
      sptr_ast_node_v forms;
      try
      {
        forms = reader.read_sexps(ctx.file_system().read(path));
      }
      catch (const ParseException& e)
      {
        throw ParseException("Error parsing '" + path + "': " + e.what());
      }

      for (const auto& form : forms)
      {
        if (form->get_type() != Form::LIST)
        {
          continue;
        }

        const auto& children = form->get_children();
        if (children.size() < 2 || children[0]->get_type() != Form::SYMBOL ||
            children[0]->as<AST::Symbol>().get_identifier() != "ns")
        {
          continue;
        }

        if (children[1]->get_type() != Form::SYMBOL)
        {
          throw NamespaceException("Invalid ns form in '" + path +
                                   "', expected namespace symbol: " + form->to_string());
        }

        return Value::string(children[1]->as<AST::Symbol>().value);
      }

      throw NamespaceException("No ns declaration found in '" + path + "'.");
    }
  } // namespace Function

  SyntaxNamespace::SyntaxNamespace()
    : Roo::Namespace(std::string(NS__PROOF__SYNTAX))
  {
    set_origin(Namespace::Origin::native());
    store("deftest", Function::DefTestForm::make());

    /*!
     * @roo.symbol proof.syntax/is
     * @roo.kind special-form
     * @brief Assert that an expression is truthy and abort on failure.
     *
     * `=` and `~=` expressions receive an expected-versus-actual failure message
     * and a diff for multiline values. Each operand is evaluated once.
     * A failed assertion records the failure and stops the remaining test body.
     *
     * @code
     * (is (= 4 (+ 2 2)))
     * @endcode
     *
     * | Arg  | Description                              |
     * | ---- | ---------------------------------------- |
     * | expr | Expression evaluated for truthiness.     |
     *
     * @return `true` when the assertion passes.
     * @see proof.core/expect
     * @since 0.1.0
     */
    store("is", Function::IsForm::make());

    /*!
     * @roo.symbol proof.syntax/should
     * @roo.kind special-form
     * @brief Assert that an expression is truthy and abort on failure.
     *
     * `should` is the descriptive assertion spelling. A failure is recorded
     * before the remainder of the current test body is aborted.
     *
     * @code
     * (should (= (:status response) :ok))
     * @endcode
     *
     * | Arg  | Description                              |
     * | ---- | ---------------------------------------- |
     * | expr | Expression evaluated for truthiness.     |
     *
     * @return `true` when the assertion passes.
     * @see proof.core/is
     * @since 0.1.0
     */
    store("should", Function::ShouldForm::make());

    /*!
     * @roo.symbol proof.syntax/assert
     * @roo.kind special-form
     * @brief Assert that an expression is truthy and abort on failure.
     *
     * A failed assertion records a diagnostic and prevents later forms in the
     * current test body from running.
     *
     * @code
     * (assert (not-empty? results))
     * @endcode
     *
     * | Arg  | Description                              |
     * | ---- | ---------------------------------------- |
     * | expr | Expression evaluated for truthiness.     |
     *
     * @return `true` when the assertion passes.
     * @see proof.core/expect
     * @since 0.1.0
     */
    store("assert", Function::AssertForm::make());

    /*!
     * @roo.symbol proof.syntax/expect
     * @roo.kind special-form
     * @brief Assert that an expression is truthy and continue on failure.
     *
     * A failed expectation records a diagnostic but allows subsequent forms in
     * the test body to run, enabling several failures to be reported together.
     *
     * @code
     * (expect (= (:name user) "Ada"))
     * @endcode
     *
     * | Arg  | Description                              |
     * | ---- | ---------------------------------------- |
     * | expr | Expression evaluated for truthiness.     |
     *
     * @return `true` on success, otherwise the recorded failure value.
     * @see proof.core/is
     * @since 0.1.0
     */
    store("expect", Function::ExpectForm::make());
    store("declared-namespace", Function::DeclaredNamespaceFunction::make());
  }
} // namespace Roo::Proof
