---
layout: reference
title: lookup.reader
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="lookup.reader.html">lookup.reader</a>
<ol>
<li><a href="lookup.reader/read-file-forms-bang.html">read-file-forms!</a></li>
<li><a href="lookup.reader/read-stdin-bang.html">read-stdin!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">lookup next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">lookup.reader</span>
</nav>
<div class="version-context">
<span class="version-package">lookup</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["lookup"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/lookup.reader.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# lookup.reader

| Symbol                                                        | Summary                                             |
| ------------------------------------------------------------- | --------------------------------------------------- |
| [`read-file-forms!`](lookup.reader/read-file-forms-bang.html) | Read a Roo source file into top-level form entries. |
| [`read-stdin!`](lookup.reader/read-stdin-bang.html)           | Read all standard input as a string.                |

</main>
</div>
