---
layout: reference
title: inpoots.input/with-stdin!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../inpoots.input.html">inpoots.input</a>
<ol>
<li><a href="read-bang.html">read!</a></li>
<li><a class="active" href="with-stdin-bang.html">with-stdin!</a></li>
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
<span aria-current="page">with-stdin!</span>
</nav>
<div class="version-context">
<span class="version-package">inpoots</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["inpoots"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/inpoots.input/with-stdin-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../inpoots.input.html">inpoots.input</a>/</div>
<h1><code>with-stdin!</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span></div>
</header>

Run a callback with scoped access to standard input.

<hr class="signature-divider">

```roo
(with-stdin!)
```

<hr class="signature-divider">

`options` accepts `:mode :cooked`, `:mode :cbreak`, or `:mode :raw`;
raw is the default. Raw and cbreak modes require stdin to be a terminal.
The callback receives an input value accepted by `read!`. The
original terminal mode is restored before this function returns or
propagates an exception, and the input value becomes inactive when the
callback exits.

```roo
(with-stdin! {:mode :raw}
(fn [input]
(read! input)))
```

### Returns:

The callback's return value.

<hr class="signature-divider">

## Signature:

```roo
(with-stdin!)
```

### Returns:

The callback's return value.

</main>
</div>
