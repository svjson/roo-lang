---
layout: reference
title: proof.syntax.fixture/using-cache-fixture
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.syntax.fixture.html">proof.syntax.fixture</a>
<ol>
<li><a href="deffixture.html">deffixture</a></li>
<li><a class="active" href="using-cache-fixture.html">using-cache-fixture</a></li>
<li><a href="using-fixtures.html">using-fixtures</a></li>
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
<span aria-current="page">using-cache-fixture</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.syntax.fixture/using-cache-fixture.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.syntax.fixture.html">proof.syntax.fixture</a>/</div>
<h1><code>using-cache-fixture</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span> <span class="symbol-metadata-separator" aria-hidden="true">·</span> <span>See also: <code>proof.fixture/using-persistent-fixture</code></span></div>
</header>

Bind an in-process cached fixture value while evaluating a body.

<hr class="signature-divider">

```roo
(using-cache-fixture binding body...)
```

<hr class="signature-divider">

The generator runs only when the key is absent from the fixture cache.
Options may select stable paths from the generated value.

```roo
(using-cache-fixture [account "account/default" create-account]
(is account))
```

<hr class="signature-divider">

## Signature:

```roo
(using-cache-fixture binding body...)
```

| Arg     | Description                                                 |
| ------- | ----------------------------------------------------------- |
| binding | Vector of binding, cache key, generator, and optional opts. |
| body... | Forms evaluated with the generated value bound.             |

### Returns:

The value of the final body form.

</main>
</div>
