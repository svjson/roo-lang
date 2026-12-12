---
layout: reference
title: roo.math/atan2
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../roo.math.html">roo.math</a>
<ol>
<li><a href="acos.html">acos</a></li>
<li><a href="asin.html">asin</a></li>
<li><a href="atan.html">atan</a></li>
<li><a class="active" href="atan2.html">atan2</a></li>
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
<span aria-current="page">atan2</span>
</nav>
<div class="version-context">
<span class="version-package">roo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["roo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/roo.math/atan2.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../roo.math.html">roo.math</a>/</div>
<h1><code>atan2</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span></div>
</header>

Return the angle from the positive horizontal axis to a point.

<hr class="signature-divider">

```roo
(atan2 y x)
```

<hr class="signature-divider">

Computes the angle of the point `(x, y)` in radians, using both signs to
select the quadrant. Arguments are ordered `y`, then `x`. The result is
between -PI and PI, inclusive, with positive angles counterclockwise.
Unlike computing atan of y/x, this accepts a zero horizontal coordinate
and avoids overflow or underflow from dividing the coordinates.

Signed zero selects the side of the horizontal axis: negative y zero
gives a negative angle. When both coordinates are zero, positive x zero
gives signed zero and negative x zero gives signed PI, with the sign
taken from y.

### Usage:

```roo
(roo.math/atan2 1 0) ; approximately 1.5707963267948966
(roo.math/atan2 1 -1) ; approximately 2.356194490192345
```

<hr class="signature-divider">

## Signature:

```roo
(atan2 y x)
```

| Arg | Description            |
| --- | ---------------------- |
| y   | Vertical coordinate.   |
| x   | Horizontal coordinate. |

### Returns:

The angle to `(x, y)`, in radians between -PI and PI, inclusive.

</main>
</div>
