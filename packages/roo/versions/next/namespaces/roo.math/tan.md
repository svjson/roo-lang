---
layout: reference
title: roo.math/tan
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
<li><a href="cosh.html">cosh</a></li>
<li><a href="degrees-greater-than-radians.html">degrees-&gt;radians</a></li>
<li><a href="radians-greater-than-degrees.html">radians-&gt;degrees</a></li>
<li><a href="sin.html">sin</a></li>
<li><a href="sinh.html">sinh</a></li>
<li><a class="active" href="tan.html">tan</a></li>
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
<span aria-current="page">tan</span>
</nav>
<div class="version-context">
<span class="version-package">roo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["roo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/roo.math/tan.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../roo.math.html">roo.math</a>/</div>
<h1><code>tan</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span></div>
</header>

Return the tangent of an angle.

<hr class="signature-divider">

```roo
(tan angle)
```

<hr class="signature-divider">

Computes the ratio of sine to cosine at `angle` radians. The tangent
is periodic with period PI and preserves the sign of zero. Near odd
multiples of PI/2, small changes in the angle can produce
very large changes in the result; floating-point approximations of these
angles do not represent exact poles.

### Usage:

```roo
(roo.math/tan 0) => 0
(roo.math/tan 0.5) ; approximately 0.5463024898437905
```

<hr class="signature-divider">

## Signature:

```roo
(tan angle)
```

| Arg   | Description       |
| ----- | ----------------- |
| angle | Angle in radians. |

### Returns:

The tangent of `angle`.

</main>
</div>
