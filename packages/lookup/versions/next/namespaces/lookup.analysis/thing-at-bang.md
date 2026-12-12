---
layout: reference
title: lookup.analysis/thing-at!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../lookup.analysis.html">lookup.analysis</a>
<ol>
<li><a class="active" href="thing-at-bang.html">thing-at!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">lookup next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../lookup.analysis.html">lookup.analysis</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">thing-at!</span>
</nav>
<div class="version-context">
<span class="version-package">lookup</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["lookup"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/lookup.analysis/thing-at-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../lookup.analysis.html">lookup.analysis</a>/</div>
<h1><code>thing-at!</code></h1>
</header>

Return lookup information for the Roo form at a source position.

<hr class="signature-divider">

```roo
(thing-at! arg0 arg1 arg2 arg3 arg4)
```

<hr class="signature-divider">

The result includes the selected thing, its source range, and local binding
resolution when the selected thing is a local binding or reference. A
parameter belonging to an indexed top-level function also links to its
owner, signature, and serialized parameter position.

### Usage:

```roo
(lookup.analysis/thing-at! "." "src/app/core.roo" "3" "7" "(ns app.core)")
=> {:status :ok :thing {...}}
```

<hr class="signature-divider">

## Signature:

```roo
(thing-at! arg0 arg1 arg2 arg3 arg4)
```

| Arg  | Description                              |
| ---- | ---------------------------------------- |
| arg0 | Package root used by the lookup command. |
| arg1 | Source file path.                        |
| arg2 | One-based source line as a string.       |
| arg3 | One-based source column as a string.     |
| arg4 | Complete source text to analyze.         |

</main>
</div>
