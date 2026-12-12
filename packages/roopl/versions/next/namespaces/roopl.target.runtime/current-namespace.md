---
layout: reference
title: roopl.target.runtime/current-namespace
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../roopl.target.runtime.html">roopl.target.runtime</a>
<ol>
<li><a href="close-bang.html">close!</a></li>
<li><a class="active" href="current-namespace.html">current-namespace</a></li>
<li><a href="eval-bang.html">eval!</a></li>
<li><a href="open-bang.html">open!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">roopl next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../roopl.target.runtime.html">roopl.target.runtime</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">current-namespace</span>
</nav>
<div class="version-context">
<span class="version-package">roopl</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["roopl"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/roopl.target.runtime/current-namespace.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../roopl.target.runtime.html">roopl.target.runtime</a>/</div>
<h1><code>current-namespace</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span> <span class="symbol-metadata-separator" aria-hidden="true">·</span> <span>See also: <code>roopl.target.runtime/eval!</code></span></div>
</header>

Return the namespace currently selected by a dedicated target.

<hr class="signature-divider">

```roo
(current-namespace target)
```

<hr class="signature-divider">

This reports the target's persistent namespace selection. An `ns` form
evaluated by `eval!` changes that selection, including when a later form
in the same evaluation raises an error. Temporary namespace changes made
while invoking functions or loading namespaces do not. Querying a closed
target raises an error.

### Usage:

```roo
(roopl.target.runtime/current-namespace target)
=> "user"
```

<hr class="signature-divider">

## Signature:

```roo
(current-namespace target)
```

| Arg    | Description                           |
| ------ | ------------------------------------- |
| target | Dedicated target returned by `open!`. |

### Returns:

The current namespace name as a string.

</main>
</div>
