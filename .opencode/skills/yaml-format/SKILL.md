---
name: YAML Formatter
description: Format and sort YAML files using the CodeShack YAML Formatter convention
---

# YAML Formatter Convention

Use this skill whenever formatting or normalizing YAML files in this repository.
The target format is the output of <https://codeshack.io/yaml-formatter/> with
**2-space indent** and **Sort keys** enabled.

## Exact formatting rules

The formatter parses every document and re-dumps it with `js-yaml`:

```js
const docs = jsyaml.loadAll(input);
const output = docs
  .map((doc) => jsyaml.dump(doc === undefined ? null : doc, {
    indent: 2,
    sortKeys: true,
    lineWidth: -1,
  }))
  .join("---\n");
```

Key consequences:

- Sort mapping keys lexicographically (JavaScript default sort) at **every**
  level. Do not hand-order keys afterward.
- Use 2-space indentation. Sequence items are indented under their parent key.
- Use block style for sequences and mappings (no flow-style `[a, b]` lists or
  `{a: b}` mappings).
- Use literal block scalars (`|` or `|-`) for multiline strings.
- Do not wrap long lines (`lineWidth: -1`).
- Use single quotes for strings that need quoting and `''` for empty strings.
- Keep YAML 1.1 compatibility quoting for ambiguous scalars such as `'on'`,
  `'ON'`, `'yes'`, `'no'`, `'off'`.
- Separate multiple documents with `---\n`.
- End the file with a trailing newline.
- Do not add display names or other fields; this convention changes formatting
  and key order only.

## Workflow

1. Find all YAML files to format (for this repo, `.github/**/*.yml`).
2. Parse and round-trip them with `js-yaml` using the options above, or paste
   each file into the CodeShack formatter with `Indent: 2 spaces` and
   `Sort keys` checked.
3. Verify each file still parses and is idempotent under the same formatter.
4. Run `git diff --check` before finishing.

Note: loaders with YAML 1.1 defaults (such as PyYAML `safe_load`) treat the
unquoted `on` key as a boolean. Parse with YAML 1.2 / `js-yaml` semantics or
load the source as data that preserves `'on'` as a string.
