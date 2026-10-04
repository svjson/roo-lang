#include <vector>

#include <roo/host/std_adapter.h>

#include "runtime_fixture.h"
#include <gtest/gtest.h>

using VectorPredicateFunction = RooTest::RuntimeTestFixture;

TEST_F(VectorPredicateFunction, vectors_are_vectors)
{
  EXPECT_EQ(*runtime.eval("(vector? [])"), *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(*runtime.eval("(vector? [1 nil :name])"), *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(*runtime.eval("(roo/vector? (vector 1 2))"), *Roo::Constant::BOOL_TRUE);
}

TEST_F(VectorPredicateFunction, other_types_are_not_vectors)
{
  for (const auto& form : {"(vector? nil)", "(vector? '(1 2))", "(vector? {})",
                           "(vector? \"abc\")", "(vector? 'name)", "(vector? :name)",
                           "(vector? 42)", "(vector? true)", "(vector? (fn [] nil))"})
  {
    EXPECT_EQ(*runtime.eval(form), *Roo::Constant::BOOL_FALSE) << form;
  }
}

TEST_F(VectorPredicateFunction, host_sequences_are_not_roo_vectors)
{
  std::vector<int> values = {1, 2};
  runtime.get_current_namespace().store("values",
                                       Roo::NativeStdVectorAdapter<int>::make_ref(values));
  EXPECT_EQ(*runtime.eval("(vector? values)"), *Roo::Constant::BOOL_FALSE);
}
