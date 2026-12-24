"""对照、逐字复验和整题记录的边界检查，不计真实运行时间。"""

import contextlib
import json
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

import compare
import problems
import trace_compare


class RunnerTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.folder = Path(tmp.name)

    def test_compiler_options(self):
        with patch("compare.subprocess.check_output", return_value="GNU 15.2\n"):
            with patch.dict(os.environ, CXX="g++"):
                self.assertEqual(compare.toolchain(), (["g++"], "GNU 15.2"))
            with patch.dict(os.environ, CXX="g++ -ffast-math"):
                command, info = compare.toolchain()
                self.assertEqual(command, ["g++", "-ffast-math"])
                self.assertIn("-ffast-math", info)

    def test_same_study_different_subsets(self):
        # A 写完源码但未编译，B 插入并完成，然后 A 继续。
        x = ("study-old", "// A", ["g++"], "GNU")
        y = ("study-old", "// B", ["g++"], "GNU")
        calls = []

        def build(cmd, **kwargs):
            src = Path(cmd[-3])
            if not calls:
                calls.append("nested")
                self.assertEqual(compare.compile_one(y).read_text(), "// B")
            marker = src.read_text().splitlines()[-1]
            calls.append(marker)
            Path(cmd[-1]).write_text(marker)

        with (
            patch.object(compare, "BUILD", self.folder),
            patch("compare.lock", side_effect=lambda _: contextlib.nullcontext()),
            patch("compare.subprocess.run", side_effect=build),
        ):
            a = compare.compile_one(x)
            b = compare.compile_one(y)
            self.assertNotEqual(a, b)
            self.assertEqual(a.read_text(), "// A")
            self.assertEqual(b.read_text(), "// B")
            self.assertEqual(compare.compile_one(x), a)
        self.assertEqual(calls, ["nested", "// B", "// A"])

    def test_compile_error(self):
        def build(cmd, **kwargs):
            Path(cmd[-1]).write_text("unfinished")
            raise subprocess.CalledProcessError(1, cmd)

        args = ("test", "bad", ["g++"], "GNU")
        with (
            patch.object(compare, "BUILD", self.folder),
            patch("compare.lock", side_effect=lambda _: contextlib.nullcontext()),
            patch("compare.subprocess.run", side_effect=build) as call,
        ):
            for _ in range(2):
                with self.assertRaises(subprocess.CalledProcessError):
                    compare.compile_one(args)
        self.assertEqual(call.call_count, 2)

    def test_repetitions(self):
        bins = {"old": "A", "new": "B"}
        good = (100, 20, 800, 11)
        with patch.object(compare, "execute", return_value=good) as call:
            row = compare.run_pair("case", 2, bins, 6)
            order = "".join(p.args[0] for p in call.call_args_list)
            self.assertEqual(order, "BA" + "ABBA" * 3)
            self.assertEqual(row["samples"], {tag: [good[:3]] * 6 for tag in bins})
        for bad in ((0, -1, 80, 11), (20, -2, 80, 11), (20, 21, 80, 11),
                    (20, 10, 0, 11), (20, 10, 80, 12), (20, -1, 80, 11)):
            with self.subTest(record=bad), patch.object(compare, "execute", side_effect=[good, bad]):
                with self.assertRaises(ValueError):
                    compare.run_pair("case", 2, bins, 6)

    def test_trace_mismatch(self):
        # 保持字节数、折叠值和分段标志相同，只在二进制流末尾改变一个字。
        def capture(cmd, **kwargs):
            kwargs["stdout"].write(bytes(8 * 317) + cmd[0].encode() * 8)
            return subprocess.CompletedProcess(cmd, 0, stderr="30 -1 1000 1 11")

        with (
            patch.object(compare, "BUILD", self.folder),
            patch("compare.lock", side_effect=lambda _: contextlib.nullcontext()),
            patch("trace_compare.subprocess.run", side_effect=capture),
        ):
            with self.assertRaisesRegex(ValueError, "字节"):
                trace_compare.compare_one("A", "B", "case", 1)

    def test_timeout_logging(self):
        def check(run, seed):
            run("test", "source", "answer")

        error = subprocess.TimeoutExpired("test", 15, output=b"part", stderr=b"bad\xff")
        with (
            patch.object(problems, "BUILD", self.folder),
            patch("problems.subprocess.run", side_effect=error),
            self.assertRaises(RuntimeError),
        ):
            problems.execute("case", (["test"], check), {"test": "exe"}, 17, 1)
        row = json.loads((self.folder / "case/17.json").read_text())
        self.assertEqual(row["seed"], 17)
        self.assertEqual(row["input"], "source")
        self.assertEqual(row["expected"], "answer")
        self.assertEqual(row["output"], "part")
        self.assertEqual(row["stderr"], r"bad\xff")
        self.assertEqual(row["timeout"], 15)

    def test_record_fields(self):
        (self.folder / "test.cpp").write_text("// program")
        (self.folder / "case.py").write_text("# checker")
        path = self.folder / "report.json"
        with (
            patch.object(problems, "EXAMPLES", self.folder),
            patch.object(problems, "TESTS", self.folder),
            patch.object(problems, "REPORT", path),
            patch.object(problems, "scripts", return_value={"case": (["test"], None)}),
        ):
            report = {**problems.hashes("case", ["test"]), "rounds": 1000, "runs": {"test": 1000}}
            for change in ({}, {"seed": None}, {"seed": 17, "rounds": 1000.0},
                           {"seed": 17, "runs": {"test": 1000.0}}, {"seed": 17, "runs": {"test": 999}}):
                path.write_text(json.dumps({"case": {**report, **change}}))
                with self.assertRaises(ValueError):
                    problems.validate()
            path.write_text(json.dumps({"case": {**report, "seed": 17}}))
            self.assertEqual(problems.validate()["case"]["seed"], 17)


if __name__ == "__main__":
    unittest.main()
