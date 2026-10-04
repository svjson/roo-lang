#include "runtime_fixture.h"
#include <gtest/gtest.h>

using SymbolPredicateFunction = RooTest::RuntimeTestFixture;

TEST_F(SymbolPredicateFunction, symbols_are_symbols)
{
  EXPECT_EQ(*runtime.eval("(symbol? 'name)"), *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(*runtime.eval("(roo/symbol? 'example/name)"), *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(*runtime.eval("(let [name 'value] (symbol? name))"), *Roo::Constant::BOOL_TRUE);
}

TEST_F(SymbolPredicateFunction, other_types_are_not_symbols)
{
  for (const auto& form : {"(symbol? nil)", "(symbol? :name)", "(symbol? \"name\")",
                           "(symbol? [])", "(symbol? '(name))", "(symbol? {})",
                           "(symbol? 42)", "(symbol? true)", "(symbol? (fn [] nil))"})
  {
    EXPECT_EQ(*runtime.eval(form), *Roo::Constant::BOOL_FALSE) << form;
  }
}

TEST_F(SymbolPredicateFunction, identifiers_are_evaluated_before_testing)
{
  EXPECT_EQ(*runtime.eval("(let [name 42] (symbol? name))"), *Roo::Constant::BOOL_FALSE);
}
