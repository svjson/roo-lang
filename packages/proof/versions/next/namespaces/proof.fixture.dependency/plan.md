---
layout: reference
title: proof.fixture.dependency/plan
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.dependency.html">proof.fixture.dependency</a>
<ol>
<li><a href="declare-bang.html">declare!</a></li>
<li><a href="expand-bang.html">expand!</a></li>
<li><a href="order-bang.html">order!</a></li>
<li><a class="active" href="plan.html">plan</a></li>
<li><a href="request.html">request</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.fixture.dependency.html">proof.fixture.dependency</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">plan</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture.dependency/plan.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.dependency.html">proof.fixture.dependency</a>/</div>
<h1><code>plan</code></h1>
</header>

Resolve an execution's dependency graph before producing fixtures.

<hr class="signature-divider">

```roo
(plan registry requests config)
```

<hr class="signature-divider">

Test configuration overrides fixture-declared defaults by alias. Conflicting
providers, option defaults, configuration defaults, and cycles are errors.

<hr class="signature-divider">

## Signature:

```roo
(plan registry requests config)
```

| Arg      | Description                             |
| -------- | --------------------------------------- |
| registry | Declared providers.                     |
| requests | Root fixture requests in binding order. |
| config   | Test configuration keyed by alias.      |

### Returns:

Dependency-ordered requests and their effective configuration.

</main>
</div>
