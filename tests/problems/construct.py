"""按正性、长度和精确总和检查构造题。"""

from random import Random

PROGRAMS = ["misc_construct"]


def check(run, seed):
    g = Random(seed)
    n = g.randint(-2, 120)
    m = g.choice([n - 1, n, n + 1, 2**63 - 1, g.randint(-20, 10000)])
    a = list(map(int, run(PROGRAMS[0], f"{n} {m}\n").split()))
    if n <= 0 or m < n:
        assert a == [-1]
    else:
        assert len(a) == n and min(a) > 0 and sum(a) == m
