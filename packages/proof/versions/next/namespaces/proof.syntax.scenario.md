---
layout: reference
title: proof.syntax.scenario
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proof.syntax.scenario.html">proof.syntax.scenario</a>
<ol>
<li><a href="proof.syntax.scenario/given.html">given</a></li>
<li><a href="proof.syntax.scenario/then.html">then</a></li>
<li><a href="proof.syntax.scenario/when.html">when</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proof.syntax.scenario</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proof.syntax.scenario.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proof.syntax.scenario

| Symbol                                      | Summary                                         |
| ------------------------------------------- | ----------------------------------------------- |
| [`given`](proof.syntax.scenario/given.html) | Seed the current state of a test scenario.      |
| [`then`](proof.syntax.scenario/then.html)   | Observe the current state of a test scenario.   |
| [`when`](proof.syntax.scenario/when.html)   | Transform the current state of a test scenario. |

</main>
</div>
