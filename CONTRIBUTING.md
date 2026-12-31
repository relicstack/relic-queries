# Contributing to relic-queries

## Work in the query repository

In a recursive clone of Relic, `queries/` starts at the commit that
the engine selects. Create a branch in that directory before editing
the library. Submit a pull request to `relicstack/relic-queries`.
The engine updates its query revision separately.

## Sign each commit

Use `git commit -s` to add a `Signed-off-by` line with your real name
and email. This certifies your right to submit the change under the
Apache-2.0 license. Each commit needs this sign-off under the Developer
Certificate of Origin (DCO). Rebase your branch on the latest `main`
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

Each entry in the `expected.json` array describes one query run. For
example, in [example.c](tests/cpp/get_callees/example.c), `direct` calls
`primary` twice on line 4. The function `idle` makes no calls. These
two cases from [get_callees](tests/cpp/get_callees/expected.json)
check both functions.

```json
[
  {
    "case": "Keep both calls on the same line",
    "input": {"target_name": "direct"},
    "columns": ["callee", "file", "beg_line", "beg_col"],
    "rows": [
      ["primary", "example.c", 4, 21],
      ["primary", "example.c", 4, 33]
    ]
  },
  {
    "case": "Exclude functions with no call sites",
    "input": {"target_name": "idle"},
    "columns": ["callee", "file", "beg_line", "beg_col"],
    "rows": []
  }
]
```

The `beg_col` values distinguish the calls in `direct`. The empty list for
`idle` checks that the query returns no rows for that function.

Omit `input` for queries without inputs. Include at least one case that
returns rows. For queries without inputs, put positive and negative examples
in the same sources and list only the expected matches. See
[get_callees](tests/cpp/get_callees/) and [find_taint](tests/cpp/find_taint/).

Select columns that distinguish all relevant results. Avoid numeric entity
IDs because they can change with extraction order. The runner compares
file names in `file` and `includer_file` without the directory. It ignores
row order and checks duplicate counts. An extra or missing row fails the test.

See [Build and test Relic](https://github.com/relicstack/relic/blob/main/docs/build.md)
for the native engine and the full test suite. After a native build,
run the query tests from the engine root with this checkout in `queries/`.
For example, this command tests only `get_callees`.

```sh
python3 tests/check_queries.py get_callees
```

Run `python3 tests/check_queries.py` to check all queries. Check the
summary for skipped queries. The runner reports `SKIP` if the query,
`expected.json`, a C file or a C++ file is missing.

Test your changes with the engine's `main` branch. To reproduce a failure,
use the same engine and query commits as the original test.
Submit the rule and its tests in the same pull request.

## Scope

The [Relic engine repository](https://github.com/relicstack/relic)
contains the extractor, command-line interface and fact schema.
