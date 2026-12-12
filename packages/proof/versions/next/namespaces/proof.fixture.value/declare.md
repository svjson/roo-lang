---
layout: reference
title: proof.fixture.value/declare
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.value.html">proof.fixture.value</a>
<ol>
<li><a class="active" href="declare.html">declare</a></li>
<li><a href="produce.html">produce</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.fixture.value.html">proof.fixture.value</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">declare</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture.value/declare.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.value.html">proof.fixture.value</a>/</div>
<h1><code>declare</code></h1>
</header>

Interpret a value fixture declaration.

<hr class="signature-divider">

```roo
(declare name generate {:keys [test] :as opts})
```

<hr class="signature-divider">

Value fixtures supply no dependencies or dependency configuration. Test hooks
receive an isolated copy; direct production retains the stored value.

<hr class="signature-divider">

## Signature:

```roo
(declare name generate {:keys [test] :as opts})
```

| Arg                     | Description                                                                                         |
| ----------------------- | --------------------------------------------------------------------------------------------------- |
| name                    | Fixture name.                                                                                       |
| generate                | Zero-argument lazy declaration body.<br>- `opts`: Value storage, projection, and test-hook options. |
| {:keys [test] :as opts} |                                                                                                     |

### Returns:

A provider descriptor with planning metadata and executable binding.

</main>
</div>
