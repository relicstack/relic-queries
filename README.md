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
names. Each query declares its output columns in its `.dl` file. Source
lines and columns start at 1. Parameter, argument, and field indexes start
at 0. IDs identify entities within a database.

## Contributing

Put new rules in `queries/`. The shared helpers are in
[stdlib.dl](lib/stdlib.dl) and [taint.dl](lib/taint.dl).

From the engine root, run `python3 scripts/check_queries.py get_callers`
for one query or `./scripts/test.sh` for the full suite. See the
[test and sign-off requirements](CONTRIBUTING.md).
