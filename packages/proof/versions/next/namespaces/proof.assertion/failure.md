---
layout: reference
title: proof.assertion/failure
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.assertion.html">proof.assertion</a>
<ol>
<li><a href="equality-failure.html">equality-failure</a></li>
<li><a class="active" href="failure.html">failure</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.assertion.html">proof.assertion</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">failure</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.assertion/failure.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.assertion.html">proof.assertion</a>/</div>
<h1><code>failure</code></h1>
</header>

Describe a failed assertion.

<hr class="signature-divider">

```roo
(failure kind form expected actual)
```

<hr class="signature-divider">

Approximate equality failures prefix the expected value with `~` and use
the same structured diff as exact equality failures.

<hr class="signature-divider">

## Signature:

```roo
(failure kind form expected actual)
```

| Arg      | Description                                                            |
| -------- | ---------------------------------------------------------------------- |
| kind     | Assertion kind keyword: `:equality`, `:approx-equality`, or `:truthy`. |
| form     | Source text for the assertion expression.                              |
| expected | Evaluated expected value for equality assertions.                      |
| actual   | Evaluated actual value for equality assertions.                        |

### Returns:

A failure map containing `:message` and any structured diagnostics supplied
by the assertion kind.

</main>
</div>
