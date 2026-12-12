---
layout: reference
title: roo.math/acos
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../roo.math.html">roo.math</a>
<ol>
<li><a class="active" href="acos.html">acos</a></li>
<li><a href="asin.html">asin</a></li>
<li><a href="atan.html">atan</a></li>
<li><a href="atan2.html">atan2</a></li>
<li><a href="cos.html">cos</a></li>
<li><a href="cosh.html">cosh</a></li>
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
<span aria-current="page">acos</span>
</nav>
<div class="version-context">
<span class="version-package">roo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["roo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/roo.math/acos.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../roo.math.html">roo.math</a>/</div>
<h1><code>acos</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span></div>
</header>

Return the inverse cosine of a number.

<hr class="signature-divider">

```roo
(acos number)
```

<hr class="signature-divider">

Computes the principal angle whose cosine is `number`. Inputs outside
the interval [-1, 1] have no real inverse cosine and produce NaN
(not a number). Inputs are not clamped to this interval.

### Usage:

```roo
(roo.math/acos 1) => 0
(roo.math/acos 0) ; approximately 1.5707963267948966
```

<hr class="signature-divider">

## Signature:

```roo
(acos number)
```

| Arg    | Description                                   |
| ------ | --------------------------------------------- |
| number | Cosine of the angle to recover, from -1 to 1. |

### Returns:

The inverse cosine of `number`, in radians between 0 and PI,
inclusive, or NaN if the input is outside [-1, 1] or is itself NaN.

</main>
</div>
