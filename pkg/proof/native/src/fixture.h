#ifndef PROOF__FIXTURE_H
#define PROOF__FIXTURE_H

#include <roo/form.h>

namespace Roo::Proof
{
  // Rewrite fixture syntax into nested Roo lifecycle calls and lexical callbacks.
  sptr_ast_node rewrite_fixture_scope(const sptr_ast_node& form);
} // namespace Roo::Proof

#endif
