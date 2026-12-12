---
layout: reference
title: proof.suite/test-tags-match?
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.suite.html">proof.suite</a>
<ol>
<li><a href="qualified-test-name.html">qualified-test-name</a></li>
<li><a href="sub-namespace-p.html">sub-namespace?</a></li>
<li><a href="test-display-file.html">test-display-file</a></li>
<li><a href="test-name-matches-p.html">test-name-matches?</a></li>
<li><a href="test-namespace-matches-p.html">test-namespace-matches?</a></li>
<li><a href="test-selected-p.html">test-selected?</a></li>
<li><a class="active" href="test-tags-match-p.html">test-tags-match?</a></li>
<li><a href="tests-by-file.html">tests-by-file</a></li>
<li><a href="wildcard-match-from-p.html">wildcard-match-from?</a></li>
<li><a href="wildcard-match-p.html">wildcard-match?</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.suite.html">proof.suite</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">test-tags-match?</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.suite/test-tags-match-p.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.suite.html">proof.suite</a>/</div>
<h1><code>test-tags-match?</code></h1>
</header>

Determine whether a test satisfies a structured tag filter.

<hr class="signature-divider">

```roo
(test-tags-match? {:keys [tag-filter]} {:keys [tags]})
```

<hr class="signature-divider">

## Signature:

```roo
(test-tags-match? {:keys [tag-filter]} {:keys [tags]})
```

| Arg                  | Description |
| -------------------- | ----------- |
| {:keys [tag-filter]} |             |
| {:keys [tags]}       |             |

### Returns:

`true` when the test matches the filter's `:any`, `:all`, and `:none`
clauses, otherwise `false`.

- `options`: Selection options containing an optional `:tag-filter` map.
- `test`: Registered test metadata containing an optional `:tags` vector.

### Returns:

`true` when the test matches the filter's `:any`, `:all`, and `:none`
clauses, otherwise `false`.

</main>
</div>
