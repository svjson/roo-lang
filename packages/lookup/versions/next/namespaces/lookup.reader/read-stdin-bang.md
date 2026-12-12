---
layout: reference
title: lookup.reader/read-stdin!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../lookup.reader.html">lookup.reader</a>
<ol>
<li><a href="read-file-forms-bang.html">read-file-forms!</a></li>
<li><a class="active" href="read-stdin-bang.html">read-stdin!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">lookup next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../lookup.reader.html">lookup.reader</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">read-stdin!</span>
</nav>
<div class="version-context">
<span class="version-package">lookup</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["lookup"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/lookup.reader/read-stdin-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../lookup.reader.html">lookup.reader</a>/</div>
<h1><code>read-stdin!</code></h1>
</header>

Read all standard input as a string.

<hr class="signature-divider">

```roo
(read-stdin!)
```

<hr class="signature-divider">

### Usage:

```roo
(lookup.reader/read-stdin!)
=> "source text"
```

<hr class="signature-divider">

## Signature:

```roo
(read-stdin!)
```

</main>
</div>
