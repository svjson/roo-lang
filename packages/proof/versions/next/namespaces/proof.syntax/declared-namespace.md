---
layout: reference
title: proof.syntax/declared-namespace
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.syntax.html">proof.syntax</a>
<ol>
<li><a href="assert.html">assert</a></li>
<li><a class="active" href="declared-namespace.html">declared-namespace</a></li>
<li><a href="deftest.html">deftest</a></li>
<li><a href="expect.html">expect</a></li>
<li><a href="is.html">is</a></li>
<li><a href="should.html">should</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.syntax.html">proof.syntax</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">declared-namespace</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.syntax/declared-namespace.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.syntax.html">proof.syntax</a>/</div>
<h1><code>declared-namespace</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span></div>
</header>

Read the namespace declared by a Roo source file.

<hr class="signature-divider">

```roo
(declared-namespace path)
```

<hr class="signature-divider">

Reads top-level forms until it finds an `ns` declaration. Parse errors
and missing or malformed declarations are reported with the source path.

```roo
(declared-namespace "test/example-test.roo")
=> "example-test"
```

<hr class="signature-divider">

## Signature:

```roo
(declared-namespace path)
```

| Arg  | Description                  |
| ---- | ---------------------------- |
| path | Path to the Roo source file. |

### Returns:

The declared namespace as a string.

</main>
</div>
