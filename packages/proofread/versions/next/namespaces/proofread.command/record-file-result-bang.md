---
layout: reference
title: proofread.command/record-file-result!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proofread.command.html">proofread.command</a>
<ol>
<li><a href="await-execution-bang.html">await-execution!</a></li>
<li><a href="collect-files-bang.html">collect-files!</a></li>
<li><a href="diagnostic-count.html">diagnostic-count</a></li>
<li><a href="input-validation-errors.html">input-validation-errors</a></li>
<li><a class="active" href="record-file-result-bang.html">record-file-result!</a></li>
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
<span aria-current="page">record-file-result!</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proofread.command/record-file-result-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proofread.command.html">proofread.command</a>/</div>
<h1><code>record-file-result!</code></h1>
</header>

Count and report a completed file result.

<hr class="signature-divider">

```roo
(record-file-result! run-result file-result)
```

<hr class="signature-divider">

## Signature:

```roo
(record-file-result! run-result file-result)
```

| Arg         | Description                                            |
| ----------- | ------------------------------------------------------ |
| run-result  | Map containing the current `:summary` and `:reporter`. |
| file-result | Completed inspection or fixup result.                  |

### Returns:

The run-result with updated common summary counts and reporter state. Other
fields and command-specific summary counts are preserved.

</main>
</div>
