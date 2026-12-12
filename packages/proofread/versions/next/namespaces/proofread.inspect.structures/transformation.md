---
layout: reference
title: proofread.inspect.structures/transformation
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proofread.inspect.structures.html">proofread.inspect.structures</a>
<ol>
<li><a class="active" href="transformation.html">transformation</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proofread next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proofread.inspect.structures.html">proofread.inspect.structures</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">transformation</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proofread.inspect.structures/transformation.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proofread.inspect.structures.html">proofread.inspect.structures</a>/</div>
<h1><code>transformation</code></h1>
</header>

Describe an immutable structure transformation call.

<hr class="signature-divider">

```roo
(transformation {:keys [children] :as node})
```

<hr class="signature-divider">

## Signature:

```roo
(transformation {:keys [children] :as node})
```

| Arg                         | Description |
| --------------------------- | ----------- |
| {:keys [children] :as node} |             |

### Returns:

A map containing the call's `:operation`, `:target`, and remaining
`:arguments`, or `nil` when `node` is not a supported transformation.

- `node`: A `roo.ast` node map.

### Returns:

A map containing the call's `:operation`, `:target`, and remaining
`:arguments`, or `nil` when `node` is not a supported transformation.

</main>
</div>
