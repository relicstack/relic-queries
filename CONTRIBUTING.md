# Contributing to relic-queries

Query contributions are welcome.

## Work in the query repository

In a recursive clone of Relic, `queries/` starts at the engine's pinned
commit. Create a branch in that directory before editing the library.
Submit the branch to `relicstack/relic-queries`. The engine updates its
pin separately.

## Sign each commit

Use `git commit -s` to add a `Signed-off-by` line with your real name
and email. This certifies your right to submit the change under the
Apache-2.0 license. We check the Developer Certificate of Origin (DCO)
on each commit before merging. Rebase your branch on the latest `main`
to avoid unsigned merge commits from the GitHub update button.

## Writing a query

- Put each analysis in its own file under `queries/`. Name the file after
  the result it produces.
- Look in [stdlib.dl](lib/stdlib.dl) for existing helpers before adding one.
  Keep shared rules there and input tracking in [taint.dl](lib/taint.dl).
- Run the query with the matching engine. The
  [query guide](https://github.com/relicstack/relic/blob/main/docs/writing-a-query.md)
  walks through a complete example.

## Test a query

Put each query's examples in `tests/cpp/<query_name>/`. Include a C file,
a C++ file and `expected.json`. Add local headers when needed. The engine
extracts these files together in a fresh database for that query. The test
runner never compiles or executes the example programs as applications.

Cover matches, near misses, boundary conditions and reported regressions.
For example, include an indirect call, two calls on one line and a function
whose address is taken but never called. Keep expected coordinates in sync
when editing the source. Derive the answers from the example by hand.

Each entry in the JSON array describes one query invocation. For example,
the following case checks that a function with no calls produces no rows.

```json
[
  {
    "case": "Exclude functions with no call sites",
    "input": {"target_name": "idle"},
    "columns": ["callee", "file", "beg_line", "beg_col"],
    "rows": []
  }
]
```

Omit `input` for queries without inputs. Include at least one case that
returns rows. For queries without inputs, put positive and negative examples
in the same sources and list only the expected matches. See
[get_callees](tests/cpp/get_callees/) and [find_taint](tests/cpp/find_taint/).

Select columns that distinguish all relevant results. Avoid numeric entity
IDs because they can change with extraction order. The runner compares
file names in `file` and `includer_file` without the directory. It ignores
row order and checks duplicate counts. An extra or missing row fails CI.

From the engine root with this checkout at `queries/`, run the following.

```sh
make build
python3 tests/check_queries.py get_callees
python3 tests/check_queries.py
```

With Relic v0.1.0, use `scripts/check_queries.py` and the matching v0.1.0
query library. The compilation queries require schema 2.

The full run checks that every query has fixtures and that every fixture
directory matches a query. Submit the rule and its tests in the same PR.

For the [compilation queries](CATALOG.md#compilations), also run
`python3 queries/tests/check_compilations.py` from the engine root.
It checks repeated flags, two builds of one source and a failed build
with partial results.

## Scope

This repo is the query library only. The engine (extractor, CLI, fact schema)
lives in the [relic](https://github.com/relicstack/relic) repo and is maintained
separately.
