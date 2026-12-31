# Changelog

## Unreleased

The development library uses `written_locations` from Relic schema 12
or later. Use the same development engine to create and query the
database. Rebuild the database after a schema change.

- `get_location` now points to the expression inside a macro argument
  when Relic can identify the range. A query that groups findings by
  location can now show several results for one invocation. Check saved
  positions and suppression rules. Use `get_expansion_location` to keep
  the full invocation range. Both helpers use the same argument order.
- `get_uninit_locals` checks which field or array element a statement
  writes. It also checks whether `switch` or `goto` can skip an
  assignment before a read.
- `get_global_writes` recognizes writes through an array converted to
  a pointer. A store through a pointer variable changes its target.
- `get_format_string_calls` uses JSON output to keep a literal with
  tabs or newlines in one cell.
- `get_calls_in_loops` includes the call ID. Two calls in one macro
  expansion can now give separate rows at the same location.
- `get_unbounded_traversals` skips loops when it recognizes a constant
  false condition, such as `while (0)`.
- The call queries follow function pointers through parentheses,
  explicit dereferences and casts that preserve the pointer value.
- `find_function` counts each parameter position once.
  `get_signature` uses parameter names and types from the definition
  when available.
- `get_global_reads` excludes fixed-size `sizeof` operands. Both
  `get_global_reads` and `get_uninit_locals` now recognize reads of runtime
  array bounds such as `sizeof(int[count])`. Both skip operands of
  `typeof` that the compiler does not evaluate.
- Inspect compile commands and trace global declarations to each successful
  compilation with the [compilation queries](CATALOG.md#compilations).
  Schema 2 introduced the compilation facts.

## 0.1.0

First public preview for [relic v0.1.0](https://github.com/relicstack/relic/tree/v0.1.0)
and schema version 1.

- Browse the [query catalog](https://github.com/relicstack/relic-queries/blob/v0.1.0/CATALOG.md)
  for inputs and expected results.
- Follow direct calls and common function pointer patterns, including
  callbacks in struct and array initializers.
- Inspect functions, locals, includes, macros, types, and references.
  Source columns distinguish multiple calls on one line.
- Review candidate issues in allocation sizes, pointer handling, and
  uninitialized reads. Match a freed field to a later clear on the same object.
- Track input through direct fields and output buffers. Select input and
  sink arguments by position.
- Distinguish global stores from reads and address-taking. Recognize
  countdowns, advancing range comparisons and compiler memory builtins.

The experimental checks can report extra cases and miss others. See the
[analysis limits](https://github.com/relicstack/relic/blob/v0.1.0/docs/limitations.md)
before interpreting results.
