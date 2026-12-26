---
layout: reference
title: spool.report/format-duration
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../spool.report.html">spool.report</a>
<ol>
<li><a href="append-context-lines-bang.html">append-context-lines!</a></li>
<li><a class="active" href="format-duration.html">format-duration</a></li>
<li><a href="lines.html">lines</a></li>
<li><a href="project-context.html">project-context</a></li>
<li><a href="project-contexts.html">project-contexts</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">spool next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../spool.report.html">spool.report</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">format-duration</span>
</nav>
<div class="version-context">
<span class="version-package">spool</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["spool"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/spool.report/format-duration.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../spool.report.html">spool.report</a>/</div>
<h1><code>format-duration</code></h1>
</header>

Render elapsed milliseconds at the requested decimal precision.

<hr class="signature-divider">

```roo
(format-duration elapsed-ms options)
```

<hr class="signature-divider">

An absent or invalid `:decimals` option uses integer milliseconds. The
supported range is zero through six decimal places.

<hr class="signature-divider">

## Signature:

```roo
(format-duration elapsed-ms options)
```

| Arg        | Description                                               |
| ---------- | --------------------------------------------------------- |
| elapsed-ms | Non-negative duration in milliseconds, or nil while open. |
| options    | Report options with optional `:decimals`.                 |

### Returns:

Duration string ending in `ms`, or `open`.

</main>
</div>
