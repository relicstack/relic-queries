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

## Configure input tracking

`find_taint` follows values from input sources to selected arguments of
calls such as `system(cmd)`. It can follow `req.cmd` without treating every
field of `req` as input. See [the field and buffer examples](tests/cpp/find_taint/).

The policy files in [data/cpp](data/cpp/) use tabs between columns.
Argument positions start at zero.

| File | Example row | Meaning |
| --- | --- | --- |
| [source_function.facts](data/cpp/source_function.facts) | `getenv` | Track the returned value. |
| [source_arg.facts](data/cpp/source_arg.facts) | `read  1  0` | Track the buffer in position 1. The return value is a count. |
| [source_arg.facts](data/cpp/source_arg.facts) | `scanf  1  1` | Track position 1 and every argument after it. |
| [sink_function.facts](data/cpp/sink_function.facts) | `popen  0` | Check the command in position 0. |
| [sanitizer_function.facts](data/cpp/sanitizer_function.facts) | `__test_sanitize_taint` | Stop propagation through the return value. |

The rules can carry input across separate calls or past a clean
reassignment. Check [the analysis limits](https://github.com/relicstack/relic/blob/main/docs/limitations.md)
when interpreting a finding.

## Contributing

Put new rules in `queries/`. The shared helpers are in
[stdlib.dl](lib/stdlib.dl) and [taint.dl](lib/taint.dl).

From the engine root, run `python3 scripts/check_queries.py get_callers`
for one query or `./scripts/test.sh` for the full suite. See the
[test and sign-off requirements](CONTRIBUTING.md).
