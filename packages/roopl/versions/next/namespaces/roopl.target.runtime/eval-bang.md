---
layout: reference
title: roopl.target.runtime/eval!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../roopl.target.runtime.html">roopl.target.runtime</a>
<ol>
<li><a href="close-bang.html">close!</a></li>
<li><a href="current-namespace.html">current-namespace</a></li>
<li><a class="active" href="eval-bang.html">eval!</a></li>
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
<span aria-current="page">eval!</span>
</nav>
<div class="version-context">
<span class="version-package">roopl</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["roopl"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/roopl.target.runtime/eval-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../roopl.target.runtime.html">roopl.target.runtime</a>/</div>
<h1><code>eval!</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span> <span class="symbol-metadata-separator" aria-hidden="true">·</span> <span>See also: <code>roopl.target.runtime/current-namespace</code></span></div>
</header>

Evaluate a source request in a dedicated Roo runtime.

<hr class="signature-divider">

```roo
(eval! target request)
```

<hr class="signature-divider">

`request` must contain string `:source`, `:namespace`, and `:source-name`
fields. It may contain a non-negative numeric `:print-width`. Evaluation
selects the requested namespace before reading the source. An evaluated
`ns` form may change the target's persistent namespace selection.

Roo evaluation errors propagate to the caller. A namespace change made
before an error remains observable through `current-namespace`. Evaluating
against a closed target raises an error.

### Usage:

```roo
(roopl.target.runtime/eval! target
{:source "(+ 1 2)"
:namespace "user"
:source-name "<repl:1>"})
=> {:status :ok
:namespace "user"
:display "3"}
```

<hr class="signature-divider">

## Signature:

```roo
(eval! target request)
```

| Arg     | Description                                            |
| ------- | ------------------------------------------------------ |
| target  | Dedicated target returned by `open!`.                  |
| request | Source, namespace, source-name, and print options map. |

### Returns:

A map containing `:status :ok`, the resulting `:namespace`, and
the printed result in `:display`.

</main>
</div>
