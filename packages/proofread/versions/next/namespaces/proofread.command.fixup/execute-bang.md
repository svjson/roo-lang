---
layout: reference
title: proofread.command.fixup/execute!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proofread.command.fixup.html">proofread.command.fixup</a>
<ol>
<li><a href="command.html">command</a></li>
<li><a class="active" href="execute-bang.html">execute!</a></li>
<li><a href="fix-file-bang.html">fix-file!</a></li>
<li><a href="record-file-result-bang.html">record-file-result!</a></li>
<li><a href="validation-errors.html">validation-errors</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proofread next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proofread.command.fixup.html">proofread.command.fixup</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">execute!</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proofread.command.fixup/execute-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proofread.command.fixup.html">proofread.command.fixup</a>/</div>
<h1><code>execute!</code></h1>
</header>

Apply eligible Proofread replacements with parsed command options.

<hr class="signature-divider">

```roo
(execute! context options)
```

<hr class="signature-divider">

## Signature:

```roo
(execute! context options)
```

| Arg     | Description           |
| ------- | --------------------- |
| context |                       |
| options | Parsed fixup options. |

### Returns:

A summary map when no error diagnostics remain.

- `_context`: The cli-trooper invocation context.

### Returns:

A summary map when no error diagnostics remain.

</main>
</div>
