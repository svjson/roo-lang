---
layout: reference
title: wraparoo.format.config
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="wraparoo.format.config.html">wraparoo.format.config</a>
<ol>
<li><a href="wraparoo.format.config/compile.html">compile</a></li>
<li><a href="wraparoo.format.config/error.html">error</a></li>
<li><a href="wraparoo.format.config/resolve-rule.html">resolve-rule</a></li>
<li><a href="wraparoo.format.config/standard.html">standard</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">wraparoo next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">wraparoo.format.config</span>
</nav>
<div class="version-context">
<span class="version-package">wraparoo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["wraparoo"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/wraparoo.format.config.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# wraparoo.format.config

Compile declarative formatting configuration into runtime form rules.

| Symbol                                                     | Summary                                                          |
| ---------------------------------------------------------- | ---------------------------------------------------------------- |
| [`compile`](wraparoo.format.config/compile.html)           | Compile declarative CONFIGURATION into exact runtime form rules. |
| [`error`](wraparoo.format.config/error.html)               | Raise a typed error by concatenating message fragments.          |
| [`resolve-rule`](wraparoo.format.config/resolve-rule.html) | Resolve FORM's formatting rule through `:format-as` references.  |
| [`standard`](wraparoo.format.config/standard.html)         | The standard Roo formatting configuration.                       |

</main>
</div>
