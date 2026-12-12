---
layout: reference
title: proofread.command.fixup/fix-file!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proofread.command.fixup.html">proofread.command.fixup</a>
<ol>
<li><a href="command.html">command</a></li>
<li><a href="execute-bang.html">execute!</a></li>
<li><a class="active" href="fix-file-bang.html">fix-file!</a></li>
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
<span aria-current="page">fix-file!</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proofread.command.fixup/fix-file-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proofread.command.fixup.html">proofread.command.fixup</a>/</div>
<h1><code>fix-file!</code></h1>
</header>

Fix one file on the application worker.

<hr class="signature-divider">

```roo
(fix-file! widget-session file input-options options)
```

<hr class="signature-divider">

## Signature:

```roo
(fix-file! widget-session file input-options options)
```

| Arg            | Description                                               |
| -------------- | --------------------------------------------------------- |
| widget-session | Voodoo session owned by the parent runtime.               |
| file           | Filesystem path or logical standard-input filename.       |
| input-options  | Input options, optionally containing in-memory `:source`. |
| options        | Normalized fixup rule-selection options.                  |

### Returns:

A transferable settled fixup result. Worker failures terminate the command
with a controlled diagnostic.

</main>
</div>
