---
layout: reference
title: proof.suite
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link active" href="proof.suite.html">proof.suite</a>
<ol>
<li><a href="proof.suite/qualified-test-name.html">qualified-test-name</a></li>
<li><a href="proof.suite/sub-namespace-p.html">sub-namespace?</a></li>
<li><a href="proof.suite/test-display-file.html">test-display-file</a></li>
<li><a href="proof.suite/test-name-matches-p.html">test-name-matches?</a></li>
<li><a href="proof.suite/test-namespace-matches-p.html">test-namespace-matches?</a></li>
<li><a href="proof.suite/test-selected-p.html">test-selected?</a></li>
<li><a href="proof.suite/test-tags-match-p.html">test-tags-match?</a></li>
<li><a href="proof.suite/tests-by-file.html">tests-by-file</a></li>
<li><a href="proof.suite/wildcard-match-from-p.html">wildcard-match-from?</a></li>
<li><a href="proof.suite/wildcard-match-p.html">wildcard-match?</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">proof.suite</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../{{ publication.identity }}/namespaces/proof.suite.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
# proof.suite

| Symbol                                                                 | Summary                                                             |
| ---------------------------------------------------------------------- | ------------------------------------------------------------------- |
| [`qualified-test-name`](proof.suite/qualified-test-name.html)          |                                                                     |
| [`sub-namespace?`](proof.suite/sub-namespace-p.html)                   |                                                                     |
| [`test-display-file`](proof.suite/test-display-file.html)              |                                                                     |
| [`test-name-matches?`](proof.suite/test-name-matches-p.html)           |                                                                     |
| [`test-namespace-matches?`](proof.suite/test-namespace-matches-p.html) |                                                                     |
| [`test-selected?`](proof.suite/test-selected-p.html)                   |                                                                     |
| [`test-tags-match?`](proof.suite/test-tags-match-p.html)               | Determine whether a test satisfies a structured tag filter.         |
| [`tests-by-file`](proof.suite/tests-by-file.html)                      | Group TESTS by display file, preserving each file's own test order. |
| [`wildcard-match-from?`](proof.suite/wildcard-match-from-p.html)       |                                                                     |
| [`wildcard-match?`](proof.suite/wildcard-match-p.html)                 |                                                                     |

</main>
</div>
