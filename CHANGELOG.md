# Changelog

## Unreleased

- `get_location` now points to the expression inside a macro argument
  when Relic can identify the range. A query that groups findings by
  location can now show several results for one invocation. Check saved
  positions and suppression rules. Use `get_expansion_location` to keep
  the full invocation range. Both helpers use the same argument order.
  Use Relic schema 12 or later and rebuild older databases.
- Exclude fixed-size `sizeof` operands from `get_global_reads`. Both
  `get_global_reads` and `get_uninit_locals` now recognize reads of runtime
  array bounds such as `sizeof(int[count])`.
- Inspect compile commands and trace global declarations to each successful
  compilation with the [compilation queries](CATALOG.md#compilations).
  Both queries require Relic schema 2.

## 0.1.0

First public preview for [relic v0.1.0](https://github.com/relicstack/relic/tree/v0.1.0)
and schema version 1.

- Browse the [query catalog](CATALOG.md) for inputs and expected results.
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
