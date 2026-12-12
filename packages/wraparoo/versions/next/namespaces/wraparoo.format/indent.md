---
layout: reference
title: wraparoo.format/indent
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../wraparoo.format.html">wraparoo.format</a>
<ol>
<li><a class="active" href="indent.html">indent</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">wraparoo next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../wraparoo.format.html">wraparoo.format</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">indent</span>
</nav>
<div class="version-context">
<span class="version-package">wraparoo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["wraparoo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/wraparoo.format/indent.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../wraparoo.format.html">wraparoo.format</a>/</div>
<h1><code>indent</code></h1>
</header>

Indent Roo SOURCE using compiled FORMATTING without changing line breaks.

<hr class="signature-divider">

```roo
(indent source formatting)
```

<hr class="signature-divider">

## Signature:

```roo
(indent source formatting)
```

| Arg        | Description                                                       |
| ---------- | ----------------------------------------------------------------- |
| source     | Complete or incomplete Roo source string.                         |
| formatting | Formatting model returned by<br>`wraparoo.format.config/compile`. |

### Returns:

The complete source string with leading indentation corrected.

</main>
</div>
