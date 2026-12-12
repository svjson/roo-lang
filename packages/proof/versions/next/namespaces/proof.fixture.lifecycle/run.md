---
layout: reference
title: proof.fixture.lifecycle/run
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.lifecycle.html">proof.fixture.lifecycle</a>
<ol>
<li><a href="prepare.html">prepare</a></li>
<li><a class="active" href="run.html">run</a></li>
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
<span aria-current="page">run</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture.lifecycle/run.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.lifecycle.html">proof.fixture.lifecycle</a>/</div>
<h1><code>run</code></h1>
</header>

Run a consuming scope with a fixture's test hooks.

<hr class="signature-divider">

```roo
(run binding fixture generate config body)
```

<hr class="signature-divider">

The kind implementation supplies hooks and optional value isolation. Cleanup
is attempted once a value has been produced, including when setup fails.

<hr class="signature-divider">

## Signature:

```roo
(run binding fixture generate config body)
```

| Arg      | Description                                             |
| -------- | ------------------------------------------------------- |
| binding  | Local fixture binding used in diagnostics.              |
| fixture  | Executable binding supplied by the kind implementation. |
| generate | Zero-argument fixture producer.                         |
| config   | Test-local configuration, or nil.                       |
| body     | Function receiving the prepared fixture.                |

### Returns:

Proof's lifecycle result envelope with ordered cleanup diagnostics.

</main>
</div>
