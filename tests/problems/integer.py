"""用 Python 任意精度整数核对正整数解计数及无正解时的两个单独极值。"""

from math import gcd
from random import Random


PROGRAMS = ["math_diophantine"]


def check(run, seed):
    rng = Random(seed)
    lo = -(1 << 63)
    hi = (1 << 63) - 1
    edge = [1, 2, 3, 6, 1 << 32, hi // 3, hi - 1, hi]
    eq = [(1, 1, hi), (hi, 1, lo), (hi, hi - 1, lo), (6, 6, 0), (4, 6, 1)]
    for _ in range(10):
        eq.append((rng.randint(1, 24), rng.randint(1, 24), rng.randint(-42, 640)))
    for _ in range(7):
        a = rng.choice(edge + [rng.randint(1, hi)])
        b = rng.choice(edge + [rng.randint(1, hi)])
        c = rng.choice([lo, hi, 0, -1, rng.randint(lo, hi)])
        eq.append((a, b, c))
    out = []
    for a, b, c in eq:
        d = gcd(a, b)
        if c % d:
            out.append("-1")
            continue
        if max(a, b, abs(c)) <= 640:
            x = next(i for i in range(1, b + 1) if (c - i * a) % b == 0)
            y = next(i for i in range(1, a + 1) if (c - i * b) % a == 0)
            points = [
                (i, (c - i * a) // b)
                for i in range(1, c // a + 1)
                if c > i * a and (c - i * a) % b == 0
            ]
            row = [len(points), x, y, points[-1][0], points[0][1]] if points else [x, y]
        else:
            u, v = a // d, b // d
            x = (c // d * pow(u, -1, v) - 1) % v + 1
            y = (c // d * pow(v, -1, u) - 1) % u + 1
            r = c - a * x - b * y
            row = (
                [x, y]
                if r < 0
                else [r // (u * b) + 1, x, y, (c - b * y) // a, (c - a * x) // b]
            )
        out.append(" ".join(map(str, row)))
    src = [str(len(eq))] + [" ".join(map(str, row)) for row in eq]
    run(PROGRAMS[0], "\n".join(src) + "\n", "\n".join(out))
