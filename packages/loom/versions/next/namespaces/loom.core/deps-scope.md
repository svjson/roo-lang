---
layout: reference
title: loom.core/deps-scope
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../loom.core.html">loom.core</a>
<ol>
<li><a href="bootstrap-command.html">bootstrap-command</a></li>
<li><a href="deps-command.html">deps-command</a></li>
<li><a class="active" href="deps-scope.html">deps-scope</a></li>
<li><a href="info-command.html">info-command</a></li>
<li><a href="init-command.html">init-command</a></li>
<li><a href="init-package-dir.html">init-package-dir</a></li>
<li><a href="install-command.html">install-command</a></li>
<li><a href="link-command.html">link-command</a></li>
<li><a href="list-command.html">list-command</a></li>
<li><a href="main.html">main</a></li>
<li><a href="option-p.html">option?</a></li>
<li><a href="package-repository-from.html">package-repository-from</a></li>
<li><a href="uninstall-command.html">uninstall-command</a></li>
<li><a href="usage.html">usage</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">loom next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../loom.core.html">loom.core</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">deps-scope</span>
</nav>
<div class="version-context">
<span class="version-package">loom</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["loom"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/loom.core/deps-scope.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../loom.core.html">loom.core</a>/</div>
<h1><code>deps-scope</code></h1>
</header>

Parse the dependency scope selected by a deps command.

<hr class="signature-divider">

```roo
(deps-scope argv)
```

<hr class="signature-divider">

## Signature:

```roo
(deps-scope argv)
```

| Arg  | Description                                   |
| ---- | --------------------------------------------- |
| argv | Command-line arguments beginning with `deps`. |

### Returns:

`:main`, `:dev`, or `:all`; nil for an unsupported scope.

</main>
</div>
