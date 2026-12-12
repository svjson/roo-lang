---
layout: reference
title: proof.fixture.value
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proof.fixture.value.html">proof.fixture.value</a>
<ol>
<li><a href="proof.fixture.value/declare.html">declare</a></li>
<li><a href="proof.fixture.value/produce.html">produce</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proof.fixture.value</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proof.fixture.value.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proof.fixture.value

| Symbol                                        | Summary                                                             |
| --------------------------------------------- | ------------------------------------------------------------------- |
| [`declare`](proof.fixture.value/declare.html) | Interpret a value fixture declaration.                              |
| [`produce`](proof.fixture.value/produce.html) | Produce or retrieve a value fixture through its configured storage. |

</main>
</div>
