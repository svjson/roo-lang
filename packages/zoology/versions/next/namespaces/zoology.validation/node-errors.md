---
layout: reference
title: zoology.validation/node-errors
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
<li><a class="active" href="node-errors.html">node-errors</a></li>
<li><a href="required-error.html">required-error</a></li>
<li><a href="type-error.html">type-error</a></li>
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
<span aria-current="page">node-errors</span>
</nav>
<div class="version-context">
<span class="version-package">zoology</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["zoology"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/zoology.validation/node-errors.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../zoology.validation.html">zoology.validation</a>/</div>
<h1><code>node-errors</code></h1>
</header>

Validates one schema node, including its nested collections.

<hr class="signature-divider">

```roo
(node-errors schema context parent value node)
```

<hr class="signature-divider">

The same rules apply to root values, object fields, array items, and
dictionary keys and values. Invalid collection types are reported before
any attempt to traverse their contents.

<hr class="signature-divider">

## Signature:

```roo
(node-errors schema context parent value node)
```

| Arg     | Description                                       |
| ------- | ------------------------------------------------- |
| schema  | Schema document supplying definitions.            |
| context | External sources used by valid-value constraints. |
| parent  | Containing value for source-backed constraints.   |
| value   | Value being validated.                            |
| node    | Schema node describing the value.                 |

### Returns:

A vector of validation errors, empty for valid input.

</main>
</div>
