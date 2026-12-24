from random import Random

PROGRAMS = ["data_structure_subarray_minimum"]


def check(run, seed):
    g = Random(seed)
    n, q = g.randint(1, 38), g.randint(1, 45)
    a = [g.choice([-(2**63), 2**63 - 1, -1, 0, 1, g.randint(-10, 10)]) for _ in range(n)]
    if g.randrange(5) == 0:
        a.sort(reverse=g.randrange(2) == 1)
    rows, ans = [f"{n} {q}", " ".join(map(str, a))], []
    for _ in range(q):
        l = g.randint(1, n)
        r = g.randint(l, n)
        rows.append(f"{l} {r}")
        ans.append(str(sum(min(a[i:j]) for i in range(l - 1, r) for j in range(i + 1, r + 1))))
    run(PROGRAMS[0], "\n".join(rows) + "\n", "\n".join(ans) + "\n")
