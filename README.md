# relic-queries

Soufflé queries for exploring code with [Relic](https://github.com/relicstack/relic).

[Browse included queries](CATALOG.md) or look at the
[examples and expected results](tests/cpp/).

> [!WARNING]
> **Relic 0.1 is an early preview.** The schema and query results can
> change. Use matching engine and query tags and rebuild your database
> after a schema change.

## Run a query

Clone the [Relic engine](https://github.com/relicstack/relic) with
`--recurse-submodules` to get its tested query revision in `queries/`.
Run these commands from the engine root.

```sh
make build
./target/release/relic create-db tests/cpp/callgraph.c \
  -o mydb --lang cpp --project-root tests/cpp
./target/release/relic query queries/queries/get_callers.dl \
  --db mydb --input target_name=leaf
```

Look for `mid` at line 12. It calls `leaf` through a function pointer.
The two rows for line 46 are separate calls with different columns.

Add `--format json` for machine-readable output. Repeat `--input` for multiple
names.

## Choose a source range

Use `get_location` to point to a specific expression. Use
`get_expansion_location` to group findings by macro invocation.
Both helpers in [stdlib.dl](lib/stdlib.dl) take the same arguments.

```souffle
get_location(node_id, file, line, end_line, column, end_column)
get_expansion_location(node_id, file, line, end_line, column, end_column)
```

For example, if `CHECK(test)` expands to `sink(test)`, the argument in
`CHECK(f(x) || f(y))` contains two calls to `f`. The first helper points
to `f(x)` and `f(y)` separately. The second points to the full `CHECK`
invocation for both calls. Both helpers point to `CHECK` for the call
to `sink` because the macro definition supplies the call.

The library requires Relic schema 12 or later. Rebuild databases from earlier
schemas before you run the queries.

## Contributing

Put new rules in `queries/`. The shared helpers are in
[stdlib.dl](lib/stdlib.dl) and [taint.dl](lib/taint.dl).

From the engine root, run `./scripts/test.sh` for the full suite. See the
[contribution guide](CONTRIBUTING.md#test-a-query) to test one query
and check the sign-off requirements.
