---
layout: reference
title: proofread.fixup/suggestion-edits
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proofread.fixup.html">proofread.fixup</a>
<ol>
<li><a href="apply-edits.html">apply-edits</a></li>
<li><a href="assign-matches.html">assign-matches</a></li>
<li><a href="candidate-before-p.html">candidate-before?</a></li>
<li><a href="candidate-conflict-p.html">candidate-conflict?</a></li>
<li><a href="candidates.html">candidates</a></li>
<li><a href="diagnostic-key.html">diagnostic-key</a></li>
<li><a href="edit-delta.html">edit-delta</a></li>
<li><a href="edit-range.html">edit-range</a></li>
<li><a href="eligible-rule-p.html">eligible-rule?</a></li>
<li><a href="file-result-bang.html">file-result!</a></li>
<li><a href="initial-state.html">initial-state</a></li>
<li><a href="matching-item.html">matching-item</a></li>
<li><a href="non-overlapping-edits-p.html">non-overlapping-edits?</a></li>
<li><a href="pass-limit.html">pass-limit</a></li>
<li><a href="position-before-p.html">position-before?</a></li>
<li><a href="position-offset.html">position-offset</a></li>
<li><a href="range-contains-p.html">range-contains?</a></li>
<li><a href="ranges-overlap-p.html">ranges-overlap?</a></li>
<li><a href="reconcile.html">reconcile</a></li>
<li><a href="select-candidates.html">select-candidates</a></li>
<li><a href="settle.html">settle</a></li>
<li><a href="settled-result.html">settled-result</a></li>
<li><a href="severity-rank.html">severity-rank</a></li>
<li><a href="source-range.html">source-range</a></li>
<li><a href="source-result.html">source-result</a></li>
<li><a class="active" href="suggestion-edits.html">suggestion-edits</a></li>
<li><a href="transformed-offset.html">transformed-offset</a></li>
<li><a href="transformed-range.html">transformed-range</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proofread next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proofread.fixup.html">proofread.fixup</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">suggestion-edits</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proofread.fixup/suggestion-edits.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proofread.fixup.html">proofread.fixup</a>/</div>
<h1><code>suggestion-edits</code></h1>
</header>

Return a suggestion's validated edits with byte offsets.

<hr class="signature-divider">

```roo
(suggestion-edits source suggestion)
```

<hr class="signature-divider">

## Signature:

```roo
(suggestion-edits source suggestion)
```

| Arg        | Description                                  |
| ---------- | -------------------------------------------- |
| source     | Complete source text.                        |
| suggestion | Suggestion map containing one or more edits. |

### Returns:

A nonempty vector of mutually disjoint edits, or `nil` when the suggestion
cannot be applied atomically.

</main>
</div>
