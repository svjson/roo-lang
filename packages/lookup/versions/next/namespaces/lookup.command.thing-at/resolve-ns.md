---
layout: reference
title: lookup.command.thing-at/resolve-ns
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../lookup.command.thing-at.html">lookup.command.thing-at</a>
<ol>
<li><a href="command.html">command</a></li>
<li><a href="execute-bang.html">execute!</a></li>
<li><a class="active" href="resolve-ns.html">resolve-ns</a></li>
<li><a href="with-ns-fallback.html">with-ns-fallback</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">lookup next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../lookup.command.thing-at.html">lookup.command.thing-at</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">resolve-ns</span>
</nav>
<div class="version-context">
<span class="version-package">lookup</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["lookup"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/lookup.command.thing-at/resolve-ns.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../lookup.command.thing-at.html">lookup.command.thing-at</a>/</div>
<h1><code>resolve-ns</code></h1>
</header>

Look up NAME as a namespace declared in PACKAGE-DIR's own symbol index -
the fallback for a namespace reference (e.g. in a `:require` clause) that
the native local resolver never sees, since it only walks the queried
file's own AST.

<hr class="signature-divider">

```roo
(resolve-ns package-dir name scope)
```

<hr class="signature-divider">

## Signature:

```roo
(resolve-ns package-dir name scope)
```

| Arg         | Description                                                            |
| ----------- | ---------------------------------------------------------------------- |
| package-dir | Package root containing `package.edn`.                                 |
| name        | Candidate namespace name, exactly as written at the query<br>position. |
| scope       | Package source scope.                                                  |

### Returns:

A `:resolution` map shaped like the native resolver's own, if NAME
matches a declared namespace's own name, else nil.

</main>
</div>
