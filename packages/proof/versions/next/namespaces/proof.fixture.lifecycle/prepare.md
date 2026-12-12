---
layout: reference
title: proof.fixture.lifecycle/prepare
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.lifecycle.html">proof.fixture.lifecycle</a>
<ol>
<li><a class="active" href="prepare.html">prepare</a></li>
<li><a href="run.html">run</a></li>
<li><a href="run-scope.html">run-scope</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.fixture.lifecycle.html">proof.fixture.lifecycle</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">prepare</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture.lifecycle/prepare.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.lifecycle.html">proof.fixture.lifecycle</a>/</div>
<h1><code>prepare</code></h1>
</header>

Execute a fixture preparation step with fixture error attribution.

<hr class="signature-divider">

```roo
(prepare binding action)
```

<hr class="signature-divider">

Assertion aborts during preparation are errors, just like other failures.

<hr class="signature-divider">

## Signature:

```roo
(prepare binding action)
```

| Arg     | Description                                |
| ------- | ------------------------------------------ |
| binding | Local fixture binding used in diagnostics. |
| action  | Zero-argument preparation step.            |

### Returns:

The preparation result.

</main>
</div>
