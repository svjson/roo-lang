---
layout: reference
title: wraparoo.format.indent
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="wraparoo.format.indent.html">wraparoo.format.indent</a>
<ol>
<li><a href="wraparoo.format.indent/append-source-token.html">append-source-token</a></li>
<li><a href="wraparoo.format.indent/append-token.html">append-token</a></li>
<li><a href="wraparoo.format.indent/append-whitespace.html">append-whitespace</a></li>
<li><a href="wraparoo.format.indent/begin-element.html">begin-element</a></li>
<li><a href="wraparoo.format.indent/ending-column.html">ending-column</a></li>
<li><a href="wraparoo.format.indent/indent.html">indent</a></li>
<li><a href="wraparoo.format.indent/indented-whitespace.html">indented-whitespace</a></li>
<li><a href="wraparoo.format.indent/newline-p.html">newline?</a></li>
<li><a href="wraparoo.format.indent/next-element-indent.html">next-element-indent</a></li>
<li><a href="wraparoo.format.indent/token-indent.html">token-indent</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">wraparoo next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">wraparoo.format.indent</span>
</nav>
<div class="version-context">
<span class="version-package">wraparoo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["wraparoo"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/wraparoo.format.indent.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# wraparoo.format.indent

Indent Roo source from compiled formatting rules.

| Symbol                                                                   | Summary                                                                  |
| ------------------------------------------------------------------------ | ------------------------------------------------------------------------ |
| [`append-source-token`](wraparoo.format.indent/append-source-token.html) | Append one lossless TOKEN while correcting leading indentation.          |
| [`append-token`](wraparoo.format.indent/append-token.html)               | Append TOKEN at the current output position and update structural state. |
| [`append-whitespace`](wraparoo.format.indent/append-whitespace.html)     | Append or defer whitespace according to its source-line position.        |
| [`begin-element`](wraparoo.format.indent/begin-element.html)             | Record a direct source element beginning at COLUMN.                      |
| [`ending-column`](wraparoo.format.indent/ending-column.html)             | Return the output column after appending TEXT at COLUMN.                 |
| [`indent`](wraparoo.format.indent/indent.html)                           | Indent Roo SOURCE according to compiled FORM-RULES.                      |
| [`indented-whitespace`](wraparoo.format.indent/indented-whitespace.html) | Replace the final line's leading whitespace with INDENT spaces.          |
| [`newline?`](wraparoo.format.indent/newline-p.html)                      | Return whether TEXT contains a line-feed scalar.                         |
| [`next-element-indent`](wraparoo.format.indent/next-element-indent.html) | Return the indentation for the next direct element of FRAME.             |
| [`token-indent`](wraparoo.format.indent/token-indent.html)               | Return the indentation required before TOKEN in STATE.                   |

</main>
</div>
