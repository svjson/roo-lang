---
layout: reference
title: wraparoo.format.config/error
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../wraparoo.format.config.html">wraparoo.format.config</a>
<ol>
<li><a href="compile.html">compile</a></li>
<li><a class="active" href="error.html">error</a></li>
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
<span aria-current="page">error</span>
</nav>
<div class="version-context">
<span class="version-package">wraparoo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["wraparoo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/wraparoo.format.config/error.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../wraparoo.format.config.html">wraparoo.format.config</a>/</div>
<h1><code>error</code></h1>
</header>

Raise a typed error by concatenating message fragments.

<hr class="signature-divider">

```roo
(error &rest)
```

<hr class="signature-divider">

## Signature:

```roo
(error &rest)
```

| Arg   | Description                                              |
| ----- | -------------------------------------------------------- |
| &rest | Message fragments converted to strings and concatenated. |

### Returns:

Never returns; raises `:wraparoo.format/invalid-configuration`.

</main>
</div>
