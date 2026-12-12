---
layout: reference
title: wraparoo.format
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="wraparoo.format.html">wraparoo.format</a>
<ol>
<li><a href="wraparoo.format/indent.html">indent</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">wraparoo next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">wraparoo.format</span>
</nav>
<div class="version-context">
<span class="version-package">wraparoo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["wraparoo"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/wraparoo.format.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# wraparoo.format

Format Roo source using compiled formatting configuration.

| Symbol                                  | Summary                                                                   |
| --------------------------------------- | ------------------------------------------------------------------------- |
| [`indent`](wraparoo.format/indent.html) | Indent Roo SOURCE using compiled FORMATTING without changing line breaks. |

</main>
</div>
