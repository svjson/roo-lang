---
layout: reference
title: loom.core/bootstrap-command
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../loom.core.html">loom.core</a>
<ol>
<li><a class="active" href="bootstrap-command.html">bootstrap-command</a></li>
<li><a href="deps-command.html">deps-command</a></li>
<li><a href="deps-scope.html">deps-scope</a></li>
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
<span aria-current="page">bootstrap-command</span>
</nav>
<div class="version-context">
<span class="version-package">loom</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["loom"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/loom.core/bootstrap-command.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../loom.core.html">loom.core</a>/</div>
<h1><code>bootstrap-command</code></h1>
</header>

Run the bootstrap command described by ARGV.

<hr class="signature-divider">

```roo
(bootstrap-command argv)
```

<hr class="signature-divider">

## Signature:

```roo
(bootstrap-command argv)
```

| Arg  | Description                                        |
| ---- | -------------------------------------------------- |
| argv | Command-line arguments beginning with `bootstrap`. |

### Returns:

Zero on success, one on bootstrap failure, or the usage result when no package
is supplied.

</main>
</div>
