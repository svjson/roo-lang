---
layout: reference
title: proofread.command
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proofread.command.html">proofread.command</a>
<ol>
<li><a href="proofread.command/await-execution-bang.html">await-execution!</a></li>
<li><a href="proofread.command/collect-files-bang.html">collect-files!</a></li>
<li><a href="proofread.command/diagnostic-count.html">diagnostic-count</a></li>
<li><a href="proofread.command/input-validation-errors.html">input-validation-errors</a></li>
<li><a href="proofread.command/record-file-result-bang.html">record-file-result!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proofread next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proofread.command</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proofread.command.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proofread.command

| Symbol                                                                      | Summary                                                            |
| --------------------------------------------------------------------------- | ------------------------------------------------------------------ |
| [`await-execution!`](proofread.command/await-execution-bang.html)           | Animate a status widget until a worker execution becomes terminal. |
| [`collect-files!`](proofread.command/collect-files-bang.html)               | Discover Proofread inputs on the application worker.               |
| [`diagnostic-count`](proofread.command/diagnostic-count.html)               | Count diagnostics with a given severity.                           |
| [`input-validation-errors`](proofread.command/input-validation-errors.html) | Return semantic diagnostics for source command inputs.             |
| [`record-file-result!`](proofread.command/record-file-result-bang.html)     | Count and report a completed file result.                          |

</main>
</div>
