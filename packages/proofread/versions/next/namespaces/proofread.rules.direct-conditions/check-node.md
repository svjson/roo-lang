---
layout: reference
title: proofread.rules.direct-conditions/check-node
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proofread.rules.direct-conditions.html">proofread.rules.direct-conditions</a>
<ol>
<li><a href="check.html">check</a></li>
<li><a class="active" href="check-node.html">check-node</a></li>
<li><a href="covered-child-p.html">covered-child?</a></li>
<li><a href="node-diagnostics.html">node-diagnostics</a></li>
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
<span aria-current="page">check-node</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proofread.rules.direct-conditions/check-node.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proofread.rules.direct-conditions.html">proofread.rules.direct-conditions</a>/</div>
<h1><code>check-node</code></h1>
</header>

Find direct-condition diagnostics beneath one AST node.

<hr class="signature-divider">

```roo
(check-node active-rules parent node)
```

<hr class="signature-divider">

## Signature:

```roo
(check-node active-rules parent node)
```

| Arg          | Description                                          |
| ------------ | ---------------------------------------------------- |
| active-rules | Rule descriptors to run.                             |
| parent       | Parent `roo.ast` node map, or `nil` for a root node. |
| node         | Current `roo.ast` node map.                          |

### Returns:

A vector of diagnostic maps.

</main>
</div>
