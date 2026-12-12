---
layout: reference
title: zoology.canonical/canonical-map
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../zoology.canonical.html">zoology.canonical</a>
<ol>
<li><a href="canonical-array.html">canonical-array</a></li>
<li><a href="canonical-field.html">canonical-field</a></li>
<li><a href="canonical-fields.html">canonical-fields</a></li>
<li><a href="canonical-keyword.html">canonical-keyword</a></li>
<li><a class="active" href="canonical-map.html">canonical-map</a></li>
<li><a href="canonical-object.html">canonical-object</a></li>
<li><a href="canonical-union.html">canonical-union</a></li>
<li><a href="canonical-value.html">canonical-value</a></li>
<li><a href="keyword-input-text.html">keyword-input-text</a></li>
<li><a href="text-contains-at-p.html">text-contains-at?</a></li>
<li><a href="text-contains-p.html">text-contains?</a></li>
<li><a href="text-value.html">text-value</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">zoology next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../zoology.canonical.html">zoology.canonical</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">canonical-map</span>
</nav>
<div class="version-context">
<span class="version-package">zoology</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["zoology"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/zoology.canonical/canonical-map.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../zoology.canonical.html">zoology.canonical</a>/</div>
<h1><code>canonical-map</code></h1>
</header>

Canonicalizes dictionary keys and values without losing colliding entries.

<hr class="signature-divider">

```roo
(canonical-map schema root value)
```

<hr class="signature-divider">

A collision raises :zoology/key-collision with :key identifying the
canonical key and :keys identifying both conflicting original keys.
The input map is never mutated.

<hr class="signature-divider">

## Signature:

```roo
(canonical-map schema root value)
```

| Arg    | Description                                                   |
| ------ | ------------------------------------------------------------- |
| schema | Schema document supplying definitions for child schemas.      |
| root   | Resolved :map schema with optional :keys and :values schemas. |
| value  | Dictionary to canonicalize; other input is left unchanged.    |

### Returns:

A canonical map, or the unchanged non-map input.

</main>
</div>
