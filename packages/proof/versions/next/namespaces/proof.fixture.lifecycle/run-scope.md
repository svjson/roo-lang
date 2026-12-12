---
layout: reference
title: proof.fixture.lifecycle/run-scope
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.fixture.lifecycle.html">proof.fixture.lifecycle</a>
<ol>
<li><a href="prepare.html">prepare</a></li>
<li><a href="run.html">run</a></li>
<li><a class="active" href="run-scope.html">run-scope</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.fixture.lifecycle.html">proof.fixture.lifecycle</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">run-scope</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.fixture.lifecycle/run-scope.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.fixture.lifecycle.html">proof.fixture.lifecycle</a>/</div>
<h1><code>run-scope</code></h1>
</header>

Execute a resolved fixture scope around the consuming body.

<hr class="signature-divider">

```roo
(run-scope registry requests config body & values)
```

<hr class="signature-divider">

Requests are already ordered and deduplicated by dependency planning. Nested
lifecycles retain dependent values through cleanup and release consumers
before their dependencies.

<hr class="signature-divider">

## Signature:

```roo
(run-scope registry requests config body & values)
```

| Arg      | Description                                                          |
| -------- | -------------------------------------------------------------------- |
| registry | Provider declarations for this execution.                            |
| requests | Remaining dependency-ordered requests.                               |
| config   | Effective configuration keyed by alias.                              |
| body     | Function consuming the completed alias map.                          |
| values   | Optional already prepared fixtures, used during recursive execution. |

### Returns:

The fixture lifecycle envelope, or the body result for an empty scope.

</main>
</div>
