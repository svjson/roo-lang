---
layout: reference
title: proof.syntax.scenario/given
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.syntax.scenario.html">proof.syntax.scenario</a>
<ol>
<li><a class="active" href="given.html">given</a></li>
<li><a href="then.html">then</a></li>
<li><a href="when.html">when</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.syntax.scenario.html">proof.syntax.scenario</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">given</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.syntax.scenario/given.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.syntax.scenario.html">proof.syntax.scenario</a>/</div>
<h1><code>given</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span> <span class="symbol-metadata-separator" aria-hidden="true">·</span> <span>See also: <code>proof.core/deftest</code>, <code>proof.scenario/when</code>, <code>proof.scenario/then</code></span></div>
</header>

Seed the current state of a test scenario.

<hr class="signature-divider">

```roo
(given body...)
```

<hr class="signature-divider">

`given` may only appear as a top-level `deftest` phase. Its final body
value becomes both the original scenario value and the current state.

```roo
(given
{:revision 1})
```

<hr class="signature-divider">

## Signature:

```roo
(given body...)
```

| Arg     | Description                                             |
| ------- | ------------------------------------------------------- |
| body... | Forms whose final value initializes the scenario state. |

### Returns:

The initial scenario state.

</main>
</div>
