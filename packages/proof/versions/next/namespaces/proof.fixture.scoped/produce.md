---
layout: reference
title: proof.fixture.scoped/produce
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.scoped.html">proof.fixture.scoped</a>
<ol>
<li><a href="declare.html">declare</a></li>
<li><a class="active" href="produce.html">produce</a></li>
<li><a href="validate-bang.html">validate!</a></li>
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
<span aria-current="page">produce</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture.scoped/produce.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.scoped.html">proof.fixture.scoped</a>/</div>
<h1><code>produce</code></h1>
</header>

Produce a scoped fixture for one execution.

<hr class="signature-divider">

```roo
(produce generate config & dependencies)
```

<hr class="signature-divider">

Evaluate the lazy declaration body once. If it returns a function, invoke
that function with configuration followed by prepared dependencies; otherwise
use its result directly.

<hr class="signature-divider">

## Signature:

```roo
(produce generate config & dependencies)
```

| Arg          | Description                                             |
| ------------ | ------------------------------------------------------- |
| generate     | Zero-argument declaration body.                         |
| config       | Test-local configuration, or nil.                       |
| dependencies | Optional prepared fixtures in producer parameter order. |

### Returns:

The produced fixture.

</main>
</div>
