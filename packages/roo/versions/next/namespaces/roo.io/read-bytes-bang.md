---
layout: reference
title: roo.io/read-bytes!
---

<div class="reference-page">
<nav class="reference-sidebar">
<a class="namespace-link" href="../roo.io.html">roo.io</a>
<ol>
<li><a href="absolute-path-bang.html">absolute-path!</a></li>
<li><a href="basename.html">basename</a></li>
<li><a href="close-bang.html">close!</a></li>
<li><a href="copy-file-bang.html">copy-file!</a></li>
<li><a href="current-directory-bang.html">current-directory!</a></li>
<li><a href="directory-p.html">directory?</a></li>
<li><a href="dirname.html">dirname</a></li>
<li><a href="exists-p.html">exists?</a></li>
<li><a href="extension.html">extension</a></li>
<li><a href="file-p.html">file?</a></li>
<li><a href="home-directory-bang.html">home-directory!</a></li>
<li><a href="join-path.html">join-path</a></li>
<li><a href="list-directory-bang.html">list-directory!</a></li>
<li><a href="mkdir-bang.html">mkdir!</a></li>
<li><a href="mkdirs-bang.html">mkdirs!</a></li>
<li><a href="normalize-path.html">normalize-path</a></li>
<li><a href="open-read-bang.html">open-read!</a></li>
<li><a href="parent-path.html">parent-path</a></li>
<li><a class="active" href="read-bytes-bang.html">read-bytes!</a></li>
<li><a href="read-link-bang.html">read-link!</a></li>
<li><a href="remove-tree-bang.html">remove-tree!</a></li>
<li><a href="seek-bang.html">seek!</a></li>
<li><a href="slurp-bang.html">slurp!</a></li>
<li><a href="slurp-edn-bang.html">slurp-edn!</a></li>
<li><a href="spit-bang.html">spit!</a></li>
<li><a href="spit-edn-bang.html">spit-edn!</a></li>
<li><a href="stat-bang.html">stat!</a></li>
<li><a href="stream-size-bang.html">stream-size!</a></li>
<li><a href="symlink-bang.html">symlink!</a></li>
<li><a href="symlink-p.html">symlink?</a></li>
<li><a href="tmp-dir-bang.html">tmp-dir!</a></li>
<li><a href="walk-bang.html">walk!</a></li>
</ol>
</nav>
<main class="reference-content" markdown="block">

<nav class="reference-breadcrumbs" aria-label="Breadcrumbs">
<a href="../../../../../../">Reference</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../../">roo next</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<a href="../roo.io.html">roo.io</a>
<span class="breadcrumb-separator" aria-hidden="true">/</span>
<span aria-current="page">read-bytes!</span>
</nav>
<div class="version-context">
<span class="version-package">roo</span>
<label class="version-select-label">Version <select class="version-select" onchange="if (this.value) window.location.href = this.value;">
{% assign package_publications = site.data.publications.packages["roo"].publications %}
{% for publication in package_publications %}
<option value="../../../{{ publication.identity }}/namespaces/roo.io/read-bytes-bang.html"{% if publication.identity == "next" %} selected{% endif %}>{{ publication.identity }}</option>
{% endfor %}
</select></label>
</div>
<header class="symbol-heading">
<div class="symbol-namespace"><a href="../roo.io.html">roo.io</a>/</div>
<h1><code>read-bytes!</code></h1>
</header>

Read up to count bytes from a binary read stream.

<hr class="signature-divider">

```roo
(read-bytes! stream count)
```

<hr class="signature-divider">

A short read still contains data. Continue reading until this function
returns nil; an empty vector is never returned. Count must be positive.

### Usage:

```roo
(roo.io/read-bytes! stream 1024) => [0 255 42]
(roo.io/read-bytes! stream 1024) => nil
```

<hr class="signature-divider">

## Signature:

```roo
(read-bytes! stream count)
```

| Arg    | Description                    |
| ------ | ------------------------------ |
| stream | An open binary read stream.    |
| count  | A positive integer byte count. |

### Returns:

A vector of byte integers from 0 to 255, or nil at end of input.

</main>
</div>
