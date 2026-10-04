# zoology

Generic schema resolution, canonicalization, and validation for Roo data.

Union references can narrow the available variants at the use site:

```roo
{:type :array
 :items {:ref :placement-rule
         :variants [:distance-range :inside-area]}}
```

The same whitelist can be written explicitly:

```roo
{:ref :placement-rule
 :variants {:only [:distance-range :inside-area]}}
```

or as an exclusion from the referenced union:

```roo
{:ref :placement-rule
 :variants {:except [:preferred-position :edge]}}
```

The referenced union remains canonical. The resolved use-site schema contains
only the requested variants, and the discriminator field's valid values are
narrowed to match.

## Dictionary schemas

Use `:object` for named fields, `:array` for indexed items, and `:map` for
arbitrary entries sharing key and value schemas:

```roo
{:type :map
 :keys {:type :keyword}
 :values {:ref :entry}}
```

Both child schemas support references and nesting. Omit either child to leave
that side unconstrained; `{:type :map}` accepts any map. Empty maps are valid.
Nil is optional unless `:required true` is specified.

Validation does not coerce input. Map entry errors retain the original key,
with separate `:key` and `:value` error vectors inside a `:map` error.
Root scalar and collection errors use the existing `:value` envelope.

Canonicalization converts both keys and values without mutating the input.
Colliding canonical keys raise `:zoology/key-collision`; the error includes the
canonical `:key` and both original `:keys`. No entry is silently overwritten.

Dictionary editing is a consumer concern; this schema contract does not
provide a map-entry editor.
