---
layout: reference
title: wraparoo.format.config/compile
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../wraparoo.format.config.html">wraparoo.format.config</a>
<ol>
<li><a class="active" href="compile.html">compile</a></li>
<li><a href="error.html">error</a></li>
<li><a href="resolve-rule.html">resolve-rule</a></li>
<li><a href="standard.html">standard</a></li>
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
<span aria-current="page">compile</span>
</nav>
<div class="version-context">
<span class="version-package">wraparoo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["wraparoo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/wraparoo.format.config/compile.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../wraparoo.format.config.html">wraparoo.format.config</a>/</div>
<h1><code>compile</code></h1>
</header>

Compile declarative CONFIGURATION into exact runtime form rules.

<hr class="signature-divider">

```roo
(compile configuration)
```

<hr class="signature-divider">

Compilation validates every declaration and resolves all `:format-as`
references. Invalid declarations raise
`:wraparoo.format/invalid-configuration`.

<hr class="signature-divider">

## Signature:

```roo
(compile configuration)
```

| Arg           | Description                                                                  |
| ------------- | ---------------------------------------------------------------------------- |
| configuration | Formatting configuration containing<br>`{:formatting {:forms {form rule}}}`. |

### Returns:

A map from exact call-head strings to terminal `{:body-after n}` rules.

</main>
</div>
