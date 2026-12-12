---
layout: reference
title: lookup.index/validate
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../lookup.index.html">lookup.index</a>
<ol>
<li><a href="explicit-package.html">explicit-package</a></li>
<li><a href="index-with-extractors.html">index-with-extractors</a></li>
<li><a href="index-with-options.html">index-with-options</a></li>
<li><a href="root-index.html">root-index</a></li>
<li><a href="source-form-index.html">source-form-index</a></li>
<li><a href="symbol-index.html">symbol-index</a></li>
<li><a href="symbol-index-with-roots.html">symbol-index-with-roots</a></li>
<li><a class="active" href="validate.html">validate</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">lookup next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../lookup.index.html">lookup.index</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">validate</span>
</nav>
<div class="version-context">
<span class="version-package">lookup</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["lookup"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/lookup.index/validate.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../lookup.index.html">lookup.index</a>/</div>
<h1><code>validate</code></h1>
</header>

Validate SYMBOL-INDEX as the package index for PACKAGE.

<hr class="signature-divider">

```roo
(validate symbol-index package)
```

<hr class="signature-divider">

## Signature:

```roo
(validate symbol-index package)
```

| Arg          | Description                                         |
| ------------ | --------------------------------------------------- |
| symbol-index | Parsed index artifact.                              |
| package      | Package metadata containing `:name` and `:version`. |

### Returns:

Diagnostics for an invalid envelope, collection shape, or package identity.
The vector is empty when SYMBOL-INDEX is valid.

</main>
</div>
