# relic-queries

Relic's 34 Soufflé queries cover source navigation, calls, control flow and
checks for common C programming mistakes. Each query has
[examples and expected rows](tests/cpp/).

> [!WARNING]
> **Relic 0.1 is an early preview.** The schema and query results can
> change. Use matching engine and query tags and rebuild your database
> after a schema change.

## Run a query

Check out this repository as `queries/` under the
[Relic engine](https://github.com/relicstack/relic) root. Run these
commands from the engine root.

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

## Query catalog

**Stable** queries cover the cases tested for this preview. **Experimental**
queries can miss matches or report extra candidates. Review the surrounding
code before acting on a result. Indirect call targets are estimates, especially
when pointers can alias. Both categories can change in future previews.

### Stable

| Query | Input | Result |
| --- | --- | --- |
| `find_function` | `target_name` | Function definitions and parameter counts |
| `find_macro` | `target_name` | Macro definitions, bodies, and source spans |
| `get_macro_uses` | `target_name` | Macro expansions and preprocessor references |
| `get_callers` | `target_name` | Call sites that can reach the named callee in one step |
| `get_callees` | `target_name` | Call targets in the named function |
| `get_callers_transitive` | `target_name` | Definitions that can reach the named function |
| `get_callees_transitive` | `target_name` | Definitions reachable from the named function |
| `get_call_path` | `target_src`, `target_dst` | All edges on any route between the two functions |
| `get_returns` | `target_name` | Return expressions and locations in a function |
| `get_loops` | None | Loop kinds, enclosing functions, and locations |
| `get_alloc_sites` | None | Allocation calls and their arguments |
| `get_free_sites` | None | Deallocation calls and the expressions they free |
| `get_unsafe_string_ops` | None | Calls to functions in the unsafe string policy |

### Experimental

#### Declarations and references

| Query | Input | Result |
| --- | --- | --- |
| `get_includes` | None | Include directives, delimiters, and resolved paths |
| `get_includers` | `target_name` | Files that include a header spelled as given, such as `stdio.h` |
| `get_fields` | `target_name` | Field layout for a tag or type such as `struct Buf` |
| `get_signature` | `target_name` | Return type, specifiers, variadic flag, and one row per fixed parameter. Index -1 means no fixed parameters |
| `get_call_arguments` | `target_name` | Arguments at each call to the named function, grouped by call ID |
| `get_locals` | `target_name` | Local declarations in a function, with static and initializer flags |
| `get_xrefs` | `target_name` | References to variables and functions, distinguished by target ID |

#### Calls, input and memory

| Query | Input | Result |
| --- | --- | --- |
| `get_format_string_calls` | None | Format arguments in printf-family calls and whether each is a literal |
| `find_system` | None | Calls to system, command text, and contributing variable names when available |
| `find_taint` | None | Sink arguments that can receive tainted data |
| `get_memcpy_like_calls` | None | Memory operations including builtins, one row per argument |
| `get_string_comparisons` | None | String comparison calls and arguments |
| `get_weak_crypto_calls` | None | API names such as `rand_r` and `mbedtls_md5` |
| `get_strlen_allocs` | None | Allocation sizes that may omit a string terminator |
| `get_freed_not_nulled` | None | Freed variables and fields without a matching clear before use or exit |
| `get_uninit_locals` | None | Local variables that may be read before initialization |

#### Control flow and global variables

| Query | Input | Result |
| --- | --- | --- |
| `get_calls_in_loops` | None | Calls with the innermost loop role, such as `cond` or `body` |
| `get_switch_no_default` | None | Switches without a default, excluding exhaustive enum switches |
| `get_unbounded_traversals` | None | Loops without a recognized comparison or countdown |
| `get_global_reads` | None | Global reads, excluding stores and address-only uses |
| `get_global_writes` | None | Stores to globals, their fields and array elements |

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
