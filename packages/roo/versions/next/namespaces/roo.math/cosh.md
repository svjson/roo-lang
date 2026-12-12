---
layout: reference
title: roo.math/cosh
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../roo.math.html">roo.math</a>
<ol>
<li><a href="acos.html">acos</a></li>
<li><a href="asin.html">asin</a></li>
<li><a href="atan.html">atan</a></li>
<li><a href="atan2.html">atan2</a></li>
<li><a href="cos.html">cos</a></li>
<li><a class="active" href="cosh.html">cosh</a></li>
<li><a href="degrees-greater-than-radians.html">degrees-&gt;radians</a></li>
<li><a href="radians-greater-than-degrees.html">radians-&gt;degrees</a></li>
<li><a href="sin.html">sin</a></li>
<li><a href="sinh.html">sinh</a></li>
<li><a href="tan.html">tan</a></li>
<li><a href="tanh.html">tanh</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">roo next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../roo.math.html">roo.math</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">cosh</span>
</nav>
<div class="version-context">
<span class="version-package">roo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["roo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/roo.math/cosh.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../roo.math.html">roo.math</a>/</div>
<h1><code>cosh</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span></div>
</header>

Return the hyperbolic cosine of a number.

<hr class="signature-divider">

```roo
(cosh number)
```

<hr class="signature-divider">

### Computes (e^number + e^-number) / 2. The result is symmetric about zero:

positive and negative inputs of the same magnitude have the same result.
Infinite inputs or results too large to represent produce positive
infinity. A NaN input produces NaN (not a number).

### Usage:

```roo
(roo.math/cosh 0) => 1
(roo.math/cosh 1) ; approximately 1.5430806348152437
```

<hr class="signature-divider">

## Signature:

```roo
(cosh number)
```

| Arg    | Description                               |
| ------ | ----------------------------------------- |
| number | Number whose hyperbolic cosine is sought. |

### Returns:

The hyperbolic cosine of `number`, at least 1, or NaN for a NaN input.

</main>
</div>
