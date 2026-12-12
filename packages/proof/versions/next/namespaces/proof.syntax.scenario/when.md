---
layout: reference
title: proof.syntax.scenario/when
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.syntax.scenario.html">proof.syntax.scenario</a>
<ol>
<li><a href="given.html">given</a></li>
<li><a href="then.html">then</a></li>
<li><a class="active" href="when.html">when</a></li>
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
<span aria-current="page">when</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.syntax.scenario/when.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.syntax.scenario.html">proof.syntax.scenario</a>/</div>
<h1><code>when</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span> <span class="symbol-metadata-separator" aria-hidden="true">·</span> <span>See also: <code>proof.scenario/given</code>, <code>proof.scenario/then</code></span></div>
</header>

Transform the current state of a test scenario.

<hr class="signature-divider">

```roo
(when params body...)
```

<hr class="signature-divider">

`when` may only appear as a top-level `deftest` phase. Its parameter
vector receives the current state using normal Roo function binding. The
final body value becomes the current state for later phases.

```roo
(when [{:keys [revision]}]
{:revision (+ revision 1)})
```

<hr class="signature-divider">

## Signature:

```roo
(when params body...)
```

| Arg     | Description                                              |
| ------- | -------------------------------------------------------- |
| params  | Argument vector binding the current scenario state.      |
| body... | Forms whose final value becomes the next scenario state. |

### Returns:

The updated scenario state.

</main>
</div>
