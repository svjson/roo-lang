---
layout: reference
title: proof.fixture.scoped
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proof.fixture.scoped.html">proof.fixture.scoped</a>
<ol>
<li><a href="proof.fixture.scoped/declare.html">declare</a></li>
<li><a href="proof.fixture.scoped/produce.html">produce</a></li>
<li><a href="proof.fixture.scoped/validate-bang.html">validate!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proof.fixture.scoped</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proof.fixture.scoped.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proof.fixture.scoped

| Symbol                                                 | Summary                                                               |
| ------------------------------------------------------ | --------------------------------------------------------------------- |
| [`declare`](proof.fixture.scoped/declare.html)         | Interpret a scoped fixture declaration and its producer dependencies. |
| [`produce`](proof.fixture.scoped/produce.html)         | Produce a scoped fixture for one execution.                           |
| [`validate!`](proof.fixture.scoped/validate-bang.html) | Validate options for a scoped fixture.                                |

</main>
</div>
