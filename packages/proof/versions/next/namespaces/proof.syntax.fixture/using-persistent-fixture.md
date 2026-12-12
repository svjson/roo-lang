---
layout: reference
title: proof.syntax.fixture/using-persistent-fixture
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.syntax.fixture.html">proof.syntax.fixture</a>
<ol>
<li><a href="deffixture.html">deffixture</a></li>
<li><a href="using-cache-fixture.html">using-cache-fixture</a></li>
<li><a href="using-fixtures.html">using-fixtures</a></li>
<li><a class="active" href="using-persistent-fixture.html">using-persistent-fixture</a></li>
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
<span aria-current="page">using-persistent-fixture</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.syntax.fixture/using-persistent-fixture.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.syntax.fixture.html">proof.syntax.fixture</a>/</div>
<h1><code>using-persistent-fixture</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span> <span class="symbol-metadata-separator" aria-hidden="true">·</span> <span>See also: <code>proof.fixture/using-cache-fixture</code></span></div>
</header>

Bind a filesystem-backed fixture value while evaluating a body.

<hr class="signature-divider">

```roo
(using-persistent-fixture binding body...)
```

<hr class="signature-divider">

The generator creates or refreshes a persisted fixture document. Options
may control versioning, refresh behavior, and projected paths.

```roo
(using-persistent-fixture
[world "world/default.edn" create-world {:version 1}]
(is world))
```

<hr class="signature-divider">

## Signature:

```roo
(using-persistent-fixture binding body...)
```

| Arg     | Description                                                     |
| ------- | --------------------------------------------------------------- |
| binding | Vector of binding, relative path, generator, and optional opts. |
| body... | Forms evaluated with the persisted value bound.                 |

### Returns:

The value of the final body form.

</main>
</div>
