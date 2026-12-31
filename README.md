# relic-queries

Soufflé queries for exploring code with [Relic](https://github.com/relicstack/relic).

[Browse included queries](CATALOG.md) or look at the
[examples and expected results](tests/cpp/).

> [!WARNING]
> **Relic is an early preview.** The schema and query results can
> change. Rebuild your database after a schema change.

## Run a query

[Install the Docker launcher](https://github.com/relicstack/relic#install-the-launcher).
To find calls to `emit`, run these commands in the directory that contains
[`example.c`](https://raw.githubusercontent.com/relicstack/relic-queries/main/tests/cpp/get_callers/example.c).
For your own code, replace `example.c` with your file name and `emit` with
the function name. The Docker image includes `get_callers.dl`.

```sh
relic create-db example.c --lang cpp --project-root . -o example-db
relic query /relic/queries/queries/get_callers.dl --db example-db --input target_name=emit
```

The example gives three rows. On line 3, `send_pair` calls `emit` at
columns 5 and 14. On line 10, `publish` calls `emit` through a function
pointer at column 5.

Add `--format json` for machine-readable output. Repeat `--input` to
select several names.

To test your own query, save it beside `example-db`. Replace
`/relic/queries/queries/get_callers.dl` with the file name and set the
inputs your query needs. To use local helpers or data files, see
[how to choose an allocator list](https://github.com/relicstack/relic/blob/main/docs/writing-a-query.md#choose-the-allocator-list).

## Choose a source range

The helpers use facts available since schema 12 to distinguish macro
arguments from the whole invocation. The database schema must match
the engine's schema exactly.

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

## Contributing

Put new rules in `queries/`. The shared helpers are in
[stdlib.dl](lib/stdlib.dl) and [taint.dl](lib/taint.dl).

See the [contribution guide](CONTRIBUTING.md) to test one query and sign
your commits. The [engine build guide](https://github.com/relicstack/relic/blob/main/docs/build.md#run-the-tests)
explains how to run the full suite.
