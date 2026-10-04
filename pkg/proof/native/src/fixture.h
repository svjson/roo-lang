#ifndef PROOF__FIXTURE_H
#define PROOF__FIXTURE_H

#include <roo/form.h>

namespace Roo::Proof
{
  struct FixtureDeclaration
  {
    sptr_ast_node_v body;
    sptr_ast_node options;
  };

  // Normalize scoped producer parameters and retain dependency declarations as data.
  FixtureDeclaration rewrite_fixture_declaration(const sptr_ast_node& options,
                                                  const sptr_ast_node_v& body);

  // Rewrite fixture syntax into a Roo dependency scope with lexical callbacks.
  sptr_ast_node rewrite_fixture_scope(const sptr_ast_node& form);
} // namespace Roo::Proof

#endif
