---
layout: reference
title: proof.syntax/deftest
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../proof.syntax.html">proof.syntax</a>
<ol>
<li><a href="assert.html">assert</a></li>
<li><a href="declared-namespace.html">declared-namespace</a></li>
<li><a class="active" href="deftest.html">deftest</a></li>
<li><a href="expect.html">expect</a></li>
<li><a href="is.html">is</a></li>
<li><a href="should.html">should</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">proof next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../proof.syntax.html">proof.syntax</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">deftest</span>
</nav>
<div class="version-context">
<span class="version-package">proof</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["proof"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/proof.syntax/deftest.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../proof.syntax.html">proof.syntax</a>/</div>
<h1><code>deftest</code></h1>
<div class="symbol-metadata"><span>Since <code>0.1.0</code></span> <span class="symbol-metadata-separator" aria-hidden="true">·</span> <span>See also: <code>proof.fixture/using-fixtures</code>, <code>proof.scenario/given</code></span></div>
</header>

Define and register a test.

<hr class="signature-divider">

```roo
(deftest name body...)
(deftest name fixtures body...)
(deftest name directives fixtures body...)
```

<hr class="signature-divider">

The body is retained for execution by the proof runner. An optional
directive map configures per-test setup and cleanup, and an optional
fixture vector binds declared fixtures around the directives and body.
Scenario phases from `proof.scenario` may appear as top-level body forms.

```roo
(deftest addition
(is (= 4 (+ 2 2))))
```

<hr class="signature-divider">

## Signature:

```roo
(deftest name body...)
```

| Arg     | Description                                    |
| ------- | ---------------------------------------------- |
| name    | Symbol identifying the test.                   |
| body... | Forms evaluated when the selected test is run. |

### Returns:

The test name.

<hr class="signature-divider">

## Signature:

```roo
(deftest name fixtures body...)
```

| Arg      | Description                                    |
| -------- | ---------------------------------------------- |
| name     | Symbol identifying the test.                   |
| fixtures | Vector of declared fixture specs.              |
| body...  | Forms evaluated when the selected test is run. |

### Returns:

The test name.

<hr class="signature-divider">

## Signature:

```roo
(deftest name directives fixtures body...)
```

| Arg        | Description                                       |
| ---------- | ------------------------------------------------- |
| name       | Symbol identifying the test.                      |
| directives | Map containing optional `:before` and `:after`.   |
| fixtures   | Vector of declared fixture specs, possibly empty. |
| body...    | Forms evaluated when the selected test is run.    |

### Returns:

The test name.

</main>
</div>
