---
layout: reference
title: proof.fixture.dependency/declare!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.dependency.html">proof.fixture.dependency</a>
<ol>
<li><a class="active" href="declare-bang.html">declare!</a></li>
<li><a href="expand-bang.html">expand!</a></li>
<li><a href="order-bang.html">order!</a></li>
<li><a href="plan.html">plan</a></li>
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
<span aria-current="page">declare!</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture.dependency/declare-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.dependency.html">proof.fixture.dependency</a>/</div>
<h1><code>declare!</code></h1>
</header>

Add a request to the execution's alias table.

<hr class="signature-divider">

```roo
(declare! registry graph node)
```

<hr class="signature-divider">

Repeated aliases must identify the same provider and compatible option
defaults. Test binding overrides are evaluated later with their prerequisites.

<hr class="signature-divider">

## Signature:

```roo
(declare! registry graph node)
```

| Arg      | Description                     |
| -------- | ------------------------------- |
| registry | Declared providers.             |
| graph    | Execution-local planning state. |
| node     | Normalized fixture request.     |

### Returns:

The request's binding.

</main>
</div>
