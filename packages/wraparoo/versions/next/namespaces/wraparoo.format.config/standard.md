---
layout: reference
title: wraparoo.format.config/standard
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../wraparoo.format.config.html">wraparoo.format.config</a>
<ol>
<li><a href="compile.html">compile</a></li>
<li><a href="error.html">error</a></li>
<li><a href="resolve-rule.html">resolve-rule</a></li>
<li><a class="active" href="standard.html">standard</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">wraparoo next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../wraparoo.format.config.html">wraparoo.format.config</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">standard</span>
</nav>
<div class="version-context">
<span class="version-package">wraparoo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["wraparoo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/wraparoo.format.config/standard.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../wraparoo.format.config.html">wraparoo.format.config</a>/</div>
<h1><code>standard</code></h1>
</header>

The standard Roo formatting configuration.



The `:formatting :forms` map associates exact call-head symbols with rules.
`:body-after n` treats the first `n` direct arguments after the call head as
distinguished arguments and indents every later argument as body content.
With zero distinguished arguments, continuations align with a first argument
on the opener line. `:format-as form` uses another exact form declaration.



</main>
</div>
