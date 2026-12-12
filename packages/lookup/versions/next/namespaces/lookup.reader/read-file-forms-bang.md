---
layout: reference
title: lookup.reader/read-file-forms!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../lookup.reader.html">lookup.reader</a>
<ol>
<li><a class="active" href="read-file-forms-bang.html">read-file-forms!</a></li>
<li><a href="read-stdin-bang.html">read-stdin!</a></li>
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
<span aria-current="page">read-file-forms!</span>
</nav>
<div class="version-context">
<span class="version-package">lookup</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["lookup"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/lookup.reader/read-file-forms-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../lookup.reader.html">lookup.reader</a>/</div>
<h1><code>read-file-forms!</code></h1>
</header>

Read a Roo source file into top-level form entries.

<hr class="signature-divider">

```roo
(read-file-forms! arg0)
```

<hr class="signature-divider">

Each entry contains the parsed Roo form and a source map with file, line,
column, start, and end positions.

### Usage:

```roo
(lookup.reader/read-file-forms! "src/app/core.roo")
=> [{:form (ns app.core) :source {...}}]
; or if the file cannot be parsed:
=> [{:error \"Could not read Roo forms from src/app/core.roo: ...\",
:path \"src/app/core.roo\"}]
```

<hr class="signature-divider">

## Signature:

```roo
(read-file-forms! arg0)
```

| Arg  | Description                   |
| ---- | ----------------------------- |
| arg0 | Roo source file path to read. |

</main>
</div>
