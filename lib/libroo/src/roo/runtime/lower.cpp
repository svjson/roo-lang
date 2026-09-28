
#include "roo/runtime/lower.h"

#include <algorithm>

#include <roo/benchmark/counters.h>
#include <roo/bind.h>
#include <roo/context.h>
#include <roo/exception.h>
#include <roo/exec.h>
#include <roo/namespace.h>
#include <roo/runtime.h>
#include <roo/runtime/exec_node.h>
#include <roo/runtime/node.h>

namespace Roo
{
  namespace
  {
    void rethrow_with_form_site(LowerContext& ctx,
                                const sptr_ast_node& form,
                                const std::string& form_name,
                                InvalidFormException& e)
    {
      const SourceRef& source_ref = form->get_source();
      const std::string source =
        ctx.ctx && source_ref.valid() ? ctx.ctx->describe_source(source_ref) : "";
      if (ctx.ctx)
      {
        e.set_diagnostic_options(ctx.ctx->source_diagnostics_enabled(),
                                 ctx.ctx->call_stack_diagnostics_enabled());
      }
      e.set_form_site(form_name, source);
      throw;
    }
  } // namespace

  LCtxFrame::LCtxFrame(bool allow_lookup, bool literal_mode)
    : allow_lookup(allow_lookup)
    , literal_mode(literal_mode)
  {
  }

  bool LowerContext::is_allow_lookup() const
  {
    return frames.back().allow_lookup;
  }

  bool LowerContext::is_literal_mode() const
  {
    return frames.back().literal_mode;
  }

  bool LowerContext::is_lexically_bound(const std::string& identifier) const
  {
    for (auto frame = frames.rbegin(); frame != frames.rend(); ++frame)
    {
      auto& bindings = frame->lexical_bindings;
      if (std::find(bindings.begin(), bindings.end(), identifier) != bindings.end())
      {
        return true;
      }
    }
    return false;
  }

  void LowerContext::push_literal_mode()
  {
    frames.push_back({false, true});
  }

  void LowerContext::push(const LCtxFrame& frame)
  {
    frames.push_back(frame);
  }

  void LowerContext::copy_lexical_bindings_from(const LowerContext& other)
  {
    for (auto& frame : other.frames)
    {
      frames.back().lexical_bindings.insert(frames.back().lexical_bindings.end(),
                                            frame.lexical_bindings.begin(),
                                            frame.lexical_bindings.end());
    }
  }

  void LowerContext::add_lexical_binding(const LexicalBinding& binding)
  {
    binding.append_bound_symbols(frames.back().lexical_bindings);
  }

  void LowerContext::add_lexical_binding(const RestBinding& binding)
  {
    binding.append_bound_symbols(frames.back().lexical_bindings);
  }

  void LowerContext::pop()
  {
    if (frames.size() > 1)
    {
      frames.pop_back();
    }
  }

  std::unique_ptr<ExecNode> lower_expr(LowerContext& ctx, const sptr_ast_node& obj)
  {
    switch (obj->get_type())
    {
    case Form::MAP:
    {
      auto& map = obj->as<AST::Map>();
      const auto& children = map.get_children();

      std::vector<uptr_exec_node> elements;
      elements.reserve(children.size());

      for (auto& child : children)
      {
        elements.push_back(lower_expr(ctx, child));
      }

      ROO_BENCHMARK_INC(lowered_expressions);
      return std::make_unique<ExecNode>(obj, MapNode(std::move(elements)));
    }
    case Form::VECTOR:
    {
      auto& vec = obj->as<AST::Vector>();
      const auto& children = vec.get_children();

      std::vector<uptr_exec_node> elements;
      elements.reserve(children.size());

      for (auto& child : children)
      {
        elements.push_back(lower_expr(ctx, child));
      }

      ROO_BENCHMARK_INC(lowered_expressions);
      return std::make_unique<ExecNode>(obj, VectorNode(std::move(elements)));
    }
    case Form::CHAR:
    case Form::NUMBER:
    case Form::STRING:
    case Form::BOOLEAN:
    case Form::KEYWORD:
    case Form::B_TRUE:
    case Form::B_FALSE:
    case Form::NIL:
      return lower_literal(ctx, obj);

    case Form::QUOTED_SYMBOL:
      ROO_BENCHMARK_INC(lowered_expressions);
      return std::make_unique<ExecNode>(Value::symbol(obj->as<AST::QuotedSymbol>().value));

    case Form::SYMBOL:
    {
      if (ctx.is_allow_lookup() && ctx.ctx)
      {
        sptr_val static_val;
        try
        {
          const AST::Symbol& symbol = obj->as<AST::Symbol>();
          const std::string symbol_name = symbol.to_string();
          if (!ctx.is_lexically_bound(symbol_name))
          {
            const sptr_val* found =
              symbol.is_qualified()
                ? ctx.ctx->find(symbol_name)
                : ctx.ctx->get_current_namespace()->find(symbol.get_identifier());
            if (found)
            {
              static_val = *found;
            }
            if (!static_val)
            {
              if (const sptr_val* found = ctx.ctx->lang().find(symbol.get_identifier()))
              {
                static_val = *found;
              }
            }
          }
        }
        catch (const IdentifierException&)
        {
          static_val = nullptr;
        }
        if (static_val)
        {
          ROO_BENCHMARK_INC(lowered_literals);
          return std::make_unique<ExecNode>(static_val);
        }
      }
      ROO_BENCHMARK_INC(lowered_expressions);
      return std::make_unique<ExecNode>(obj, LookupNode(obj->as<AST::Symbol>()));
    }

    case Form::LIST:
    {
      auto& list = obj->as<AST::List>();
      const auto& children = list.get_children();

      if (list.is_quoted() || ctx.is_literal_mode())
      {
        return lower_literal(ctx, obj);
      }
      else
      {
        if (children.empty()) throw RooException("Cannot lower empty list");

        ctx.push({true});
        uptr_exec_node callee = lower_expr(ctx, children[0]);
        ctx.pop();

        auto* literal_callee = std::get_if<LiteralNode>(&callee.get()->data);

        if (literal_callee)
        {
          if (literal_callee->value->type == Value::Type::KEYWORD)
          {
            if (children.size() != 2)
            {
              throw RooException("Invalid key lookup form: " + list.to_string());
            }

            ROO_BENCHMARK_INC(lowered_expressions);
            ROO_BENCHMARK_INC(lower_time_exec_resolutions);
            return std::make_unique<ExecNode>(
              KeyLookupNode(literal_callee->value, lower_expr(ctx, children[1])));
          }
          else if (literal_callee->value->type == Value::Type::FUNCTION)
          {
            if (auto* sform = dynamic_cast<SpecialForm*>(&literal_callee->value->exec()))
            {
              uptr_exec_node sform_lowered;
              try
              {
                sform_lowered = sform->lower_form(ctx, obj);
              }
              catch (InvalidFormException& e)
              {
                rethrow_with_form_site(ctx, obj, children[0]->to_string(), e);
              }
              if (sform_lowered)
              {
                sform_lowered->source = obj->get_source();
                ROO_BENCHMARK_INC(lowered_expressions);
                ROO_BENCHMARK_INC(lower_time_exec_resolutions);
                return sform_lowered;
              }
            }
          }
        }

        uptr_exec_node_v args;
        args.reserve(children.size() - 1);

        for (size_t i = 1; i < children.size(); i++)
        {
          args.push_back(lower_expr(ctx, children[i]));
        }

        std::string callee_name = children[0]->to_string();
        CallNode call_node = CallNode(std::move(callee), std::move(args), callee_name);

        if (literal_callee)
        {
          if (auto* executable_val =
                std::get_if<sptr_executable>(&literal_callee->value->value))
          {
            call_node.static_callee = *executable_val;
            ROO_BENCHMARK_INC(lower_time_exec_resolutions);
          }
        }

        if (call_node.static_callee == nullptr)
        {
          ROO_BENCHMARK_INC(lower_time_exec_unresolved);
        }

        ROO_BENCHMARK_INC(lowered_expressions);

        auto node = std::make_unique<ExecNode>(obj, std::move(call_node));

        return node;
      }
    }

    case Form::DISCARD:
      ROO_BENCHMARK_INC(lowered_expressions);
      return std::make_unique<ExecNode>(Roo::Constant::NIL);

    default:
      throw RooException("Lowering not implemented for form: " +
                         std::to_string((int)obj->get_type()));
    }
  }

  std::unique_ptr<ExecNode> lower_literal(LowerContext& ctx, const sptr_ast_node& obj)
  {
    ROO_BENCHMARK_INC(lowered_literals);
    switch (obj->get_type())
    {
    case Form::CHAR:
      return std::make_unique<ExecNode>(
        obj,
        LiteralNode(Value::character(obj->as<AST::Char>().value), obj));
    case Form::LIST:
    {
      sptr_val_v elements;
      elements.reserve(obj->get_children().size());
      for (auto& l : obj->get_children())
      {
        auto lit_child = lower_literal(ctx, l);
        elements.push_back(std::get<LiteralNode>(lit_child->data).value);
      }
      return std::make_unique<ExecNode>(obj, LiteralNode(Value::list(elements), obj));
    }
    case Form::VECTOR:
    {
      sptr_val_v elements;
      elements.reserve(obj->get_children().size());
      for (auto& l : obj->get_children())
      {
        auto lit_child = lower_literal(ctx, l);
        elements.push_back(std::get<LiteralNode>(lit_child->data).value);
      }
      return std::make_unique<ExecNode>(obj, LiteralNode(Value::vector(elements), obj));
    }
    case Form::MAP:
    {
      sptr_val_v elements;
      elements.reserve(obj->get_children().size());
      for (auto& l : obj->get_children())
      {
        auto lit_child = lower_literal(ctx, l);
        elements.push_back(std::get<LiteralNode>(lit_child->data).value);
      }
      return std::make_unique<ExecNode>(obj, LiteralNode(Value::map(elements), obj));
    }
    case Form::NIL:
      return std::make_unique<ExecNode>(Constant::NIL);
    case Form::KEYWORD:
    {
      const std::string& keyword = obj->as<AST::Keyword>().value;
      return std::make_unique<ExecNode>(
        obj,
        LiteralNode(ctx.ctx ? Value::keyword(keyword, ctx.ctx->get_runtime().keyword_pool())
                            : Value::keyword(keyword),
                    obj));
    }
    case Form::NUMBER:
    {
      auto& num_obj = obj->as<Roo::AST::Number>();
      switch (num_obj.num_type)
      {
      case Roo::AST::NumberType::INT:
        return std::make_unique<ExecNode>(
          obj,
          LiteralNode(Value::number(num_obj.int_value()), obj));
      case Roo::AST::NumberType::LONG:
        return std::make_unique<ExecNode>(
          obj,
          LiteralNode(Value::number(num_obj.long_value()), obj));

      case Roo::AST::NumberType::FLOAT:
        return std::make_unique<ExecNode>(
          obj,
          LiteralNode(Value::number(num_obj.float_value()), obj));
      case Roo::AST::NumberType::DOUBLE:
        return std::make_unique<ExecNode>(
          obj,
          LiteralNode(Value::number(num_obj.double_value()), obj));
      }

      throw RooException("Unexpected number type");
    }
    case Form::BOOLEAN:
    case Form::B_TRUE:
    case Form::B_FALSE:
      return std::make_unique<ExecNode>(
        obj,
        LiteralNode(Value::boolean(obj->as<AST::Boolean>().value), obj));
    case Form::STRING:
      return std::make_unique<ExecNode>(
        obj,
        LiteralNode(Value::string(AST::Value<std::string>::value_of(*obj)), obj));
    case Form::QUOTED_SYMBOL:
    case Form::SYMBOL:
      return std::make_unique<ExecNode>(
        obj,
        LiteralNode(Value::symbol(AST::Value<std::string>::value_of(*obj)), obj));
    case Form::DISCARD:
      return std::make_unique<ExecNode>(Roo::Constant::NIL);
    default:
      throw RooException("Lowering not implemented for form: " + obj->to_string());
    }
  }

} // namespace Roo
