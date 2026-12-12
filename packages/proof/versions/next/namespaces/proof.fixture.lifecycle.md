---
layout: reference
title: proof.fixture.lifecycle
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proof.fixture.lifecycle.html">proof.fixture.lifecycle</a>
<ol>
<li><a href="proof.fixture.lifecycle/prepare.html">prepare</a></li>
<li><a href="proof.fixture.lifecycle/run.html">run</a></li>
<li><a href="proof.fixture.lifecycle/run-scope.html">run-scope</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proof.fixture.lifecycle</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proof.fixture.lifecycle.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proof.fixture.lifecycle

| Symbol                                                | Summary                                                            |
| ----------------------------------------------------- | ------------------------------------------------------------------ |
| [`prepare`](proof.fixture.lifecycle/prepare.html)     | Execute a fixture preparation step with fixture error attribution. |
| [`run`](proof.fixture.lifecycle/run.html)             | Run a consuming scope with a fixture's test hooks.                 |
| [`run-scope`](proof.fixture.lifecycle/run-scope.html) | Execute a resolved fixture scope around the consuming body.        |

</main>
</div>
