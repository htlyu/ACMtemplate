"""模板、整题、清单及对拍工具的契约测试。"""

import re
import shlex
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from catalog import catalog, demo, migration
from check import TESTS, includes, independent, run_suite, sample_block, sample_checks
from paste import ALGO, EXAMPLES, environment, guard, order, snippet, source, submission, sync, with_demo


class TemplateTests(unittest.TestCase):
    def test_manual_examples(self):
        entries = catalog()
        outputs, checks = sample_checks(entries)
        for e in entries:
            with self.subTest(template=e.name):
                calls = "".join(s for s in e.usage.split("\\n") if not s.strip().startswith("//"))
                # 计时器和随机数据每次输出不同，只查结果条件。
                varies = e.name in ("misc/timer", "misc/random_data")
                if varies:
                    self.assertIn(e.name, checks)
                elif "cout" in calls or ".write(" in calls:
                    self.assertIn(e.name, outputs)
                if e.name in checks:
                    self.assertIn(checks[e.name], sample_block(e, checks))
        for row in (["absent", "-", "true"], [entries[0].name, "-", "-"],
                    [entries[0].name, "1", "-"], [entries[0].name, "-", "true"]):
            with patch("check.rows", return_value=[row, row]):
                with self.assertRaises(ValueError):
                    sample_checks(entries)

    def test_catalog(self):
        sync()
        entries = catalog()
        self.assertEqual(len(migration(entries)), 229)
        tested = {p for f in TESTS.glob("*.cpp") for p in includes(f) if p.is_relative_to(ALGO)}
        self.assertEqual({e.path for e in entries}, tested)
        for entry in entries:
            for text in (entry.path.read_text(), snippet([entry.name])):
                for line in environment().splitlines():
                    if line:
                        self.assertNotIn(line, text, entry.name)
                self.assertNotIn('#include "', text)
                independent(environment() + text + demo(entry), entry.name)
            self.assertEqual(entry.path.read_text().count(guard(entry.name)), 1)

    def test_bad_path(self):
        for p in ("graph/unknown", "../contest", "/tmp/missing", "../tests/test"):
            with self.assertRaises(ValueError):
                source(p)
        with self.assertRaises(ValueError):
            submission(ROOT / "template.cpp")
        with self.assertRaises(ValueError):
            independent('#include "contest.hpp"\nsigned main() {}', "hidden prefix")

    def test_standalone(self):
        names = ["tree/virtual_tree", "tree/subtree_modes"]
        cmd = [sys.executable, "tools/paste.py", "--standalone"]
        code = subprocess.check_output([*cmd, *names], cwd=ROOT, text=True)
        self.assertEqual(code, environment() + snippet(names))
        self.assertEqual(code.count("struct Hld\n"), 1)
        self.assertNotIn("signed main", code)
        mixed = subprocess.check_output([*cmd, names[0], names[1] + "_fast"], cwd=ROOT, text=True)
        self.assertEqual(mixed.count("struct Hld\n"), 1)
        for args in (["--full", *names], [names[0], names[0] + "_fast"]):
            p = subprocess.run([*cmd, *args], cwd=ROOT, capture_output=True)
            self.assertNotEqual(p.returncode, 0)
            self.assertEqual(p.stdout, b"")

    def test_demo(self):
        for name in ("graph/dinic", "tree/virtual_cut", "misc/pbds"):
            entry = next(e for e in catalog() if e.name == name)
            self.assertEqual(with_demo(name), environment() + snippet([name]) + "\n" + demo(entry))
            self.assertEqual(with_demo(name + ".hpp"), with_demo(name))

    def test_handbook_environment(self):
        from docs import arrange, explanations, manual, markdown, number, row

        entries = catalog()
        items, notes = number(entries), explanations(entries)
        book = markdown(items, notes)
        self.assertEqual(book.count(environment().rstrip()), 1)
        self.assertEqual(book.count("\nsigned main()\n{"), len(entries))
        for line in environment().splitlines():
            if line:
                # 说明文字可以提到环境，独占一行的代码只能有一份。
                self.assertEqual(book.splitlines().count(line), 1, line)
        # 印刷版逐行排代码，公共环境的每一行也只能出现一次。
        printed = manual(items, notes).splitlines()
        self.assertEqual(sum(s.startswith(r"\MainStart") for s in printed), len(entries))
        for data in arrange(environment()):
            self.assertEqual(printed.count(row(*data[:3])), 1, data)

    def test_pdf_notes(self):
        from docs import pdf_notes

        line = 'auto a = "//⋯・";'
        self.assertEqual(pdf_notes(line + " // ⋯・"), line + " // …·")
        self.assertEqual(pdf_notes("// ⋯\n" + line + "\f// ・"), "// …\n" + line + "\f// ·")

    def test_printed_code(self):
        from docs import printed

        code = "// 甲\nint a = 1;\n\n// 乙\n// 丙\nint b;\n// 丁\nsigned main()\n{\n}\n"
        self.assertEqual(printed(code), "int a = 1;  // 甲\n// 乙\n// 丙\nint b;\n"
                         "// 丁\nsigned main()\n{\n}\n")
        for e in catalog():
            # 只许挪注释，去掉注释后代码的每一行和次序都不变。
            old, new = ([s for s in (re.sub(r"\s*//.*", "", x) for x in t.splitlines()) if s.strip()]
                        for t in (snippet([e.name]), printed(snippet([e.name]))))
            self.assertEqual(old, new, e.name)

    def test_failure_replay(self):
        with tempfile.TemporaryDirectory(dir=ROOT) as folder, patch("check.BUILD", Path(folder)):
            binary = Path(folder) / "fixture"
            params = "GROUP=fixture ROUNDS=1 SEED=17"
            binary.write_text(
                "#!/usr/bin/env python3\nimport os, pathlib, sys\n"
                f"pathlib.Path(os.environ['CASE_FILE']).write_text('{params}\\n[4 2]\\n--\\nstale')\n"
                "sys.exit('fixture failed')\n"
            )
            binary.chmod(0o700)
            with self.assertRaisesRegex(RuntimeError, "fixture failed"):
                run_suite(binary, 1000)
            log = (Path(folder) / "failures/fixture.txt").read_text()
            self.assertEqual(log.splitlines()[0], f"{params} {binary.relative_to(ROOT)}")
            self.assertIn("[4 2]", log)
            self.assertNotIn("stale", log)
            self.assertFalse(binary.with_suffix(".case").exists())

    def test_combination(self):
        names = ["data_structure/tree_mo", "tree/hld.hpp", "tree/lca_rmq"]
        fragment = snippet(names)
        self.assertNotIn("#define int", fragment)
        self.assertNotIn("#include", fragment)
        self.assertNotIn("signed main()", fragment)
        code = snippet(names, full=True)
        self.assertEqual(code, environment() + fragment + "\n" +
                         (ROOT / "template.cpp").read_text().removeprefix(environment()))
        for item in ("struct Hld\n{", "#define int long long", "signed main()", "void solve()"):
            self.assertEqual(code.count(item), 1)
        self.assertNotIn("#pragma once", code)
        self.assertNotIn("#ifndef ACM_", code)
        self.assertLess(code.index("struct Hld\n{"), code.index("struct LcaRmq"))
        self.assertEqual(snippet(["graph/dinic"]).count("struct Dinic\n{"), 1)

    def test_pbds_headers(self):
        names = ["misc/pbds", "misc/ordered_bag"]
        code = snippet(names)
        self.assertEqual(code.count("#include <ext/pb_ds/assoc_container.hpp>"), 1)
        self.assertEqual(code.count("#include <ext/pb_ds/tree_policy.hpp>"), 1)
        self.assertLess(code.index('#pragma push_macro("int")'), code.index("#undef int"))
        self.assertLess(code.index("#undef int"), code.index("#include <ext/"))
        self.assertLess(code.rindex("#include <ext/"), code.index('#pragma pop_macro("int")'))
        full = snippet(names, full=True)
        self.assertEqual(full.count("#define int long long"), 1)
        self.assertLess(full.rindex("#include <ext/"), full.index("#define int long long"))
        self.assertNotIn("#undef int", full)
        self.assertNotIn("__gnu_pbds", snippet(["graph/dinic"]))

    def test_dependency_order(self):
        graph = {"a": ["b", "c"], "b": ["d"], "c": ["d"]}
        self.assertEqual(order(["a", "b", "c"], graph), ["d", "b", "c", "a"])
        graph["d"] = ["a"]
        with self.assertRaises(ValueError):
            order(["a"], graph)

    def test_examples(self):
        examples = sorted(EXAMPLES.glob("*.cpp"))
        self.assertEqual({p.stem for p in examples}, {p.parent.name for p in EXAMPLES.glob("*/*.in")})
        for path in examples:
            text = path.read_text()
            independent(text, path.name)
            self.assertEqual(text.count("signed main()"), 1)
            inputs = list(path.with_suffix("").glob("*.in"))
            self.assertGreaterEqual(len(inputs), 2)
            self.assertTrue(all(p.with_suffix(".out").exists() for p in inputs))
        self.assertEqual(submission(examples[0]), examples[0].read_text())

    def test_checkers_reject_extra_answers(self):
        with tempfile.TemporaryDirectory() as folder:
            result = Path(folder) / "extra.out"
            for checker in sorted(EXAMPLES.glob("*/checker.py")):
                for case in sorted(checker.parent.glob("*.in")):
                    with self.subTest(case=case.relative_to(EXAMPLES)):
                        result.write_text(case.with_suffix(".out").read_text() + "\n-987654321\n")
                        p = subprocess.run([sys.executable, checker, case, result],
                                           capture_output=True, timeout=10)
                        self.assertNotEqual(p.returncode, 0, "校验器接受了多余的输出")

    def test_seed_names(self):
        names = set()
        for path in TESTS.glob("*.cpp"):
            for line in path.read_text().splitlines():
                if 'stress("' in line:
                    name = line.split('stress("')[1].split('"')[0]
                    self.assertTrue(name.replace("_", "").isalnum(), name)
                    self.assertNotIn(name, names)
                    names.add(name)
        self.assertTrue(names)


class TraceTests(unittest.TestCase):
    def test_archived_samples(self):
        # 只改内存中的副本，错误的校验字、耗时或批次数均不能混进汇总。
        import optimization as opt

        key = "138"
        src = opt.baseline(key)
        versions = {name: [(key, src, "test")] for name in ("old", "new")}
        hashes = {name: opt.digest(src + "test") for name in versions}
        shared = dict(compiler="fixture", flags=opt.FLAGS, hashes={key: hashes},
                      probe=opt.digest((opt.DATA / "probe.hpp").read_text()))
        result = dict(**shared, seed=20261224, repeat=6, samples=[])
        trace = {}
        for i, count in enumerate(opt.BATCHES[key]):
            series = {name: [[1000, -1, 100] for _ in range(6)] for name in versions}
            result["samples"].append(dict(job=key, mode=i, checksum=42, samples=series))
            trace[f"{key}/{i}"] = dict(words=count, split=False, checksum=42,
                                       sha=opt.digest(str(i)))
        opt.validate(result, versions)
        row = result["samples"][0]
        with patch.dict(row, checksum=-1), self.assertRaises(ValueError):
            opt.validate(result, versions)
        with patch.dict(row["samples"], old=[[float("inf"), -1, 100]] * 6), self.assertRaises(ValueError):
            opt.validate(result, versions)
        with patch.object(opt, "read_archive", return_value=dict(**shared, trace=trace)):
            self.assertEqual(opt.trace_count(result), sum(opt.BATCHES[key]))
            with patch.dict(trace["138/0"], split=0), self.assertRaises(ValueError):
                opt.trace_count(result)
            with patch.dict(trace["138/2"], words=opt.BATCHES[key][2] + 1), self.assertRaises(ValueError):
                opt.trace_count(result)

    def test_movement(self):
        from optimization import movement

        def samples(mid, peak=10):
            return [(mid + d, -1, peak if d == 1 else 9) for d in (1, -5, 5, -1)]

        self.assertEqual(movement(samples(1000010), samples(900009, 11)), ("close", False))
        self.assertEqual(movement(samples(1000120), samples(1100132, 12)), ("close", True))
        self.assertEqual(movement(samples(1000010), samples(900008)), ("fast", False))
        self.assertEqual(movement(samples(1000120), samples(1100133)), ("slow", False))
        self.assertEqual(movement(samples(100)[:3], samples(112)[:3]), ("slow", False))

    def test_missing_trace(self):
        # 即使进程声称校验相同，空流或少写一个字也必须拒绝。
        from trace_compare import capture

        with tempfile.TemporaryFile() as f, patch("trace_compare.subprocess.run") as run:
            run.return_value = subprocess.CompletedProcess([], 0, stderr="10 -1 2000 1 42")
            with self.assertRaisesRegex(ValueError, "应写入"):
                capture("test", "check", 0, f)
            f.truncate(8 * (313 + 4))
            with self.assertRaisesRegex(ValueError, "应写入"):
                capture("test", "check", 0, f)
            f.truncate(8 * (313 + 4 + 1))
            self.assertEqual(capture("test", "check", 0, f), (1, 42, False))


class DuelTests(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        self.fail = self.root / "failures"
        self.generator = self.python("import sys; print(sys.argv[1])")
        self.echo = self.python("print(input())")

    @staticmethod
    def python(code):
        return shlex.join([sys.executable, "-c", code])

    def duel(self, *flags, success=True, generator=None, candidate=None):
        cmd = [sys.executable, ROOT / "tools/duel.py", "--seed", "7", "--rounds", "3",
               "--generator", generator or self.generator, "--candidate", candidate or self.echo,
               "--failures", self.fail, *flags]
        p = subprocess.run(cmd, cwd=ROOT, text=True, capture_output=True, timeout=15)
        self.assertEqual(p.returncode == 0, success, (p.stdout, p.stderr))
        if not success:
            folder, = self.fail.iterdir()
            self.assertEqual((folder / "seed.txt").read_text().strip(), "7")
            self.assertIn("seed=7", (folder / "failure.txt").read_text())
            return folder
        self.assertIn("通过 3 组", p.stdout)

    def test_compare(self):
        self.duel("--reference", self.echo)
        self.assertFalse(self.fail.exists())
        folder = self.duel("--reference", self.echo, candidate=self.python("print(0)"), success=False)
        for name, want in (("case.in", "7"), ("reference.out", "7"), ("candidate.out", "0")):
            self.assertEqual((folder / name).read_text().strip(), want)

    def test_process_error(self):
        candidate = self.python("import sys; sys.exit('deliberate error')")
        folder = self.duel("--reference", self.echo, candidate=candidate, success=False)
        self.assertIn("deliberate error", (folder / "candidate.out.err").read_text())

    def test_timeout(self):
        sleep = self.python("import time; time.sleep(3)")
        folder = self.duel("--timeout", "0.5", "--reference", self.echo, candidate=sleep, success=False)
        self.assertIn("timed out", (folder / "failure.txt").read_text())

    def test_checker(self):
        path = EXAMPLES / "misc_construct"
        gen = shlex.join([sys.executable, str(path / "data.py")])
        checker = shlex.join([sys.executable, str(path / "checker.py")])
        solve = self.python("n,m=map(int,input().split()); print(*([1]*(n-1)+[m-n+1] if m>=n else [-1]))")
        self.duel("--checker", checker, generator=gen, candidate=solve)
        folder = self.duel("--checker", checker, generator=gen, candidate=self.python("print(0)"),
                           success=False)
        self.assertTrue((folder / "checker.log.err").exists())

    def test_invalid_constructions(self):
        checker = EXAMPLES / "misc_construct/checker.py"
        a, b = self.root / "in", self.root / "out"
        for data, answer, valid in [
            ("3 10", "1 1 8", True), ("3 10", "8 1 1", True), ("3 10", "9 1", False),
            ("3 10", "1 0 9", False), ("3 10", "1 1 9", False), ("3 10", "-1", False),
            ("3 1", "-1", True), ("3 1", "-1 1", False), ("0 0", "-1", True),
        ]:
            a.write_text(data)
            b.write_text(answer)
            p = subprocess.run([sys.executable, checker, a, b], capture_output=True)
            self.assertEqual(p.returncode == 0, valid, (data, answer))


if __name__ == "__main__":
    unittest.main()
