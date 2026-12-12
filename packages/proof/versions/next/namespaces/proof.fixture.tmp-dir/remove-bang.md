---
layout: reference
title: proof.fixture.tmp-dir/remove!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.tmp-dir.html">proof.fixture.tmp-dir</a>
<ol>
<li><a href="create-bang.html">create!</a></li>
<li><a class="active" href="remove-bang.html">remove!</a></li>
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
<span aria-current="page">remove!</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture.tmp-dir/remove-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.tmp-dir.html">proof.fixture.tmp-dir</a>/</div>
<h1><code>remove!</code></h1>
</header>

Remove the directory produced for this fixture usage.

<hr class="signature-divider">

```roo
(remove! path config)
```

<hr class="signature-divider">

Revalidate the prepared path and reject symlinks in its ancestry before
recursive deletion. Cleanup never derives a path from configuration.

<hr class="signature-divider">

## Signature:

```roo
(remove! path config)
```

| Arg    | Description                                            |
| ------ | ------------------------------------------------------ |
| path   | Canonical absolute directory path returned by create!. |
| config | Original fixture configuration; unused during cleanup. |

### Returns:

Nil.

</main>
</div>
