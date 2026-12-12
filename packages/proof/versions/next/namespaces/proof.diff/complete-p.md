---
layout: reference
title: proof.diff/complete?
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.diff.html">proof.diff</a>
<ol>
<li><a href="backtrack.html">backtrack</a></li>
<li><a class="active" href="complete-p.html">complete?</a></li>
<li><a href="frontier.html">frontier</a></li>
<li><a href="make.html">make</a></li>
<li><a href="snake.html">snake</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.diff.html">proof.diff</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">complete?</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.diff/complete-p.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.diff.html">proof.diff</a>/</div>
<h1><code>complete?</code></h1>
</header>

Test whether a frontier row reaches the end of both inputs.

<hr class="signature-divider">

```roo
(complete? row left-count right-count)
```

<hr class="signature-divider">

## Signature:

```roo
(complete? row left-count right-count)
```

| Arg         | Description |
| ----------- | ----------- |
| row         |             |
| left-count  |             |
| right-count |             |

</main>
</div>
