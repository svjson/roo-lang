---
layout: reference
title: proof.assertion/equality-failure
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.assertion.html">proof.assertion</a>
<ol>
<li><a class="active" href="equality-failure.html">equality-failure</a></li>
<li><a href="failure.html">failure</a></li>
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
<span aria-current="page">equality-failure</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.assertion/equality-failure.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.assertion.html">proof.assertion</a>/</div>
<h1><code>equality-failure</code></h1>
</header>

Describe an equality assertion failure.

<hr class="signature-divider">

```roo
(equality-failure expected actual)
```

<hr class="signature-divider">

## Signature:

```roo
(equality-failure expected actual)
```

| Arg      | Description               |
| -------- | ------------------------- |
| expected | Evaluated expected value. |
| actual   | Evaluated actual value.   |

### Returns:

A failure map containing `:message`. When either pretty-printed value spans
multiple lines, the map also contains `:diff`, an ordered edit script over
those lines.

</main>
</div>
