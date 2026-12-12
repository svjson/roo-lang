---
layout: reference
title: lookup.command.thing-at/with-ns-fallback
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../lookup.command.thing-at.html">lookup.command.thing-at</a>
<ol>
<li><a href="command.html">command</a></li>
<li><a href="execute-bang.html">execute!</a></li>
<li><a href="resolve-ns.html">resolve-ns</a></li>
<li><a class="active" href="with-ns-fallback.html">with-ns-fallback</a></li>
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
<span aria-current="page">with-ns-fallback</span>
</nav>
<div class="version-context">
<span class="version-package">lookup</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["lookup"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/lookup.command.thing-at/with-ns-fallback.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../lookup.command.thing-at.html">lookup.command.thing-at</a>/</div>
<h1><code>with-ns-fallback</code></h1>
</header>

Populate RESULT's `:thing :resolution` from PACKAGE-DIR's own namespaces
when the native resolver found nothing - `thing-at` only resolves local
bindings and parameters on its own; this is the first step past that,
narrower than general symbol resolution since a namespace reference is
already written in complete form at the point of use (no alias mapping
needed).

<hr class="signature-divider">

```roo
(with-ns-fallback package-dir {:keys [thing] :as result} scope)
```

<hr class="signature-divider">

## Signature:

```roo
(with-ns-fallback package-dir {:keys [thing] :as result} scope)
```

| Arg                        | Description                                                                                |
| -------------------------- | ------------------------------------------------------------------------------------------ |
| package-dir                | Package root containing `package.edn`.<br>- `result`: The `analysis/thing-at!` result map. |
| {:keys [thing] :as result} |                                                                                            |
| scope                      | Package source scope.                                                                      |

### Returns:

RESULT, with `:thing :resolution` populated when its `:thing :text`
names a namespace declared in PACKAGE-DIR's own index.

</main>
</div>
