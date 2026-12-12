---
layout: reference
title: zoology.validation/type-error
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../zoology.validation.html">zoology.validation</a>
<ol>
<li><a href="append-error.html">append-error</a></li>
<li><a href="array-item-errors.html">array-item-errors</a></li>
<li><a href="map-entry-errors.html">map-entry-errors</a></li>
<li><a href="max-error.html">max-error</a></li>
<li><a href="min-error.html">min-error</a></li>
<li><a href="node-errors.html">node-errors</a></li>
<li><a href="required-error.html">required-error</a></li>
<li><a class="active" href="type-error.html">type-error</a></li>
<li><a href="valid-value-error.html">valid-value-error</a></li>
<li><a href="validate.html">validate</a></li>
<li><a href="validate-field.html">validate-field</a></li>
<li><a href="validate-field-with-context.html">validate-field-with-context</a></li>
<li><a href="validate-with-context.html">validate-with-context</a></li>
<li><a href="validation-errors.html">validation-errors</a></li>
<li><a href="validation-errors-with-context.html">validation-errors-with-context</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">zoology next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../zoology.validation.html">zoology.validation</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">type-error</span>
</nav>
<div class="version-context">
<span class="version-package">zoology</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["zoology"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/zoology.validation/type-error.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../zoology.validation.html">zoology.validation</a>/</div>
<h1><code>type-error</code></h1>
</header>

Checks a present value against its schema's data type.

<hr class="signature-divider">

```roo
(type-error value node)
```

<hr class="signature-divider">

Nil remains optional unless :required is specified. Blank scalar text
retains the existing empty-field semantics. Composite types always
require the corresponding collection when a non-nil value is supplied.

<hr class="signature-divider">

## Signature:

```roo
(type-error value node)
```

| Arg   | Description            |
| ----- | ---------------------- |
| value | Value being validated. |
| node  | Resolved schema node.  |

### Returns:

A :type error map, or nil.

</main>
</div>
