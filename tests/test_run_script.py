"""用真实编译器检查赛场脚本 run.sh：样例比对、越界、溢出、超时和对拍。"""

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
HEAD = (ROOT / "template.cpp").read_text().partition("void solve()")[0]


@unittest.skipUnless(shutil.which("g++") and shutil.which("timeout"), "需要 g++ 和 timeout")
class RunScriptTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.folder = Path(tmp.name)
        shutil.copy(ROOT / "run.sh", self.folder / "run.sh")

    def code(self, name, body):
        (self.folder / f"{name}.cpp").write_text(HEAD + "signed main(signed argc, char** argv)\n{\n" + body + "\n}\n")

    def run_script(self, *args):
        proc = subprocess.run(["./run.sh", *args], cwd=self.folder, capture_output=True,
                              text=True, timeout=100)
        return proc.returncode, proc.stdout + proc.stderr

    def sample(self, name, text, answer=None, suffix=".ans"):
        (self.folder / f"{name}.in").write_text(text)
        if answer is not None:
            (self.folder / f"{name}{suffix}").write_text(answer)

    def test_samples(self):
        self.code("a", "int x, y;\ncin >> x >> y;\ncout << x + y << ' ' << endl;")
        self.sample("a1", "1 2\n", "3\n")
        self.sample("a2", "2 2\n", "5\n", ".out")
        self.sample("a3", "40 2\n")
        for mode in ((), ("f",)):
            _, text = self.run_script("a", *mode)
            self.assertEqual(text.count("OK"), 1, text)
            self.assertEqual(text.count("WA"), 1, text)
            self.assertIn("42", text)

    def test_mistakes(self):
        # 每段都是赛场常见错误，查错编译必须停下来并指出行号。
        cases = {
            "vector": "vector<int> v(3);\nint i;\ncin >> i;\ncout << v[i];",
            "array": "static int v[3][3];\nint i;\ncin >> i;\ncout << v[0][i];",
            "overflow": "int i;\ncin >> i;\ncout << i * (int)4e18;",
            "divide": "int i;\ncin >> i;\ncout << 5 / (i - 3);",
            "empty": "vector<int> v;\nint i;\ncin >> i;\nif (i) cout << v.back();",
        }
        for name, body in cases.items():
            with self.subTest(name):
                self.code(name, body)
                self.sample(name + "1", "3\n", "0\n")
                _, text = self.run_script(name)
                self.assertIn("EXIT", text)
                self.assertNotIn("OK", text)

    def test_compile_error(self):
        self.code("a", "return x;")
        self.sample("a1", "", "")
        code, text = self.run_script("a")
        self.assertEqual(code, 1)
        self.assertNotIn("==", text)

    def test_timeout(self):
        self.code("a", "for (volatile int i = 0;; i = i + 1);")
        self.sample("a1", "", "")
        self.assertIn("EXIT 124", self.run_script("a", "f")[1])

    def test_stress(self):
        self.code("gen", "mt19937_64 rng(stoll(argv[1]));\ncout << rng() % 20 << endl;")
        self.code("slow", "int n;\ncin >> n;\ncout << n / 2 << endl;")
        self.code("a", "int n;\ncin >> n;\ncout << (n == 7 ? 0 : n / 2) << endl;")
        code, text = self.run_script("a", "s")
        self.assertEqual(code, 1, text)
        self.assertEqual((self.folder / "a_s.in").read_text(), "7\n")
        # 出错的数据变成样例，重测仍然报错。
        self.assertIn("WA", self.run_script("a")[1])


if __name__ == "__main__":
    unittest.main()
