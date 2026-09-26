# wraparoo

Wraparoo is a library hat analyzes and transforms Roo source for editors and source tools.
It is frontend-neutral: its APIs accept source text and Unicode-scalar positions and
return plain tokens, syntax roles, delimiter relationships, source edits, or transformed 
source text.

## Analysis

```roo
(ns my-app
  (:require [wraparoo :as wraparoo]
            [wraparoo.delimiter :as delimiter]))

(let [analysis (wraparoo/analyze "(map values)")]
  (:tokens analysis)
  (:syntax-ranges analysis)
  (:delimiter-pairs analysis)
  (:unmatched-delimiters analysis))


(delimiter/pair-at analysis 4)
```

Token and delimiter ranges are half-open Unicode-scalar offsets into the
original source. Tokens retain their exact source text, including whitespace,
comments, and incomplete literals. Syntax ranges classify comments, strings,
characters, keywords, qualifiers, constants, call heads, special forms,
definition names, and docstrings without choosing visual styles.

## Formatting

Wraparoo can correct source indentation from declarative, syntax-aware form
rules without changing tokens or line breaks:

```roo
(ns app
  (:require [wraparoo.format :as format]
            [wraparoo.format.config :as config]))

(def rules (config/compile config/standard))

(format/indent source rules)
```
