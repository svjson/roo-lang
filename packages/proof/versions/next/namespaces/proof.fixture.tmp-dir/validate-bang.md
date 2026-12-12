---
layout: reference
title: proof.fixture.tmp-dir/validate!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.tmp-dir.html">proof.fixture.tmp-dir</a>
<ol>
<li><a href="create-bang.html">create!</a></li>
<li><a href="remove-bang.html">remove!</a></li>
<li><a class="active" href="validate-bang.html">validate!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.fixture.tmp-dir.html">proof.fixture.tmp-dir</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">validate!</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture.tmp-dir/validate-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.tmp-dir.html">proof.fixture.tmp-dir</a>/</div>
<h1><code>validate!</code></h1>
</header>

Reject unsafe directory targets before creation or cleanup.

<hr class="signature-divider">

```roo
(validate! path)
```

<hr class="signature-divider">

Empty names, filesystem roots, the host temporary root, dot components,
and trailing separators are invalid. Parent traversal is rejected before
normalization so it cannot disappear from the authored path.

<hr class="signature-divider">

## Signature:

```roo
(validate! path)
```

| Arg  | Description            |
| ---- | ---------------------- |
| path | Directory path string. |

### Returns:

The validated path string.

</main>
</div>
