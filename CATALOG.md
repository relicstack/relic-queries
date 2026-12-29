# Query catalog

Select a query name to open its source. See [Run a query](README.md#run-a-query)
for a command you can adapt. Each input uses a separate `--input` option.

**Stable** queries cover the cases tested for this preview. **Experimental**
queries can miss matches or report extra candidates. Review the surrounding
code before acting on a result. Indirect call targets are estimates, especially
when pointers can alias. Both categories can change in future previews.

## Stable

| Query | Input | Result |
| --- | --- | --- |
| [`find_function`](queries/find_function.dl) | `target_name` | Function definitions and parameter counts |
| [`find_macro`](queries/find_macro.dl) | `target_name` | Macro definitions, bodies, and source spans |
| [`get_macro_uses`](queries/get_macro_uses.dl) | `target_name` | Macro expansions and preprocessor references |
| [`get_callers`](queries/get_callers.dl) | `target_name` | Call sites that can reach the named callee in one step |
| [`get_callees`](queries/get_callees.dl) | `target_name` | Call targets in the named function |
| [`get_callers_transitive`](queries/get_callers_transitive.dl) | `target_name` | Definitions that can reach the named function |
| [`get_callees_transitive`](queries/get_callees_transitive.dl) | `target_name` | Definitions reachable from the named function |
| [`get_call_path`](queries/get_call_path.dl) | `target_src`, `target_dst` | All edges on any route between the two functions |
| [`get_returns`](queries/get_returns.dl) | `target_name` | Return expressions and locations in a function |
| [`get_loops`](queries/get_loops.dl) | None | Loop kinds, enclosing functions, and locations |
| [`get_alloc_sites`](queries/get_alloc_sites.dl) | None | Allocation calls and their arguments |
| [`get_free_sites`](queries/get_free_sites.dl) | None | Deallocation calls and the expressions they free |
| [`get_unsafe_string_ops`](queries/get_unsafe_string_ops.dl) | None | Calls to functions in the unsafe string policy |

## Experimental

### Compilations

These queries need a database built with Relic schema 2. Relic v0.1.0 uses
schema 1. Rebuild the database with a compatible engine before running them.

| Query | Input | Result |
| --- | --- | --- |
| [`get_compilations`](queries/get_compilations.dl) | None | One row per command argument, with the main file, working directory and extraction status |
| [`get_compilation_globals`](queries/get_compilation_globals.dl) | `target_name` | Each declaration of a named global and the successful compilations that saw it |

For example, [config.c](tests/cpp/get_compilation_globals/config.c) declares
`first` with `-DFLAG=1` and `second` with `-DFLAG=0`. From the engine root,
create a temporary compilation database that lists both commands.

```sh
work=$(mktemp -d)
src=queries/tests/cpp/get_compilation_globals
python3 - "$src" > "$work/compile_commands.json" <<'PY'
import json
from pathlib import Path
import sys

folder = str(Path(sys.argv[1]).resolve())
print(json.dumps([
    {"directory": folder, "file": "config.c",
     "arguments": ["clang", f"-DFLAG={flag}", "-c", "config.c"]}
    for flag in (1, 0)
]))
PY
./target/release/relic create-db --compile-commands "$work" --lang cpp \
  --project-root "$src" -o "$work/db"
./target/release/relic query queries/queries/get_compilations.dl --db "$work/db"
./target/release/relic query queries/queries/get_compilation_globals.dl \
  --db "$work/db" --input target_name=first --input target_name=second
```

Match `compilation_id` across the results. Read the arguments in
`arg_index` order, starting with the compiler at 0. Check the output for
private paths and macro values before sharing it. A command with
`succeeded = 0` appears only in the first query, even with `--allow-partial`.

### Declarations and references

| Query | Input | Result |
| --- | --- | --- |
| [`get_includes`](queries/get_includes.dl) | None | Include directives, delimiters, and resolved paths |
| [`get_includers`](queries/get_includers.dl) | `target_name` | Files that include a header spelled as given, such as `stdio.h` |
| [`get_fields`](queries/get_fields.dl) | `target_name` | Field layout for a tag or type such as `struct Buf` |
| [`get_signature`](queries/get_signature.dl) | `target_name` | Return type, specifiers, variadic flag, and one row per fixed parameter. Index -1 means no fixed parameters |
| [`get_call_arguments`](queries/get_call_arguments.dl) | `target_name` | Arguments at each call to the named function, grouped by call ID |
| [`get_locals`](queries/get_locals.dl) | `target_name` | Local declarations in a function, with static and initializer flags |
| [`get_xrefs`](queries/get_xrefs.dl) | `target_name` | References to variables and functions, distinguished by target ID |

### Calls, input and memory

| Query | Input | Result |
| --- | --- | --- |
| [`get_format_string_calls`](queries/get_format_string_calls.dl) | None | Format arguments in printf-family calls and whether each is a literal |
| [`find_system`](queries/find_system.dl) | None | Calls to system, command text, and contributing variable names when available |
| [`find_taint`](queries/find_taint.dl) | None | Sink arguments that can receive tainted data |
| [`get_memcpy_like_calls`](queries/get_memcpy_like_calls.dl) | None | Memory operations including builtins, one row per argument |
| [`get_string_comparisons`](queries/get_string_comparisons.dl) | None | String comparison calls and arguments |
| [`get_weak_crypto_calls`](queries/get_weak_crypto_calls.dl) | None | API names such as `rand_r` and `mbedtls_md5` |
| [`get_strlen_allocs`](queries/get_strlen_allocs.dl) | None | Allocation sizes that may omit a string terminator |
| [`get_freed_not_nulled`](queries/get_freed_not_nulled.dl) | None | Freed variables and fields without a matching clear before use or exit |
| [`get_uninit_locals`](queries/get_uninit_locals.dl) | None | Local variables that may be read before initialization |

### Control flow and global variables

| Query | Input | Result |
| --- | --- | --- |
| [`get_calls_in_loops`](queries/get_calls_in_loops.dl) | None | Calls with the innermost loop role, such as `cond` or `body`, and the call ID to distinguish calls at one macro expansion |
| [`get_switch_no_default`](queries/get_switch_no_default.dl) | None | Switches without a default, excluding exhaustive enum switches |
| [`get_unbounded_traversals`](queries/get_unbounded_traversals.dl) | None | Loops without a recognized bound, countdown or constant-false guard |
| [`get_global_reads`](queries/get_global_reads.dl) | None | Global reads, including runtime array bounds. Excludes stores, address-only uses and fixed-size `sizeof` operands |
| [`get_global_writes`](queries/get_global_writes.dl) | None | Stores to globals, their fields and array elements |
