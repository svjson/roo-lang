---
layout: reference
title: wraparoo.format.indent/next-element-indent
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
<li><a href="indented-whitespace.html">indented-whitespace</a></li>
<li><a href="newline-p.html">newline?</a></li>
<li><a class="active" href="next-element-indent.html">next-element-indent</a></li>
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
<span aria-current="page">next-element-indent</span>
</nav>
<div class="version-context">
<span class="version-package">wraparoo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["wraparoo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/wraparoo.format.indent/next-element-indent.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../wraparoo.format.indent.html">wraparoo.format.indent</a>/</div>
<h1><code>next-element-indent</code></h1>
</header>

Return the indentation for the next direct element of FRAME.

<hr class="signature-divider">

```roo
(next-element-indent frame)
```

<hr class="signature-divider">

Parenthesized body arguments use two spaces beyond the opener. When every
argument is body content, continuations align with the first argument.
Other call arguments and collection elements also align with their first
element.

<hr class="signature-divider">

## Signature:

```roo
(next-element-indent frame)
```

| Arg   | Description                                                      |
| ----- | ---------------------------------------------------------------- |
| frame | Open source-container frame derived from already emitted source. |

### Returns:

The output column for the next direct element.

</main>
</div>
