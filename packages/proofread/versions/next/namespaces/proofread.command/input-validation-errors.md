---
layout: reference
title: proofread.command/input-validation-errors
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proofread.command.html">proofread.command</a>
<ol>
<li><a href="await-execution-bang.html">await-execution!</a></li>
<li><a href="collect-files-bang.html">collect-files!</a></li>
<li><a href="diagnostic-count.html">diagnostic-count</a></li>
<li><a class="active" href="input-validation-errors.html">input-validation-errors</a></li>
<li><a href="record-file-result-bang.html">record-file-result!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proofread next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proofread.command.html">proofread.command</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">input-validation-errors</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proofread.command/input-validation-errors.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proofread.command.html">proofread.command</a>/</div>
<h1><code>input-validation-errors</code></h1>
</header>

Return semantic diagnostics for source command inputs.

<hr class="signature-divider">

```roo
(input-validation-errors options)
```

<hr class="signature-divider">

## Signature:

```roo
(input-validation-errors options)
```

| Arg     | Description                                                          |
| ------- | -------------------------------------------------------------------- |
| options | Parsed command options containing `:files` and<br>`:stdin-filename`. |

### Returns:

A diagnostic vector when standard input conflicts with positional inputs or
neither input form was supplied; otherwise an empty vector.

</main>
</div>
