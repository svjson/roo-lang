---
layout: reference
title: inpoots.input
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="inpoots.input.html">inpoots.input</a>
<ol>
<li><a href="inpoots.input/read-bang.html">read!</a></li>
<li><a href="inpoots.input/with-stdin-bang.html">with-stdin!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">inpoots next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">inpoots.input</span>
</nav>
<div class="version-context">
<span class="version-package">inpoots</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["inpoots"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/inpoots.input.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# inpoots.input

| Symbol                                              | Summary                                              |
| --------------------------------------------------- | ---------------------------------------------------- |
| [`read!`](inpoots.input/read-bang.html)             | Read the next portable terminal event.               |
| [`with-stdin!`](inpoots.input/with-stdin-bang.html) | Run a callback with scoped access to standard input. |

</main>
</div>
