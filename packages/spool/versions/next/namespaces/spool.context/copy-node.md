---
layout: reference
title: spool.context/copy-node
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../spool.context.html">spool.context</a>
<ol>
<li><a class="active" href="copy-node.html">copy-node</a></li>
<li><a href="metadata-map.html">metadata-map</a></li>
<li><a href="snapshot.html">snapshot</a></li>
<li><a href="state.html">state</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">spool next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../spool.context.html">spool.context</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">copy-node</span>
</nav>
<div class="version-context">
<span class="version-package">spool</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["spool"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/spool.context/copy-node.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../spool.context.html">spool.context</a>/</div>
<h1><code>copy-node</code></h1>
</header>

Copy a recorded context for an independent report snapshot.

<hr class="signature-divider">

```roo
(copy-node node)
```

<hr class="signature-divider">

## Signature:

```roo
(copy-node node)
```

| Arg  | Description               |
| ---- | ------------------------- |
| node | Mutable recorded context. |

### Returns:

Context map with independent metadata and child collections.

</main>
</div>
