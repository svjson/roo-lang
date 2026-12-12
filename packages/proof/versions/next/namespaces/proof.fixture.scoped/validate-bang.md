---
layout: reference
title: proof.fixture.scoped/validate!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.scoped.html">proof.fixture.scoped</a>
<ol>
<li><a href="declare.html">declare</a></li>
<li><a href="produce.html">produce</a></li>
<li><a class="active" href="validate-bang.html">validate!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.fixture.scoped.html">proof.fixture.scoped</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">validate!</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture.scoped/validate-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.scoped.html">proof.fixture.scoped</a>/</div>
<h1><code>validate!</code></h1>
</header>

Validate options for a scoped fixture.

<hr class="signature-divider">

```roo
(validate! opts)
```

<hr class="signature-divider">

Scoped fixtures have no storage or projection policy.

<hr class="signature-divider">

## Signature:

```roo
(validate! opts)
```

| Arg  | Description                                                   |
| ---- | ------------------------------------------------------------- |
| opts | Fixture declaration options, including any per-use overrides. |

### Returns:

The validated options map.

</main>
</div>
