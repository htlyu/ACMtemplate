"""用 Python 整数穷举在线点积。"""

from random import Random

PROGRAMS = ["data_structure_dot"]


def check(run, seed):
    M = (1 << 63) - 1

    def verify(a):
        inp = str(len(a)) + "\n" + "".join(" ".join(map(str, r)) + "\n" for r in a)
        out = run("data_structure_dot", inp)
        want = [
            max(u * x + v * y for x, y, _, _ in a[: i + 1]) for i, (_, _, u, v) in enumerate(a)
        ]
        assert list(map(int, out.split())) == want, (a, out, want)

    g = Random(seed)

    def coord():
        return g.choice([-M - 1, M, -M, 1, 0, -1, g.randrange(-M, M + 1)])

    rows = []
    for _ in range(g.randint(1, 100)):
        x, y, u, v = [coord() for _ in range(4)]
        if u == v == -M - 1:
            v += 1
        rows.append((x, y, u, v))
    verify(rows)
