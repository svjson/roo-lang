---
layout: reference
title: proof.fixture.value/produce
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.value.html">proof.fixture.value</a>
<ol>
<li><a href="declare.html">declare</a></li>
<li><a class="active" href="produce.html">produce</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.fixture.value.html">proof.fixture.value</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">produce</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture.value/produce.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.value.html">proof.fixture.value</a>/</div>
<h1><code>produce</code></h1>
</header>

Produce or retrieve a value fixture through its configured storage.

<hr class="signature-divider">

```roo
(produce name generate opts)
```

<hr class="signature-divider">

## Signature:

```roo
(produce name generate opts)
```

| Arg      | Description                                   |
| -------- | --------------------------------------------- |
| name     | Fixture name used as the default storage key. |
| generate | Zero-argument lazy declaration body.          |
| opts     | Value storage and projection options.         |

### Returns:

The stored fixture value, including function values without invocation.

</main>
</div>
