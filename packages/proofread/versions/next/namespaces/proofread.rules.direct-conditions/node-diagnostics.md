---
layout: reference
title: proofread.rules.direct-conditions/node-diagnostics
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proofread.rules.direct-conditions.html">proofread.rules.direct-conditions</a>
<ol>
<li><a href="check.html">check</a></li>
<li><a href="check-node.html">check-node</a></li>
<li><a href="covered-child-p.html">covered-child?</a></li>
<li><a class="active" href="node-diagnostics.html">node-diagnostics</a></li>
<li><a href="rules.html">rules</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proofread next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proofread.rules.direct-conditions.html">proofread.rules.direct-conditions</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">node-diagnostics</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proofread.rules.direct-conditions/node-diagnostics.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proofread.rules.direct-conditions.html">proofread.rules.direct-conditions</a>/</div>
<h1><code>node-diagnostics</code></h1>
</header>

Return direct-condition diagnostics for an AST node.

<hr class="signature-divider">

```roo
(node-diagnostics active-rules parent node)
```

<hr class="signature-divider">

## Signature:

```roo
(node-diagnostics active-rules parent node)
```

| Arg          | Description                                          |
| ------------ | ---------------------------------------------------- |
| active-rules | Rule descriptors to run.                             |
| parent       | Parent `roo.ast` node map, or `nil` for a root node. |
| node         | Current `roo.ast` node map.                          |

### Returns:

A vector of diagnostic maps, or an empty vector when the node is covered by
a parent diagnostic or does not match a rule.

</main>
</div>
