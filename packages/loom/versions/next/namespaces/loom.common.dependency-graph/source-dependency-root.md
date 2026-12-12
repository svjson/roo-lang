---
layout: reference
title: loom.common.dependency-graph/source-dependency-root
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../loom.common.dependency-graph.html">loom.common.dependency-graph</a>
<ol>
<li><a href="absolute-path-p.html">absolute-path?</a></li>
<li><a href="collect-cycle-package-ids.html">collect-cycle-package-ids</a></li>
<li><a href="collect-missing-package-ids.html">collect-missing-package-ids</a></li>
<li><a href="complete-p.html">complete?</a></li>
<li><a href="dependency-node-bang.html">dependency-node!</a></li>
<li><a href="dependency-nodes-bang.html">dependency-nodes!</a></li>
<li><a href="dependency-path-root.html">dependency-path-root</a></li>
<li><a href="dependency-repository-root.html">dependency-repository-root</a></li>
<li><a href="dependency-spec.html">dependency-spec</a></li>
<li><a href="dependency-spec-from-atom.html">dependency-spec-from-atom</a></li>
<li><a href="dependency-spec-from-map.html">dependency-spec-from-map</a></li>
<li><a href="dependency-specs.html">dependency-specs</a></li>
<li><a href="file-path.html">file-path</a></li>
<li><a href="keyword-name-p.html">keyword-name?</a></li>
<li><a href="normalize-name.html">normalize-name</a></li>
<li><a href="package-id.html">package-id</a></li>
<li><a href="package-node.html">package-node</a></li>
<li><a href="path-separator-p.html">path-separator?</a></li>
<li><a href="root-dependency-specs.html">root-dependency-specs</a></li>
<li><a href="root-node-bang.html">root-node!</a></li>
<li><a href="source-dependency-node-bang.html">source-dependency-node!</a></li>
<li><a href="source-dependency-nodes-bang.html">source-dependency-nodes!</a></li>
<li><a class="active" href="source-dependency-root.html">source-dependency-root</a></li>
<li><a href="source-root-node-bang.html">source-root-node!</a></li>
<li><a href="spec-root.html">spec-root</a></li>
<li><a href="windows-drive-path-p.html">windows-drive-path?</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">loom next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../loom.common.dependency-graph.html">loom.common.dependency-graph</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">source-dependency-root</span>
</nav>
<div class="version-context">
<span class="version-package">loom</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["loom"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/loom.common.dependency-graph/source-dependency-root.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../loom.common.dependency-graph.html">loom.common.dependency-graph</a>/</div>
<h1><code>source-dependency-root</code></h1>
</header>

Resolve a dependency to its source-package directory.

<hr class="signature-divider">

```roo
(source-dependency-root package-root source-root {:keys [name path]})
```

<hr class="signature-divider">

## Signature:

```roo
(source-dependency-root package-root source-root {:keys [name path]})
```

| Arg                 | Description                                                                                                                               |
| ------------------- | ----------------------------------------------------------------------------------------------------------------------------------------- |
| package-root        | Directory containing the dependent package.                                                                                               |
| source-root         | Directory containing named source packages.<br>- `name`: Declared dependency name.<br>- `path`: Optional path declared by the dependency. |
| {:keys [name path]} |                                                                                                                                           |

### Returns:

The dependency source directory.

</main>
</div>
