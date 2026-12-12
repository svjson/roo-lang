---
layout: reference
title: lookup.command.thing-at
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="lookup.command.thing-at.html">lookup.command.thing-at</a>
<ol>
<li><a href="lookup.command.thing-at/command.html">command</a></li>
<li><a href="lookup.command.thing-at/execute-bang.html">execute!</a></li>
<li><a href="lookup.command.thing-at/resolve-ns.html">resolve-ns</a></li>
<li><a href="lookup.command.thing-at/with-ns-fallback.html">with-ns-fallback</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">lookup next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">lookup.command.thing-at</span>
</nav>
<div class="version-context">
<span class="version-package">lookup</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["lookup"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/lookup.command.thing-at.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# lookup.command.thing-at

| Symbol                                                              | Summary                                                                                                                                                                                                                                                                                                                                                                                      |
| ------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`command`](lookup.command.thing-at/command.html)                   | cli-trooper declaration for the `lookup thing-at` command.                                                                                                                                                                                                                                                                                                                                   |
| [`execute!`](lookup.command.thing-at/execute-bang.html)             | Resolve and print the Roo entity at a source position.                                                                                                                                                                                                                                                                                                                                       |
| [`resolve-ns`](lookup.command.thing-at/resolve-ns.html)             | Look up NAME as a namespace declared in PACKAGE-DIR's own symbol index -<br>the fallback for a namespace reference (e.g. in a `:require` clause) that<br>the native local resolver never sees, since it only walks the queried<br>file's own AST.                                                                                                                                            |
| [`with-ns-fallback`](lookup.command.thing-at/with-ns-fallback.html) | Populate RESULT's `:thing :resolution` from PACKAGE-DIR's own namespaces<br>when the native resolver found nothing - `thing-at` only resolves local<br>bindings and parameters on its own; this is the first step past that,<br>narrower than general symbol resolution since a namespace reference is<br>already written in complete form at the point of use (no alias mapping<br>needed). |

</main>
</div>
