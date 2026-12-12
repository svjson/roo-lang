---
layout: reference
title: proofread.rules.simple-expressions.use-thread-first/replacement
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proofread.rules.simple-expressions.use-thread-first.html">proofread.rules.simple-expressions.use-thread-first</a>
<ol>
<li><a href="check.html">check</a></li>
<li><a class="active" href="replacement.html">replacement</a></li>
<li><a href="transformation-chain.html">transformation-chain</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proofread next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proofread.rules.simple-expressions.use-thread-first.html">proofread.rules.simple-expressions.use-thread-first</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">replacement</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proofread.rules.simple-expressions.use-thread-first/replacement.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proofread.rules.simple-expressions.use-thread-first.html">proofread.rules.simple-expressions.use-thread-first</a>/</div>
<h1><code>replacement</code></h1>
</header>

Build a thread-first replacement for a structure transformation chain.

<hr class="signature-divider">

```roo
(replacement node target steps)
```

<hr class="signature-divider">

## Signature:

```roo
(replacement node target steps)
```

| Arg    | Description                                  |
| ------ | -------------------------------------------- |
| node   | Outermost transformation `roo.ast` node map. |
| target | Base target `roo.ast` node map.              |
| steps  | Evaluation-ordered transformation step maps. |

### Returns:

Source text for one `->` form.

</main>
</div>
