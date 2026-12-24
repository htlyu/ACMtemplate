"""用 Python 大整数核对闭矩形交集和、实数费用流与反向残量。"""

import subprocess
import sys
import unittest
from pathlib import Path
from random import Random

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

from check import Builder, independent, write_if_changed
from paste import environment, snippet

LOW, HIGH = -(2**63), 2**63 - 1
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
        assert(ssize(ans) == q);
        for (i128 x : ans) cout << (int)(x >> 64) << ' ' << u64(x) << '\n';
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
            w = g.choice([HIGH, -HIGH, 1, -1, g.randint(-HIGH, HIGH)])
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
        peak = 0
        for i, (updates, questions) in enumerate(examples(17182026)):
            good = []
            for a, b, c, d in questions:
                parts = [
                    max(0, min(c, u) - max(a, x) + 1) * max(0, min(d, v) - max(b, y) + 1) * w
                    for x, y, u, v, w in updates
                ]
                value = sum(parts)
                if -(2**127) <= value < 2**127:
                    good.append((a, b, c, d))
                    answers.append(value)
                    cases.append((i, len(good)))
                    peak = max(peak, max(x.bit_length() for x in parts))
            rows.append(f"{len(updates)} {len(good)}")
            rows.extend(" ".join(map(str, x)) for x in updates + good)

        self.assertEqual((len(answers), peak), (69291, 191))
        out = subprocess.run(
            [dest],
            input="\n".join(rows) + "\n",
            text=True,
            capture_output=True,
            timeout=60,
            check=True,
        ).stdout.splitlines()
        self.assertEqual(len(out), len(answers))
        for label, target, pair in zip(cases, answers, out):
            upper, lower = map(int, pair.split())
            self.assertEqual(
                (upper << 64) + lower, target, f"种子 17182026，组号与查询 {label}"
            )


FLOW_DRIVER = r"""
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << LDBL_MANT_DIG << ' ' << LDBL_MAX_EXP << '\n';
    int n, cap;
    while (cin >> n >> cap) {
        MinCostFlow<long double> f(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            int w, e;
            cin >> w >> e;
            f.add_edge(i, i + 1, cap, ldexpl(w, e));
        }
        for (auto [s, t] : {pair{1LL, n + 1}, pair{n + 1, 1LL}}) {
            auto z = f.send(s, t, cap);
            assert(z && z->first == cap);
            signed e;
            long double x = frexpl(z->second, &e);
            u128 mantissa = ldexpl(abs(x), LDBL_MANT_DIG);
            cout << (x > 0) - (x < 0) << ' ' << u64(mantissa >> 64) << ' '
                 << u64(mantissa) << ' ' << e << ' ';
        }
        cout << '\n';
    }
}
"""


def rounded(n, exponent, digits):
    """把整数乘以二的幂直接舍入到最近偶数，按 frexp 的约定返回各字段。"""
    if not n:
        return 0, 0, 0, 0
    sign = -1 if n < 0 else 1
    n = abs(n)
    shift = n.bit_length() - digits
    if shift > 0:
        q, r = divmod(n, 1 << shift)
        half = 1 << (shift - 1)
        if r > half or r == half and q % 2:
            q += 1
        if q == 1 << digits:
            q >>= 1
            shift += 1
    else:
        q = n << -shift
    return sign, q >> 64, q % (1 << 64), exponent + shift + digits


class FlowTest(unittest.TestCase):
    def test_residual_paths(self):
        builder = Builder(False, 1)
        source = environment() + snippet(["graph/min_cost_flow"]) + FLOW_DRIVER
        dest = builder.dir / "exact" / "cost"
        path = dest.with_suffix(".cpp")
        write_if_changed(path, source)
        builder.compile(path, dest, independent(source, dest.name))
        digits, top = map(int, subprocess.check_output([dest], input="", text=True).split())
        self.assertTrue(53 <= digits <= 127)
        limit = min(13000, top - 180)
        weight = 1 << min(62, digits - 1)
        mx = min(HIGH, (1 << digits) - 1)
        g = Random(2026145101)
        inputs, answers = [], []
        for j in range(6500):
            seq = []
            p = g.randint(200 - limit, limit - 200)
            for _ in range(g.randint(1, 30)):
                e = g.choice([g.randint(-limit, limit), p + g.randint(-150, 150)])
                x = g.randint(-weight, weight)
                seq.append((x, e))
                if not g.randrange(3):
                    seq.append((-x, e))
            if j % 7 == 0:
                seq += [(-x, e) for x, e in seq]
                seq += [(1, p), (1, p - digits), ((-1) ** j, p - 180)]
            g.shuffle(seq)
            cap = g.choice([1, mx, g.randint(1, mx)])
            base = min(e for x, e in seq)
            value = sum(x << (e - base) for x, e in seq) * cap
            answers.append(rounded(value, base, digits) + rounded(-value, base, digits))
            inputs.append(f"{len(seq)} {cap}\n" + "".join(f"{x} {e}\n" for x, e in seq))
        rows = subprocess.run(
            [dest],
            input="".join(inputs),
            text=True,
            capture_output=True,
            timeout=60,
            check=True,
        ).stdout.splitlines()[1:]
        self.assertEqual(len(rows), len(answers))
        for j, (row, target) in enumerate(zip(rows, answers)):
            self.assertEqual(
                tuple(map(int, row.split())), target, f"种子 2026145101，第 {j} 组\n{inputs[j]}"
            )


if __name__ == "__main__":
    unittest.main()
