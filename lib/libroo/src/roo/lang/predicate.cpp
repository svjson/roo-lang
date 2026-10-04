
#include "roo/runtime/value.h"
#include "roo/type.h"

#include <roo/lang/predicate.h>
#include <roo/runtime/seq.h>

namespace Roo
{
  /** BetweenPredicateFunction - roo/between? */
  FUNC_IMPL(BetweenPredicateFunction,
            SIG((FN_ARGS((&Type::NUMBER), (&Type::NUMBER), (&Type::NUMBER)),
                 EXEC_DISPATCH(&BetweenPredicateFunction::exec_between))))

  EXEC_BODY(BetweenPredicateFunction, exec_between)
  {
    const double num = std::get<const Value::Number>(args[0]->value).get_double();
    const double min = std::get<const Value::Number>(args[1]->value).get_double();
    const double max = std::get<const Value::Number>(args[2]->value).get_double();

    return num > min && num < max ? Constant::BOOL_TRUE : Constant::BOOL_FALSE;
  }

  /** EmptyPFunction - roo/empty? */
  FUNC_IMPL(EmptyPFunction,
            SIG((FN_ARGS((&Roo::Type::SEQ_OR_STRING)),
                 EXEC_DISPATCH(&EmptyPFunction::exec_emptyp))))

  EXEC_BODY(EmptyPFunction, exec_emptyp)
  {
    return Roo::count(*args[0]) == 0 ? Constant::BOOL_TRUE : Constant::BOOL_FALSE;
  }

  /** CallablePFunction - roo/callable? */
  FUNC_IMPL(CallablePFunction,
            SIG((FN_ARGS((&Type::ANY)), EXEC_DISPATCH(&CallablePFunction::exec_callable))))

  EXEC_BODY(CallablePFunction, exec_callable)
  {
    return args[0]->type == Value::Type::FUNCTION || args[0]->type == Value::Type::KEYWORD
             ? Constant::BOOL_TRUE
             : Constant::BOOL_FALSE;
  }

  /** FnPFunction - roo/fn? */
  FUNC_IMPL(FnPFunction, SIG((FN_ARGS((&Type::ANY)), EXEC_DISPATCH(&FnPFunction::exec_fn))))

  EXEC_BODY(FnPFunction, exec_fn)
  {
    return args[0]->type == Value::Type::FUNCTION ? Constant::BOOL_TRUE
                                                  : Constant::BOOL_FALSE;
  }

  /** NotEmptyPFunction - roo/not-empty? */
  FUNC_IMPL(NotEmptyPFunction,
            SIG((FN_ARGS((&Roo::Type::SEQ_OR_STRING)),
                 EXEC_DISPATCH(&NotEmptyPFunction::exec_not_emptyp))))

  EXEC_BODY(NotEmptyPFunction, exec_not_emptyp)
  {
    return Roo::count(*args[0]) == 0 ? Constant::BOOL_FALSE : Constant::BOOL_TRUE;
  }

  /** NotEqualsFunction - roo/not= */
  FUNC_IMPL(NotEqualsFunction,
            SIG((FN_ARGS((&Type::ANY), (&Type::ANY)),
                 EXEC_DISPATCH(&NotEqualsFunction::exec_not_equals))))

  EXEC_BODY(NotEqualsFunction, exec_not_equals)
  {
    return *args[0] == *args[1] ? Constant::BOOL_FALSE : Constant::BOOL_TRUE;
  }

  /** MapPFunction - roo/map? */
  FUNC_IMPL(MapPFunction,
            SIG((FN_ARGS((&Type::ANY)), EXEC_DISPATCH(&MapPFunction::exec_map))))

  EXEC_BODY(MapPFunction, exec_map)
  {
    return args[0]->type == Value::Type::MAP ? Constant::BOOL_TRUE : Constant::BOOL_FALSE;
  }

  /** VectorPFunction - roo/vector? */
  FUNC_IMPL(VectorPFunction,
            SIG((FN_ARGS((&Type::ANY)), EXEC_DISPATCH(&VectorPFunction::exec_vector))))

  EXEC_BODY(VectorPFunction, exec_vector)
  {
    return args[0]->type == Value::Type::VECTOR ? Constant::BOOL_TRUE : Constant::BOOL_FALSE;
  }

  /** SymbolPFunction - roo/symbol? */
  FUNC_IMPL(SymbolPFunction,
            SIG((FN_ARGS((&Type::ANY)), EXEC_DISPATCH(&SymbolPFunction::exec_symbol))))

  EXEC_BODY(SymbolPFunction, exec_symbol)
  {
    return args[0]->type == Value::Type::SYMBOL ? Constant::BOOL_TRUE : Constant::BOOL_FALSE;
  }

  /** SeqPFunction - roo/seq? */
  FUNC_IMPL(SeqPFunction,
            SIG((FN_ARGS((&Type::ANY)), EXEC_DISPATCH(&SeqPFunction::exec_seq))))

  EXEC_BODY(SeqPFunction, exec_seq)
  {
    if (args[0]->type == Value::Type::NIL) return Constant::BOOL_FALSE;
    return Type::SEQ.is_type_of(*args[0]) ? Constant::BOOL_TRUE : Constant::BOOL_FALSE;
  }

  /** SequentialPFunction - roo/sequential? */
  FUNC_IMPL(SequentialPFunction,
            SIG((FN_ARGS((&Type::ANY)),
                 EXEC_DISPATCH(&SequentialPFunction::exec_sequential))))

  EXEC_BODY(SequentialPFunction, exec_sequential)
  {
    if (args[0]->type == Value::Type::NIL) return Constant::BOOL_FALSE;
    return Type::STRICT_SEQ.is_type_of(*args[0]) ? Constant::BOOL_TRUE
                                                 : Constant::BOOL_FALSE;
  }

  /** SeqablePFunction - roo/seqable? */
  FUNC_IMPL(SeqablePFunction,
            SIG((FN_ARGS((&Type::ANY)), EXEC_DISPATCH(&SeqablePFunction::exec_seqable))))

  EXEC_BODY(SeqablePFunction, exec_seqable)
  {
    if (args[0]->type == Value::Type::NIL) return Constant::BOOL_FALSE;
    return Type::SEQ_OR_STRING.is_type_of(*args[0]) ? Constant::BOOL_TRUE
                                                    : Constant::BOOL_FALSE;
  }

  /** NilPFunction - roo/nil? */
  FUNC_IMPL(NilPFunction,
            SIG((FN_ARGS((&Type::ANY)), EXEC_DISPATCH(&NilPFunction::exec_is_nil))))

  EXEC_BODY(NilPFunction, exec_is_nil)
  {
    return args[0]->type == Value::Type::NIL ? Constant::BOOL_TRUE : Constant::BOOL_FALSE;
  }

  /** NotFunction - roo/not */
  FUNC_IMPL(NotFunction, SIG((FN_ARGS((&Type::ANY)), EXEC_DISPATCH(&NotFunction::exec_not))))

  EXEC_BODY(NotFunction, exec_not)
  {
    return Roo::is_truthy(*args[0]) ? Constant::BOOL_FALSE : Constant::BOOL_TRUE;
  }

  /** SomePFunction - roo/some? */
  FUNC_IMPL(SomePFunction,
            SIG((FN_ARGS((&Type::ANY)), EXEC_DISPATCH(&SomePFunction::exec_is_some))))

  EXEC_BODY(SomePFunction, exec_is_some)
  {
    return args[0]->type != Value::Type::NIL ? Constant::BOOL_TRUE : Constant::BOOL_FALSE;
  }

} // namespace Roo
