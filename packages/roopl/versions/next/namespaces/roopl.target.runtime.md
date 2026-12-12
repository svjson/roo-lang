---
layout: reference
title: roopl.target.runtime
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="roopl.target.runtime.html">roopl.target.runtime</a>
<ol>
<li><a href="roopl.target.runtime/close-bang.html">close!</a></li>
<li><a href="roopl.target.runtime/current-namespace.html">current-namespace</a></li>
<li><a href="roopl.target.runtime/eval-bang.html">eval!</a></li>
<li><a href="roopl.target.runtime/open-bang.html">open!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">roopl next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">roopl.target.runtime</span>
</nav>
<div class="version-context">
<span class="version-package">roopl</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["roopl"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/roopl.target.runtime.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# roopl.target.runtime

Manage dedicated Roo runtimes used as process-local evaluation targets.

This native namespace provides low-level target lifecycle, evaluation, and
namespace-state operations. Each target has definitions and namespace state
separate from the runtime hosting roopl, but remains in the same process and
is not a security sandbox.

| Symbol                                                             | Summary                                                        |
| ------------------------------------------------------------------ | -------------------------------------------------------------- |
| [`close!`](roopl.target.runtime/close-bang.html)                   | Release a dedicated target's runtime resources.                |
| [`current-namespace`](roopl.target.runtime/current-namespace.html) | Return the namespace currently selected by a dedicated target. |
| [`eval!`](roopl.target.runtime/eval-bang.html)                     | Evaluate a source request in a dedicated Roo runtime.          |
| [`open!`](roopl.target.runtime/open-bang.html)                     | Open a separately configured Roo runtime target.               |

</main>
</div>
