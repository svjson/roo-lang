---
layout: reference
title: proof.syntax.fixture/using-fixtures
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.syntax.fixture.html">proof.syntax.fixture</a>
<ol>
<li><a href="deffixture.html">deffixture</a></li>
<li><a href="using-cache-fixture.html">using-cache-fixture</a></li>
<li><a class="active" href="using-fixtures.html">using-fixtures</a></li>
<li><a href="using-persistent-fixture.html">using-persistent-fixture</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.syntax.fixture.html">proof.syntax.fixture</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">using-fixtures</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.syntax.fixture/using-fixtures.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.syntax.fixture.html">proof.syntax.fixture</a>/</div>
<h1><code>using-fixtures</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span> <span class="symbol-metadata-separator" aria-hidden="true">·</span> <span>See also: <code>proof.fixture/deffixture</code></span></div>
</header>

Bind declared fixture values while evaluating a body.

<hr class="signature-divider">

```roo
(using-fixtures fixtures body...)
```

<hr class="signature-divider">

Each fixture spec names a declared fixture and may provide a local
binding and declaration-option overrides. An optional configuration map
before the vector supplies expressions keyed by local binding symbols.
Roo fixture lifecycle code drives preparation and reverse cleanup.

```roo
(using-fixtures [[account account-fixture]
settings-fixture]
(is account))
```

<hr class="signature-divider">

## Signature:

```roo
(using-fixtures fixtures body...)
```

| Arg      | Description                                        |
| -------- | -------------------------------------------------- |
| fixtures | Vector of fixture symbols or fixture spec vectors. |
| body...  | Forms evaluated with the fixture bindings.         |

### Returns:

A lifecycle result envelope, or the body result for an empty vector.

</main>
</div>
