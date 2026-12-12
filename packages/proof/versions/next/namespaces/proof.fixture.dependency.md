---
layout: reference
title: proof.fixture.dependency
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proof.fixture.dependency.html">proof.fixture.dependency</a>
<ol>
<li><a href="proof.fixture.dependency/declare-bang.html">declare!</a></li>
<li><a href="proof.fixture.dependency/expand-bang.html">expand!</a></li>
<li><a href="proof.fixture.dependency/order-bang.html">order!</a></li>
<li><a href="proof.fixture.dependency/plan.html">plan</a></li>
<li><a href="proof.fixture.dependency/request.html">request</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proof.fixture.dependency</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proof.fixture.dependency.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proof.fixture.dependency

| Symbol                                                   | Summary                                                                |
| -------------------------------------------------------- | ---------------------------------------------------------------------- |
| [`declare!`](proof.fixture.dependency/declare-bang.html) | Add a request to the execution's alias table.                          |
| [`expand!`](proof.fixture.dependency/expand-bang.html)   | Discover the providers and configuration needed by one binding.        |
| [`order!`](proof.fixture.dependency/order-bang.html)     | Append a binding after its prerequisites, rejecting dependency cycles. |
| [`plan`](proof.fixture.dependency/plan.html)             | Resolve an execution's dependency graph before producing fixtures.     |
| [`request`](proof.fixture.dependency/request.html)       | Normalize a declared dependency binding.                               |

</main>
</div>
