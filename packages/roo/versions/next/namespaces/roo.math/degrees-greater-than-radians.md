---
layout: reference
title: roo.math/degrees->radians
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
<li><a class="active" href="degrees-greater-than-radians.html">degrees-&gt;radians</a></li>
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
<span aria-current="page">degrees-&gt;radians</span>
</nav>
<div class="version-context">
<span class="version-package">roo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["roo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/roo.math/degrees-greater-than-radians.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../roo.math.html">roo.math</a>/</div>
<h1><code>degrees-&gt;radians</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span> <span class="symbol-metadata-separator" aria-hidden="true">·</span> <span>See also: <code>roo.math/radians-&gt;degrees</code></span></div>
</header>

Convert an angle from degrees to radians.

<hr class="signature-divider">

```roo
(degrees->radians angle)
```

<hr class="signature-divider">

Multiplies the angle by PI / 180.
Negative angles and angles beyond a full turn are preserved without
normalization.

### Usage:

```roo
(roo.math/degrees->radians 180) ; roo.math/PI
(roo.math/degrees->radians -90) ; approximately -1.5707963267948966
```

<hr class="signature-divider">

## Signature:

```roo
(degrees->radians angle)
```

| Arg   | Description       |
| ----- | ----------------- |
| angle | Angle in degrees. |

### Returns:

The equivalent angle in radians, without wrapping to a single turn.

</main>
</div>
