---
layout: reference
title: proofread.command.fixup
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proofread.command.fixup.html">proofread.command.fixup</a>
<ol>
<li><a href="proofread.command.fixup/command.html">command</a></li>
<li><a href="proofread.command.fixup/execute-bang.html">execute!</a></li>
<li><a href="proofread.command.fixup/fix-file-bang.html">fix-file!</a></li>
<li><a href="proofread.command.fixup/record-file-result-bang.html">record-file-result!</a></li>
<li><a href="proofread.command.fixup/validation-errors.html">validation-errors</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proofread next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proofread.command.fixup</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proofread.command.fixup.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proofread.command.fixup

| Symbol                                                                        | Summary                                                            |
| ----------------------------------------------------------------------------- | ------------------------------------------------------------------ |
| [`command`](proofread.command.fixup/command.html)                             | cli-trooper declaration for Proofread's `fixup` command.           |
| [`execute!`](proofread.command.fixup/execute-bang.html)                       | Apply eligible Proofread replacements with parsed command options. |
| [`fix-file!`](proofread.command.fixup/fix-file-bang.html)                     | Fix one file on the application worker.                            |
| [`record-file-result!`](proofread.command.fixup/record-file-result-bang.html) | Add a completed fixup result to the running command result.        |
| [`validation-errors`](proofread.command.fixup/validation-errors.html)         | Return semantic diagnostics for parsed fixup options.              |

</main>
</div>
