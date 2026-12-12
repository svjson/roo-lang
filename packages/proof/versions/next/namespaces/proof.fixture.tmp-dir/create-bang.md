---
layout: reference
title: proof.fixture.tmp-dir/create!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.tmp-dir.html">proof.fixture.tmp-dir</a>
<ol>
<li><a class="active" href="create-bang.html">create!</a></li>
<li><a href="remove-bang.html">remove!</a></li>
<li><a href="validate-bang.html">validate!</a></li>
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
<span aria-current="page">create!</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture.tmp-dir/create-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.tmp-dir.html">proof.fixture.tmp-dir</a>/</div>
<h1><code>create!</code></h1>
</header>

Create one temporary directory for a fixture usage.

<hr class="signature-divider">

```roo
(create! config)
```

<hr class="signature-divider">

Relative paths resolve beneath the host temporary directory. Absolute paths
select their own location. Existing entries and missing parents cause errors.
Without configuration, choose a fresh name beneath the host temporary root.

<hr class="signature-divider">

## Signature:

```roo
(create! config)
```

| Arg    | Description                                             |
| ------ | ------------------------------------------------------- |
| config | A path string, or nil for an automatically chosen path. |

### Returns:

The created directory's canonical absolute path string.

</main>
</div>
