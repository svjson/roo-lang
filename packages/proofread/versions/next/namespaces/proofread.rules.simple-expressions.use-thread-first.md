---
layout: reference
title: proofread.rules.simple-expressions.use-thread-first
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proofread.rules.simple-expressions.use-thread-first.html">proofread.rules.simple-expressions.use-thread-first</a>
<ol>
<li><a href="proofread.rules.simple-expressions.use-thread-first/check.html">check</a></li>
<li><a href="proofread.rules.simple-expressions.use-thread-first/replacement.html">replacement</a></li>
<li><a href="proofread.rules.simple-expressions.use-thread-first/transformation-chain.html">transformation-chain</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proofread next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proofread.rules.simple-expressions.use-thread-first</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proofread.rules.simple-expressions.use-thread-first.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proofread.rules.simple-expressions.use-thread-first

| Symbol                                                                                                  | Summary                                                                |
| ------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------- |
| [`check`](proofread.rules.simple-expressions.use-thread-first/check.html)                               | Report mixed nested structure transformations that should use `->`.    |
| [`replacement`](proofread.rules.simple-expressions.use-thread-first/replacement.html)                   | Build a thread-first replacement for a structure transformation chain. |
| [`transformation-chain`](proofread.rules.simple-expressions.use-thread-first/transformation-chain.html) | Describe nested immutable structure transformations.                   |

</main>
</div>
