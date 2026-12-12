---
layout: reference
title: roopl.target.runtime/close!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../roopl.target.runtime.html">roopl.target.runtime</a>
<ol>
<li><a class="active" href="close-bang.html">close!</a></li>
<li><a href="current-namespace.html">current-namespace</a></li>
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
<span aria-current="page">close!</span>
</nav>
<div class="version-context">
<span class="version-package">roopl</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["roopl"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/roopl.target.runtime/close-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../roopl.target.runtime.html">roopl.target.runtime</a>/</div>
<h1><code>close!</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span> <span class="symbol-metadata-separator" aria-hidden="true">·</span> <span>See also: <code>roopl.target.runtime/open!</code></span></div>
</header>

Release a dedicated target's runtime resources.

<hr class="signature-divider">

```roo
(close! target)
```

<hr class="signature-divider">

`target` is returned by `open!`. Closing an already closed target is a
no-op. Using a closed target with `eval!` or `current-namespace` raises
an error.

### Usage:

```roo
(roopl.target.runtime/close! target)
=> nil
```

<hr class="signature-divider">

## Signature:

```roo
(close! target)
```

| Arg    | Description                           |
| ------ | ------------------------------------- |
| target | Dedicated target returned by `open!`. |

### Returns:

`nil`.

</main>
</div>
