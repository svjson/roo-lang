---
layout: reference
title: loom.command.deps/deps!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../loom.command.deps.html">loom.command.deps</a>
<ol>
<li><a href="append-child-lines-bang.html">append-child-lines!</a></li>
<li><a href="append-flat-ids-bang.html">append-flat-ids!</a></li>
<li><a href="child-branch.html">child-branch</a></li>
<li><a href="child-prefix.html">child-prefix</a></li>
<li><a class="active" href="deps-bang.html">deps!</a></li>
<li><a href="flat-lines.html">flat-lines</a></li>
<li><a href="node-label.html">node-label</a></li>
<li><a href="print-lines-bang.html">print-lines!</a></li>
<li><a href="repeated-label.html">repeated-label</a></li>
<li><a href="tree-lines.html">tree-lines</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">loom next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../loom.command.deps.html">loom.command.deps</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">deps!</span>
</nav>
<div class="version-context">
<span class="version-package">loom</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["loom"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/loom.command.deps/deps-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../loom.command.deps.html">loom.command.deps</a>/</div>
<h1><code>deps!</code></h1>
</header>

Print a package dependency graph for the selected root scope.

<hr class="signature-divider">

```roo
(deps! package-dir repo-root & opts)
```

<hr class="signature-divider">

## Signature:

```roo
(deps! package-dir repo-root & opts)
```

| Arg         | Description                                                                                                                           |
| ----------- | ------------------------------------------------------------------------------------------------------------------------------------- |
| package-dir | Root package directory.                                                                                                               |
| repo-root   | Installed package repository root.                                                                                                    |
| opts        | Optional map containing `:scope`, `:show-repeated?`, and<br>`:flat?`. Scope defaults to `:main`; presentation flags default to false. |

### Returns:

The printed dependency lines, or nil when the package manifest is invalid.

</main>
</div>
