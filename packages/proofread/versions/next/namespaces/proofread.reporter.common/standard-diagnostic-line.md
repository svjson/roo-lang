---
layout: reference
title: proofread.reporter.common/standard-diagnostic-line
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proofread.reporter.common.html">proofread.reporter.common</a>
<ol>
<li><a href="diagnostic-line.html">diagnostic-line</a></li>
<li><a href="diagnostic-line-with-options.html">diagnostic-line-with-options</a></li>
<li><a href="diagnostic-location.html">diagnostic-location</a></li>
<li><a href="diagnostic-location-text.html">diagnostic-location-text</a></li>
<li><a href="diagnostic-location-with-options.html">diagnostic-location-with-options</a></li>
<li><a href="diagnostic-text-with-options.html">diagnostic-text-with-options</a></li>
<li><a href="error-styles.html">error-styles</a></li>
<li><a href="file-diagnostics.html">file-diagnostics</a></li>
<li><a href="filename-styles.html">filename-styles</a></li>
<li><a href="group-criterion-styles.html">group-criterion-styles</a></li>
<li><a href="group-line.html">group-line</a></li>
<li><a href="group-value-styles.html">group-value-styles</a></li>
<li><a href="location-position-styles.html">location-position-styles</a></li>
<li><a href="location-prefix.html">location-prefix</a></li>
<li><a href="location-separator-styles.html">location-separator-styles</a></li>
<li><a href="message-line.html">message-line</a></li>
<li><a href="print-summary-bang.html">print-summary!</a></li>
<li><a href="resolved-diagnostic-styles.html">resolved-diagnostic-styles</a></li>
<li><a href="resolved-styles.html">resolved-styles</a></li>
<li><a href="rule-styles.html">rule-styles</a></li>
<li><a href="severity-styles.html">severity-styles</a></li>
<li><a class="active" href="standard-diagnostic-line.html">standard-diagnostic-line</a></li>
<li><a href="success-styles.html">success-styles</a></li>
<li><a href="summary-styles.html">summary-styles</a></li>
<li><a href="summary-text.html">summary-text</a></li>
<li><a href="unresolved-styles.html">unresolved-styles</a></li>
<li><a href="warning-styles.html">warning-styles</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proofread next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proofread.reporter.common.html">proofread.reporter.common</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">standard-diagnostic-line</span>
</nav>
<div class="version-context">
<span class="version-package">proofread</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proofread"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proofread.reporter.common/standard-diagnostic-line.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proofread.reporter.common.html">proofread.reporter.common</a>/</div>
<h1><code>standard-diagnostic-line</code></h1>
</header>

Format one diagnostic using the regular severity and source styles.

<hr class="signature-divider">

```roo
(standard-diagnostic-line {:keys [source severity rule message]} options)
```

<hr class="signature-divider">

## Signature:

```roo
(standard-diagnostic-line {:keys [source severity rule message]} options)
```

| Arg                                    | Description               |
| -------------------------------------- | ------------------------- |
| {:keys [source severity rule message]} |                           |
| options                                | Reporter display options. |

### Returns:

A styled diagnostic line without a fixup status prefix.

- `diagnostic`: Diagnostic map.

### Returns:

A styled diagnostic line without a fixup status prefix.

</main>
</div>
