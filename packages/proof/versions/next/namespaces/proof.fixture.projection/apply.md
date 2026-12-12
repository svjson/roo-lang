---
layout: reference
title: proof.fixture.projection/apply
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.projection.html">proof.fixture.projection</a>
<ol>
<li><a class="active" href="apply.html">apply</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.fixture.projection.html">proof.fixture.projection</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">apply</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture.projection/apply.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.projection.html">proof.fixture.projection</a>/</div>
<h1><code>apply</code></h1>
</header>

Retain selected nested paths from a produced fixture.

<hr class="signature-divider">

```roo
(apply value paths)
```

<hr class="signature-divider">

## Signature:

```roo
(apply value paths)
```

| Arg   | Description                                                  |
| ----- | ------------------------------------------------------------ |
| value | Produced fixture data.                                       |
| paths | Nested paths to retain, or nil to retain the complete value. |

### Returns:

The projected map, or the original value when paths are omitted.

</main>
</div>
