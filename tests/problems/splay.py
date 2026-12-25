from random import Random

PROGRAMS = ["data_structure_reverse"]


def check(run, seed):
    rng = Random(seed)
    n = rng.randint(1, 95)
    q = rng.randint(0, 135)
    a = list(range(1, n + 1))
    lines = [f"{n} {q}"]
    for i in range(q):
        l = rng.randint(1, n)
        r = rng.randint(l, n)
        if i % 9 == 0:
            l, r = 1, n
        lines.append(f"{l} {r}")
        a[l - 1 : r] = reversed(a[l - 1 : r])
    run(PROGRAMS[0], "\n".join(lines) + "\n", " ".join(map(str, a)))
