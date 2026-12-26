"""用 Python 核对闭矩形交集和、实数费用流与反向残量。"""

import subprocess
import sys
import unittest
from fractions import Fraction
from pathlib import Path
from random import Random

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

from check import Builder, independent, write_if_changed
from paste import environment, snippet

# 坐标到 10^5、权值到 10^6，答案不超过 long long。
LOW, HIGH = -(10**5), 10**5
WEIGHT = 10**6
DRIVER = r"""
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    while (cin >> n >> q) {
        vector<array<int, 5>> a(n);
        vector<array<int, 4>> b(q);
        for (auto& v : a)
            for (int& x : v) cin >> x;
        for (auto& v : b)
            for (int& x : v) cin >> x;
        auto ans = offline_rectangle_sum(a, b);
        if (ssize(ans) != q) abort();
        for (int x : ans) cout << x << '\n';
    }
}
"""


def examples(seed):
    g = Random(seed)

    def coordinate():
        return g.choice([LOW, LOW + 1, -1, 0, 1, HIGH - 1, HIGH, g.randint(LOW, HIGH)])

    def box():
        x, u = sorted((coordinate(), coordinate()))
        y, v = sorted((coordinate(), coordinate()))
        return x, y, u, v

    for i in range(3500):
        updates = []
        for _ in range(g.randint(1, 11)):
            region = box()
            w = g.choice([WEIGHT, -WEIGHT, 1, -1, g.randint(-WEIGHT, WEIGHT)])
            updates.extend([(*region, w), (*region, -w)])
        for _ in range(g.randint(1, 10)):
            x, y = coordinate(), coordinate()
            updates.append((x, y, min(HIGH, x + 13), min(HIGH, y + 27), coordinate()))
        if i % 2:
            updates.append((*box(), g.choice([1, -1, 2, -2])))
        g.shuffle(updates)
        yield updates, [box() for _ in range(20)]


class RectangleTest(unittest.TestCase):
    def test_signed_cancellation(self):
        builder = Builder(False, 1)
        source = environment() + snippet(["data_structure/offline_rectangle_sum"]) + DRIVER
        dest = builder.dir / "exact" / "rectangles"
        path = dest.with_suffix(".cpp")
        write_if_changed(path, source)
        builder.compile(path, dest, independent(source, dest.name))
        rows, answers, cases = [], [], []
        for i, (updates, questions) in enumerate(examples(17182026)):
            good = []
            for a, b, c, d in questions:
                parts = [
                    max(0, min(c, u) - max(a, x) + 1) * max(0, min(d, v) - max(b, y) + 1) * w
                    for x, y, u, v, w in updates
                ]
                good.append((a, b, c, d))
                answers.append(sum(parts))
                cases.append((i, len(good)))
            rows.append(f"{len(updates)} {len(good)}")
            rows.extend(" ".join(map(str, x)) for x in updates + good)

        self.assertEqual(len(answers), 70000)
        out = subprocess.run(
            [dest],
            input="\n".join(rows) + "\n",
            text=True,
            capture_output=True,
            timeout=60,
            check=True,
        ).stdout.splitlines()
        self.assertEqual(len(out), len(answers))
        for label, target, value in zip(cases, answers, out):
            self.assertEqual(int(value), target, f"种子 17182026，组号与查询 {label}")


FLOW_DRIVER = r"""
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << setprecision(30);
    int n, cap;
    while (cin >> n >> cap) {
        MinCostFlow<long double> f(n + 1);
        for (int i = 1; i <= n; ++i) {
            int w, base;
            cin >> w >> base;
            f.add_edge(i, i + 1, cap, (long double)w / base);
        }
        for (auto [s, t] : {pair{1LL, n + 1}, pair{n + 1, 1LL}}) {
            auto z = f.send(s, t, cap);
            if (!z || z->first != cap) abort();
            cout << z->second << ' ';
        }
        cout << '\n';
    }
}
"""


class FlowTest(unittest.TestCase):
    def test_residual_paths(self):
        builder = Builder(False, 1)
        source = environment() + snippet(["graph/min_cost_flow"]) + FLOW_DRIVER
        dest = builder.dir / "exact" / "cost"
        path = dest.with_suffix(".cpp")
        write_if_changed(path, source)
        builder.compile(path, dest, independent(source, dest.name))
        g = Random(2026145101)
        inputs, answers = [], []
        for j in range(6500):
            # 单价是最多 9 位小数，绝对值不超过 10^6，常有正负抵消。
            seq = []
            for _ in range(g.randint(1, 30)):
                base = 10 ** g.randint(0, 9)
                x = g.randint(-(10**6) * base, 10**6 * base)
                seq.append((x, base))
                if not g.randrange(3):
                    seq.append((-x, base))
            if j % 7 == 0:
                seq += [(-x, base) for x, base in seq]
                seq += [(1, 10), (1, 5), (-3, 10)]
            g.shuffle(seq)
            cap = g.choice([1, 10**9, g.randint(1, 10**9)])
            prices = [Fraction(x, base) for x, base in seq]
            # 按 double 算：存单价、累加各舍入一次，每次误差不超过
            # 2^-53 乘绝对值之和。乘流量再舍入一次，共 k + 2 次，界放宽一倍。
            bound = sum(map(abs, prices)) * cap * (len(seq) + 2) / 2**52
            answers.append((sum(prices) * cap, bound))
            inputs.append(f"{len(seq)} {cap}\n" + "".join(f"{x} {b}\n" for x, b in seq))
        rows = subprocess.run(
            [dest],
            input="".join(inputs),
            text=True,
            capture_output=True,
            timeout=60,
            check=True,
        ).stdout.splitlines()
        self.assertEqual(len(rows), len(answers))
        for j, (row, (target, bound)) in enumerate(zip(rows, answers)):
            there, back = map(Fraction, row.split())
            message = f"种子 2026145101，第 {j} 组\n{inputs[j]}"
            self.assertLessEqual(abs(there - target), bound, message)
            self.assertLessEqual(abs(back + target), bound, message)


if __name__ == "__main__":
    unittest.main()
