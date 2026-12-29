"""Check both compilation queries against several builds of the same source."""

import json
from pathlib import Path
import subprocess
import tempfile
import unittest


LIBRARY = Path(__file__).resolve().parents[1]
ENGINE = LIBRARY.parent
SOURCE = LIBRARY / "tests/cpp/get_compilation_globals"


def relic(*args):
    process = subprocess.run(
        [ENGINE / "target/release/relic", *args], cwd=ENGINE,
        capture_output=True, text=True, timeout=60,
    )
    if process.returncode:
        raise RuntimeError(process.stderr.strip() or f"relic exited with {process.returncode}")
    return process.stdout


def command(*flags):
    return dict(directory=str(SOURCE), file="config.c",
                arguments=["clang", *flags, "-c", "config.c"])


class CompilationQueries(unittest.TestCase):
    def test_command_and_declaration_ids(self):
        enabled = command("-DFLAG=1", "-I", ".", "-I", "include")
        disabled = command("-DFLAG=0")
        # Replacing mode with 3 breaks both declarations of mode. Give first
        # a unique name so we can identify facts from the failed build.
        failed = command("-DFLAG=1", "-Dmode=3", "-Dfirst=partial_first")
        with tempfile.TemporaryDirectory() as work:
            db = Path(work) / "db"
            commands = [enabled, disabled, enabled, failed]
            (Path(work) / "compile_commands.json").write_text(json.dumps(commands))
            relic("create-db", "--compile-commands", work, "--lang", "cpp",
                  "--project-root", SOURCE, "-o", db, "--allow-partial")
            variables = (db / "variables.facts").read_text().splitlines()
            self.assertIn("partial_first", [row.split("\t")[1] for row in variables])

            def query(name, *args):
                result = relic("query", LIBRARY / "queries" / f"{name}.dl",
                               "--db", db, "--format", "json", *args)
                return json.loads(result)["result"]

            # Reconstruct each argument list by position. The duplicate command
            # should disappear, but both occurrences of -I must remain.
            rows = query("get_compilations")
            units = {row["compilation_id"] for row in rows}
            self.assertEqual(len(units), 3)
            self.assertEqual({row["directory"] for row in rows}, {str(SOURCE)})
            self.assertEqual({row["file"] for row in rows}, {str(SOURCE / "config.c")})
            builds = {}
            for unit in units:
                args = sorted((row for row in rows if row["compilation_id"] == unit),
                              key=lambda row: row["arg_index"])
                self.assertEqual([row["arg_index"] for row in args], list(range(len(args))))
                status, = {row["succeeded"] for row in args}
                builds[unit] = ([row["argument"] for row in args], status)
            self.assertCountEqual(
                builds.values(),
                [(enabled["arguments"], 1), (disabled["arguments"], 1), (failed["arguments"], 0)],
            )

            # Match the two queries by ID instead of assuming a particular ID order.
            declarations = query("get_compilation_globals", "--input", "target_name=first",
                                 "--input", "target_name=second", "--input", "target_name=partial_first")
            self.assertEqual({row["main_file"] for row in declarations}, {str(SOURCE / "config.c")})
            self.assertCountEqual(
                [(builds[row["compilation_id"]], row["name"]) for row in declarations],
                [((enabled["arguments"], 1), "first"), ((disabled["arguments"], 1), "second")],
            )


if __name__ == "__main__":
    unittest.main()
