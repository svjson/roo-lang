---
layout: reference
title: wraparoo.format.indent/token-indent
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
<li><a href="next-element-indent.html">next-element-indent</a></li>
<li><a class="active" href="token-indent.html">token-indent</a></li>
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
<span aria-current="page">token-indent</span>
</nav>
<div class="version-context">
<span class="version-package">wraparoo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["wraparoo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/wraparoo.format.indent/token-indent.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../wraparoo.format.indent.html">wraparoo.format.indent</a>/</div>
<h1><code>token-indent</code></h1>
</header>

Return the indentation required before TOKEN in STATE.

<hr class="signature-divider">

```roo
(token-indent state token)
```

<hr class="signature-divider">

A matching closing delimiter aligns with its opener. Other tokens use the
containing frame's next-element indentation.

<hr class="signature-divider">

## Signature:

```roo
(token-indent state token)
```

| Arg   | Description                          |
| ----- | ------------------------------------ |
| state | Current indentation traversal state. |
| token | Next non-whitespace token.           |

### Returns:

The token's output column.

</main>
</div>
