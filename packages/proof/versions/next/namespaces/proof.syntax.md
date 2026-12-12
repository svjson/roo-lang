---
layout: reference
title: proof.syntax
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proof.syntax.html">proof.syntax</a>
<ol>
<li><a href="proof.syntax/assert.html">assert</a></li>
<li><a href="proof.syntax/declared-namespace.html">declared-namespace</a></li>
<li><a href="proof.syntax/deftest.html">deftest</a></li>
<li><a href="proof.syntax/expect.html">expect</a></li>
<li><a href="proof.syntax/is.html">is</a></li>
<li><a href="proof.syntax/should.html">should</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proof.syntax</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proof.syntax.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proof.syntax

| Symbol                                                       | Summary                                                      |
| ------------------------------------------------------------ | ------------------------------------------------------------ |
| [`assert`](proof.syntax/assert.html)                         | Assert that an expression is truthy and abort on failure.    |
| [`declared-namespace`](proof.syntax/declared-namespace.html) | Read the namespace declared by a Roo source file.            |
| [`deftest`](proof.syntax/deftest.html)                       | Define and register a test.                                  |
| [`expect`](proof.syntax/expect.html)                         | Assert that an expression is truthy and continue on failure. |
| [`is`](proof.syntax/is.html)                                 | Assert that an expression is truthy and abort on failure.    |
| [`should`](proof.syntax/should.html)                         | Assert that an expression is truthy and abort on failure.    |

</main>
</div>
