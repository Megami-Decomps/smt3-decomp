#!/usr/bin/env python3
"""Policy-only Ninja edits must recheck, but not recompile, cached EE objects."""

import io
from pathlib import Path
import shlex
import shutil
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from ninja_syntax import Writer  # noqa: E402
import configure  # noqa: E402


@unittest.skipUnless(shutil.which("ninja") and shutil.which("cc"), "requires Ninja and host C compiler")
class NinjaAsmcheckTests(unittest.TestCase):
    def test_budget_and_source_edits(self):
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp)
            (directory / "tools").mkdir()
            (directory / "config").mkdir()
            shutil.copyfile(ROOT / "tools/check_inline_asm.py", directory / "tools/check_inline_asm.py")
            source = directory / "unit.c"
            fixture = """static void fixture_noop(void) {}
int func(void) {
    FAKEMATCH_ASM_FIXTURE();
    return VALUE;
}
"""
            source.write_text(fixture.replace("VALUE", "7"))
            budget = directory / "config/fakematch_budget.txt"
            allowed = "unit.c func 1\n"
            budget.write_text(allowed)
            stamp = "unit.stamp"
            outputs = ("prod.o", "skip.o")
            graph = io.StringIO()
            writer = Writer(graph)
            writer.rule("cc", "cc $cdefs -DFAKEMATCH_ASM_FIXTURE=fixture_noop "
                        "-c $in -o $out && touch $out.s $out.proof.json",
                        description="compile $out")
            writer.rule("asmcheck",
                        f"{shlex.quote(sys.executable)} tools/check_inline_asm.py $in && touch $out",
                        description="asm-check $in")
            writer.build(stamp, "asmcheck", source.name,
                         implicit=["config/fakematch_budget.txt", "tools/check_inline_asm.py"])
            for obj in outputs:
                cdefs = "" if obj == "prod.o" else "-DSKIP_ASM"
                configure.write_ee_cc(writer, obj, source.name, stamp,
                                      implicit=[], variables={"cdefs": cdefs})
            (directory / "build.ninja").write_text(graph.getvalue())

            def build(*targets, ok=True):
                run = subprocess.run(["ninja", *targets], cwd=directory, text=True,
                                     stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
                self.assertEqual(run.returncode == 0, ok, run.stdout)
                return run.stdout

            def snapshots():
                return [(p.stat().st_mtime_ns, p.read_bytes())
                        for p in (directory / name for name in outputs)]

            initial = build(*outputs)
            for name in outputs:
                self.assertIn(f"compile {name}", initial)
            cached = snapshots()

            budget.write_text(allowed + "# budget-only comment edit\n")
            rechecked = build(*outputs)
            self.assertIn("asm-check unit.c", rechecked)
            self.assertNotIn("compile ", rechecked)
            self.assertEqual(cached, snapshots())

            budget.write_text("# no exemptions\n")
            for name in outputs:
                denied = build(name, ok=False)
                self.assertIn("limit 0", denied)
                self.assertNotIn("compile ", denied)
                self.assertEqual(cached, snapshots())

            budget.write_text(allowed)
            build(*outputs)
            source.write_text(fixture.replace("VALUE", "8"))
            rebuilt = build(*outputs)
            self.assertIn("asm-check unit.c", rebuilt)
            for name in outputs:
                self.assertIn(f"compile {name}", rebuilt)
            self.assertTrue(all(old[1] != new[1] for old, new in zip(cached, snapshots())))


if __name__ == "__main__":
    unittest.main()
