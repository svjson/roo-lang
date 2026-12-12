---
layout: reference
title: proof.syntax.fixture
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proof.syntax.fixture.html">proof.syntax.fixture</a>
<ol>
<li><a href="proof.syntax.fixture/deffixture.html">deffixture</a></li>
<li><a href="proof.syntax.fixture/using-cache-fixture.html">using-cache-fixture</a></li>
<li><a href="proof.syntax.fixture/using-fixtures.html">using-fixtures</a></li>
<li><a href="proof.syntax.fixture/using-persistent-fixture.html">using-persistent-fixture</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proof.syntax.fixture</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proof.syntax.fixture.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proof.syntax.fixture

| Symbol                                                                           | Summary                                                          |
| -------------------------------------------------------------------------------- | ---------------------------------------------------------------- |
| [`deffixture`](proof.syntax.fixture/deffixture.html)                             | Declare a named fixture provider.                                |
| [`using-cache-fixture`](proof.syntax.fixture/using-cache-fixture.html)           | Bind an in-process cached fixture value while evaluating a body. |
| [`using-fixtures`](proof.syntax.fixture/using-fixtures.html)                     | Bind declared fixture values while evaluating a body.            |
| [`using-persistent-fixture`](proof.syntax.fixture/using-persistent-fixture.html) | Bind a filesystem-backed fixture value while evaluating a body.  |

</main>
</div>
