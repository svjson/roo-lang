---
layout: reference
title: wraparoo.format.indent/indent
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
<li><a class="active" href="indent.html">indent</a></li>
<li><a href="indented-whitespace.html">indented-whitespace</a></li>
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
<span aria-current="page">indent</span>
</nav>
<div class="version-context">
<span class="version-package">wraparoo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["wraparoo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/wraparoo.format.indent/indent.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../wraparoo.format.indent.html">wraparoo.format.indent</a>/</div>
<h1><code>indent</code></h1>
</header>

Indent Roo SOURCE according to compiled FORM-RULES.

<hr class="signature-divider">

```roo
(indent source form-rules)
```

<hr class="signature-divider">

Tokens, comments, whitespace inside strings, and existing line-feed
sequences are preserved. Only whitespace preceding a token at the beginning
of a source line may change. Qualified call heads match only exact configured
symbols.

<hr class="signature-divider">

## Signature:

```roo
(indent source form-rules)
```

| Arg        | Description                                                |
| ---------- | ---------------------------------------------------------- |
| source     | Complete or incomplete Roo source string.                  |
| form-rules | Compiled map from exact call heads to terminal form rules. |

### Returns:

The complete source string with leading indentation corrected.

</main>
</div>
