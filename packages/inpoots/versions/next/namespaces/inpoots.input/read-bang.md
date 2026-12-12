---
layout: reference
title: inpoots.input/read!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../inpoots.input.html">inpoots.input</a>
<ol>
<li><a class="active" href="read-bang.html">read!</a></li>
<li><a href="with-stdin-bang.html">with-stdin!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">inpoots next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../inpoots.input.html">inpoots.input</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">read!</span>
</nav>
<div class="version-context">
<span class="version-package">inpoots</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["inpoots"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/inpoots.input/read-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../inpoots.input.html">inpoots.input</a>/</div>
<h1><code>read!</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span></div>
</header>

Read the next portable terminal event.

<hr class="signature-divider">

```roo
(read!)
```

<hr class="signature-divider">

Blocks until the scoped input receives a keystroke, pasted text, a
resize, or stream EOF. The returned map contains a `:type` keyword and
event-specific fields. Terminal control keystrokes may contain `:signal`
or `:control` metadata.

```roo
(read! input)
=> {:type :keystroke :key :key/left}
```

### Returns:

A portable terminal event map.

<hr class="signature-divider">

## Signature:

```roo
(read!)
```

### Returns:

A portable terminal event map.

</main>
</div>
