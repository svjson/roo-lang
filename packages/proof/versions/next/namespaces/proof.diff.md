---
layout: reference
title: proof.diff
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proof.diff.html">proof.diff</a>
<ol>
<li><a href="proof.diff/backtrack.html">backtrack</a></li>
<li><a href="proof.diff/complete-p.html">complete?</a></li>
<li><a href="proof.diff/frontier.html">frontier</a></li>
<li><a href="proof.diff/make.html">make</a></li>
<li><a href="proof.diff/snake.html">snake</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proof.diff</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proof.diff.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proof.diff

Produce structured edit scripts for general sequences.

`make` compares two sequences and returns ordered `:equal`, `:delete`, and
`:insert` records containing the original values. This namespace does not
format those records or assign them presentation concerns such as colors.

Myers' algorithm searches successive edit distances and follows matching
values along each diagonal. Frontier rows use indexed vectors and are
retained independently for backtracking. For combined input length N and
minimum edit count D, search takes O(N(D+1)) time. Reconstruction history
uses O((D+1)^2) memory; the resulting edit script adds O(N) memory.

| Symbol                                    | Summary                                                            |
| ----------------------------------------- | ------------------------------------------------------------------ |
| [`backtrack`](proof.diff/backtrack.html)  | Reconstruct an ordered edit script from independent frontier rows. |
| [`complete?`](proof.diff/complete-p.html) | Test whether a frontier row reaches the end of both inputs.        |
| [`frontier`](proof.diff/frontier.html)    | Build the next frontier row from the preceding edit distance.      |
| [`make`](proof.diff/make.html)            | Produce a shortest ordered edit script for two sequences.          |
| [`snake`](proof.diff/snake.html)          | Find the end of a matching run starting at X and Y.                |

</main>
</div>
