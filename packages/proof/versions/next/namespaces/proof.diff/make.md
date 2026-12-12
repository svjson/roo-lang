---
layout: reference
title: proof.diff/make
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.diff.html">proof.diff</a>
<ol>
<li><a href="backtrack.html">backtrack</a></li>
<li><a href="complete-p.html">complete?</a></li>
<li><a href="frontier.html">frontier</a></li>
<li><a class="active" href="make.html">make</a></li>
<li><a href="snake.html">snake</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.diff.html">proof.diff</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">make</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.diff/make.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.diff.html">proof.diff</a>/</div>
<h1><code>make</code></h1>
</header>

Produce a shortest ordered edit script for two sequences.

<hr class="signature-divider">

```roo
(make left right)
```

<hr class="signature-divider">

Values shared by both sequences produce `:equal` records. Values found only
in `left` produce `:delete` records, and values found only in `right`
produce `:insert` records. The values are retained without formatting so
callers can render or otherwise interpret the edit script themselves.

### Usage:

```roo
(make [:a :b] [:a :c :b])
=> [{:kind :equal
:value :a}
{:kind :insert
:value :c}
{:kind :equal
:value :b}]
```

<hr class="signature-divider">

## Signature:

```roo
(make left right)
```

| Arg   | Description                 |
| ----- | --------------------------- |
| left  | First sequence to compare.  |
| right | Second sequence to compare. |

### Returns:

A vector of edit records in source order. Each record contains `:kind`, with
the value `:equal`, `:delete`, or `:insert`, and `:value`, containing the
corresponding sequence value.

</main>
</div>
