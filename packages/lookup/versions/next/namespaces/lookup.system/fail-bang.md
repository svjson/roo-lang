---
layout: reference
title: lookup.system/fail!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../lookup.system.html">lookup.system</a>
<ol>
<li><a class="active" href="fail-bang.html">fail!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">lookup next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../lookup.system.html">lookup.system</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">fail!</span>
</nav>
<div class="version-context">
<span class="version-package">lookup</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["lookup"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/lookup.system/fail-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../lookup.system.html">lookup.system</a>/</div>
<h1><code>fail!</code></h1>
</header>

Fail the current lookup command with an error message.

<hr class="signature-divider">

```roo
(fail! arg0)
```

<hr class="signature-divider">

This is used by command-line paths that need to emit structured output and
then return a non-zero process status.

### Usage:

```roo
(lookup.system/fail! "lookup audit failed")
```

<hr class="signature-divider">

## Signature:

```roo
(fail! arg0)
```

| Arg  | Description              |
| ---- | ------------------------ |
| arg0 | Error message to report. |

</main>
</div>
