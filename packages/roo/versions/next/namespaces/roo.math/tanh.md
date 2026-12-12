---
layout: reference
title: roo.math/tanh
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
<li><a href="tan.html">tan</a></li>
<li><a class="active" href="tanh.html">tanh</a></li>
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
<span aria-current="page">tanh</span>
</nav>
<div class="version-context">
<span class="version-package">roo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["roo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/roo.math/tanh.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../roo.math.html">roo.math</a>/</div>
<h1><code>tanh</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span></div>
</header>

Return the hyperbolic tangent of a number.

<hr class="signature-divider">

```roo
(tanh number)
```

<hr class="signature-divider">

Computes the ratio of hyperbolic sine to hyperbolic cosine, preserving
the sign of the input, including zero. Results approach -1 and 1 as the
input decreases or increases, and may round to these limits for large
finite inputs. Negative and positive infinity produce -1 and 1 respectively.
A NaN input produces NaN (not a number).

### Usage:

```roo
(roo.math/tanh 0) => 0
(roo.math/tanh 1) ; approximately 0.7615941559557649
```

<hr class="signature-divider">

## Signature:

```roo
(tanh number)
```

| Arg    | Description                                |
| ------ | ------------------------------------------ |
| number | Number whose hyperbolic tangent is sought. |

### Returns:

The hyperbolic tangent of `number`, between -1 and 1, inclusive,
or NaN for a NaN input.

</main>
</div>
