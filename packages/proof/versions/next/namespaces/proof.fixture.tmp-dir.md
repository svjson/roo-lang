---
layout: reference
title: proof.fixture.tmp-dir
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proof.fixture.tmp-dir.html">proof.fixture.tmp-dir</a>
<ol>
<li><a href="proof.fixture.tmp-dir/create-bang.html">create!</a></li>
<li><a href="proof.fixture.tmp-dir/remove-bang.html">remove!</a></li>
<li><a href="proof.fixture.tmp-dir/validate-bang.html">validate!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proof.fixture.tmp-dir</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proof.fixture.tmp-dir.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proof.fixture.tmp-dir

| Symbol                                                  | Summary                                                     |
| ------------------------------------------------------- | ----------------------------------------------------------- |
| [`create!`](proof.fixture.tmp-dir/create-bang.html)     | Create one temporary directory for a fixture usage.         |
| [`remove!`](proof.fixture.tmp-dir/remove-bang.html)     | Remove the directory produced for this fixture usage.       |
| [`validate!`](proof.fixture.tmp-dir/validate-bang.html) | Reject unsafe directory targets before creation or cleanup. |

</main>
</div>
