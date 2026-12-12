---
layout: reference
title: wraparoo.format.indent/indented-whitespace
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../wraparoo.format.indent.html">wraparoo.format.indent</a>
<ol>
<li><a href="append-source-token.html">append-source-token</a></li>
<li><a href="append-token.html">append-token</a></li>
<li><a href="append-whitespace.html">append-whitespace</a></li>
<li><a href="begin-element.html">begin-element</a></li>
<li><a href="ending-column.html">ending-column</a></li>
<li><a href="indent.html">indent</a></li>
<li><a class="active" href="indented-whitespace.html">indented-whitespace</a></li>
<li><a href="newline-p.html">newline?</a></li>
<li><a href="next-element-indent.html">next-element-indent</a></li>
<li><a href="token-indent.html">token-indent</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">wraparoo next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../wraparoo.format.indent.html">wraparoo.format.indent</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">indented-whitespace</span>
</nav>
<div class="version-context">
<span class="version-package">wraparoo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["wraparoo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/wraparoo.format.indent/indented-whitespace.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../wraparoo.format.indent.html">wraparoo.format.indent</a>/</div>
<h1><code>indented-whitespace</code></h1>
</header>

Replace the final line's leading whitespace with INDENT spaces.

<hr class="signature-divider">

```roo
(indented-whitespace text indent)
```

<hr class="signature-divider">

Every line-feed sequence and preceding whitespace is preserved. When TEXT
contains no line feed, its complete value is replaced.

<hr class="signature-divider">

## Signature:

```roo
(indented-whitespace text indent)
```

| Arg    | Description                                                     |
| ------ | --------------------------------------------------------------- |
| text   | Whitespace preceding a source token at the beginning of a line. |
| indent | Required source column for that token.                          |

### Returns:

The adjusted whitespace.

</main>
</div>
