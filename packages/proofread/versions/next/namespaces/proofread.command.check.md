---
layout: reference
title: proofread.command.check
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proofread.command.check.html">proofread.command.check</a>
<ol>
<li><a href="proofread.command.check/command.html">command</a></li>
<li><a href="proofread.command.check/execute-bang.html">execute!</a></li>
<li><a href="proofread.command.check/inspect-file-bang.html">inspect-file!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proofread next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proofread.command.check</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proofread.command.check.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proofread.command.check

| Symbol                                                            | Summary                                                  |
| ----------------------------------------------------------------- | -------------------------------------------------------- |
| [`command`](proofread.command.check/command.html)                 | cli-trooper declaration for Proofread's `check` command. |
| [`execute!`](proofread.command.check/execute-bang.html)           | Run proofread checks with parsed command options.        |
| [`inspect-file!`](proofread.command.check/inspect-file-bang.html) | Inspect one file on the application worker.              |

</main>
</div>
