---
layout: reference
title: roopl.target.runtime/open!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../roopl.target.runtime.html">roopl.target.runtime</a>
<ol>
<li><a href="close-bang.html">close!</a></li>
<li><a href="current-namespace.html">current-namespace</a></li>
<li><a href="eval-bang.html">eval!</a></li>
<li><a class="active" href="open-bang.html">open!</a></li>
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
<span aria-current="page">open!</span>
</nav>
<div class="version-context">
<span class="version-package">roopl</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["roopl"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/roopl.target.runtime/open-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../roopl.target.runtime.html">roopl.target.runtime</a>/</div>
<h1><code>open!</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span> <span class="symbol-metadata-separator" aria-hidden="true">·</span> <span>See also: <code>roopl.target.runtime/close!</code></span></div>
</header>

Open a separately configured Roo runtime target.

<hr class="signature-divider">

```roo
(open! options)
```

<hr class="signature-divider">

`options` is a map, or `nil` for an empty map. It accepts an optional
vector of string `:load-paths` and an optional string `:package-root`.
Empty load paths default to the current directory and filesystem root.
When no package root is supplied, the nearest package containing the
current directory configures the runtime when one exists.

Invalid option values and package configuration failures raise errors.

### Usage:

```roo
(def target (roopl.target.runtime/open! {:load-paths ["src"]
:package-root "/workspace/app"}))
```

<hr class="signature-divider">

## Signature:

```roo
(open! options)
```

| Arg     | Description                                              |
| ------- | -------------------------------------------------------- |
| options | Runtime configuration map, or `nil` for default options. |

### Returns:

A dedicated target accepted by `eval!`, `current-namespace`, and
`close!`.

</main>
</div>
