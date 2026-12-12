---
layout: reference
title: proof.syntax.fixture/deffixture
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.syntax.fixture.html">proof.syntax.fixture</a>
<ol>
<li><a class="active" href="deffixture.html">deffixture</a></li>
<li><a href="using-cache-fixture.html">using-cache-fixture</a></li>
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
<span aria-current="page">deffixture</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.syntax.fixture/deffixture.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.syntax.fixture.html">proof.syntax.fixture</a>/</div>
<h1><code>deffixture</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span> <span class="symbol-metadata-separator" aria-hidden="true">·</span> <span>See also: <code>proof.fixture/using-fixtures</code></span></div>
</header>

Declare a named fixture provider.

<hr class="signature-divider">

```roo
(deffixture name options body...)
```

<hr class="signature-divider">

An inline scoped producer declares dependencies after its configuration parameter.
The public `proof.fixture/deffixture` binding re-exports this form.

```roo
(deffixture account
{:storage :cache}
(create-account))
```

<hr class="signature-divider">

## Signature:

```roo
(deffixture name options body...)
```

| Arg     | Description                               |
| ------- | ----------------------------------------- |
| name    | Symbol identifying the fixture.           |
| options | Fixture kind, storage, and test-hook map. |
| body... | Forms that generate the fixture value.    |

### Returns:

The fixture name.

</main>
</div>
