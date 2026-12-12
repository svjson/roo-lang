---
layout: reference
title: proof.syntax/should
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.syntax.html">proof.syntax</a>
<ol>
<li><a href="assert.html">assert</a></li>
<li><a href="declared-namespace.html">declared-namespace</a></li>
<li><a href="deftest.html">deftest</a></li>
<li><a href="expect.html">expect</a></li>
<li><a href="is.html">is</a></li>
<li><a class="active" href="should.html">should</a></li>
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
<span aria-current="page">should</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.syntax/should.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.syntax.html">proof.syntax</a>/</div>
<h1><code>should</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span> <span class="symbol-metadata-separator" aria-hidden="true">·</span> <span>See also: <code>proof.core/is</code></span></div>
</header>

Assert that an expression is truthy and abort on failure.

<hr class="signature-divider">

```roo
(should expr)
```

<hr class="signature-divider">

`should` is the descriptive assertion spelling. A failure is recorded
before the remainder of the current test body is aborted.

```roo
(should (= (:status response) :ok))
```

<hr class="signature-divider">

## Signature:

```roo
(should expr)
```

| Arg  | Description                          |
| ---- | ------------------------------------ |
| expr | Expression evaluated for truthiness. |

### Returns:

`true` when the assertion passes.

</main>
</div>
