---
layout: reference
title: proofread.fixup
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proofread.fixup.html">proofread.fixup</a>
<ol>
<li><a href="proofread.fixup/apply-edits.html">apply-edits</a></li>
<li><a href="proofread.fixup/assign-matches.html">assign-matches</a></li>
<li><a href="proofread.fixup/candidate-before-p.html">candidate-before?</a></li>
<li><a href="proofread.fixup/candidate-conflict-p.html">candidate-conflict?</a></li>
<li><a href="proofread.fixup/candidates.html">candidates</a></li>
<li><a href="proofread.fixup/diagnostic-key.html">diagnostic-key</a></li>
<li><a href="proofread.fixup/edit-delta.html">edit-delta</a></li>
<li><a href="proofread.fixup/edit-range.html">edit-range</a></li>
<li><a href="proofread.fixup/eligible-rule-p.html">eligible-rule?</a></li>
<li><a href="proofread.fixup/file-result-bang.html">file-result!</a></li>
<li><a href="proofread.fixup/initial-state.html">initial-state</a></li>
<li><a href="proofread.fixup/matching-item.html">matching-item</a></li>
<li><a href="proofread.fixup/non-overlapping-edits-p.html">non-overlapping-edits?</a></li>
<li><a href="proofread.fixup/pass-limit.html">pass-limit</a></li>
<li><a href="proofread.fixup/position-before-p.html">position-before?</a></li>
<li><a href="proofread.fixup/position-offset.html">position-offset</a></li>
<li><a href="proofread.fixup/range-contains-p.html">range-contains?</a></li>
<li><a href="proofread.fixup/ranges-overlap-p.html">ranges-overlap?</a></li>
<li><a href="proofread.fixup/reconcile.html">reconcile</a></li>
<li><a href="proofread.fixup/select-candidates.html">select-candidates</a></li>
<li><a href="proofread.fixup/settle.html">settle</a></li>
<li><a href="proofread.fixup/settled-result.html">settled-result</a></li>
<li><a href="proofread.fixup/severity-rank.html">severity-rank</a></li>
<li><a href="proofread.fixup/source-range.html">source-range</a></li>
<li><a href="proofread.fixup/source-result.html">source-result</a></li>
<li><a href="proofread.fixup/suggestion-edits.html">suggestion-edits</a></li>
<li><a href="proofread.fixup/transformed-offset.html">transformed-offset</a></li>
<li><a href="proofread.fixup/transformed-range.html">transformed-range</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proofread next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proofread.fixup</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proofread.fixup.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proofread.fixup

| Symbol                                                                   | Summary                                                                                              |
| ------------------------------------------------------------------------ | ---------------------------------------------------------------------------------------------------- |
| [`apply-edits`](proofread.fixup/apply-edits.html)                        | Apply disjoint source edits in descending source order.                                              |
| [`assign-matches`](proofread.fixup/assign-matches.html)                  | Assign old occurrences to new diagnostics for one reconciliation pass.                               |
| [`candidate-before?`](proofread.fixup/candidate-before-p.html)           | Order fix candidates by severity, containment depth, and discovery order.                            |
| [`candidate-conflict?`](proofread.fixup/candidate-conflict-p.html)       | Test whether a fix candidate overlaps any selected suggestion.                                       |
| [`candidates`](proofread.fixup/candidates.html)                          | Return ordered fix candidates for the current source state.                                          |
| [`diagnostic-key`](proofread.fixup/diagnostic-key.html)                  | Return the stable semantic fields used to reconcile diagnostics.                                     |
| [`edit-delta`](proofread.fixup/edit-delta.html)                          | Return the byte-length change produced by an edit.                                                   |
| [`edit-range`](proofread.fixup/edit-range.html)                          | Normalize a diagnostic edit to half-open byte offsets.                                               |
| [`eligible-rule?`](proofread.fixup/eligible-rule-p.html)                 | Test whether CLI rule filters permit a diagnostic fix.                                               |
| [`file-result!`](proofread.fixup/file-result-bang.html)                  | Fix one file and atomically write its settled source when changed.                                   |
| [`initial-state`](proofread.fixup/initial-state.html)                    | Create convergence bookkeeping for an inspected source.                                              |
| [`matching-item`](proofread.fixup/matching-item.html)                    | Find an available new diagnostic matching an old occurrence.                                         |
| [`non-overlapping-edits?`](proofread.fixup/non-overlapping-edits-p.html) | Test whether every edit in a replacement set is disjoint.                                            |
| [`pass-limit`](proofread.fixup/pass-limit.html)                          | Maximum number of accepted edit batches for one source before fixup restores<br>the original source. |
| [`position-before?`](proofread.fixup/position-before-p.html)             | Test whether one source position precedes another.                                                   |
| [`position-offset`](proofread.fixup/position-offset.html)                | Convert a valid one-based source position to a zero-based offset.                                    |
| [`range-contains?`](proofread.fixup/range-contains-p.html)               | Test whether one half-open byte range contains another.                                              |
| [`ranges-overlap?`](proofread.fixup/ranges-overlap-p.html)               | Test whether two half-open byte ranges overlap.                                                      |
| [`reconcile`](proofread.fixup/reconcile.html)                            | Reconcile diagnostic occurrences after an accepted edit batch.                                       |
| [`select-candidates`](proofread.fixup/select-candidates.html)            | Select a maximal ordered set of non-overlapping fix candidates.                                      |
| [`settle`](proofread.fixup/settle.html)                                  | Apply suggested replacements until a source reaches a stable valid state.                            |
| [`settled-result`](proofread.fixup/settled-result.html)                  | Build the externally reported result for a settled convergence state.                                |
| [`severity-rank`](proofread.fixup/severity-rank.html)                    | Return fixup priority for a diagnostic severity.                                                     |
| [`source-range`](proofread.fixup/source-range.html)                      | Convert an inclusive source range to half-open byte offsets.                                         |
| [`source-result`](proofread.fixup/source-result.html)                    | Fix an in-memory source document under a logical path.                                               |
| [`suggestion-edits`](proofread.fixup/suggestion-edits.html)              | Return a suggestion's validated edits with byte offsets.                                             |
| [`transformed-offset`](proofread.fixup/transformed-offset.html)          | Map an old-source offset through a disjoint edit batch.                                              |
| [`transformed-range`](proofread.fixup/transformed-range.html)            | Map an old-source range through a disjoint edit batch.                                               |

</main>
</div>
