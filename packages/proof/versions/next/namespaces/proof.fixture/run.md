---
layout: reference
title: proof.fixture/run
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.html">proof.fixture</a>
<ol>
<li><a href="cache-fixture-value.html">cache-fixture-value</a></li>
<li><a href="clear-bang.html">clear!</a></li>
<li><a href="configure-bang.html">configure!</a></li>
<li><a href="deffixture.html">deffixture</a></li>
<li><a href="fixture-path.html">fixture-path</a></li>
<li><a href="fixture-value.html">fixture-value</a></li>
<li><a href="fixtures.html">fixtures</a></li>
<li><a href="implementation.html">implementation</a></li>
<li><a href="implementations.html">implementations</a></li>
<li><a href="persistent-fixture-value.html">persistent-fixture-value</a></li>
<li><a href="register-fixture-bang.html">register-fixture!</a></li>
<li><a class="active" href="run.html">run</a></li>
<li><a href="using-cache-fixture.html">using-cache-fixture</a></li>
<li><a href="using-fixtures.html">using-fixtures</a></li>
<li><a href="using-persistent-fixture.html">using-persistent-fixture</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.fixture.html">proof.fixture</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">run</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture/run.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.html">proof.fixture</a>/</div>
<h1><code>run</code></h1>
</header>

Execute a set of fixture bindings and their shared dependencies.

<hr class="signature-divider">

```roo
(run requests config body)
```

<hr class="signature-divider">

## Signature:

```roo
(run requests config body)
```

| Arg      | Description                                                  |
| -------- | ------------------------------------------------------------ |
| requests | Vector of root request maps with binding and provider names. |
| config   | Configuration keyed by root or dependency alias.             |
| body     | Function receiving all prepared fixtures keyed by alias.     |

### Returns:

Proof's lifecycle envelope, or the body result for an empty scope.

</main>
</div>
