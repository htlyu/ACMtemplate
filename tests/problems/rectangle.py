from random import Random

PROGRAMS = ["data_structure_unique"]


def check(run, seed):
    rng = Random(seed)
    n = rng.randint(1, 85)
    kind = rng.randrange(6)
    if kind == 0:
        a = [rng.randint(1, n) for _ in range(n)]
    elif kind == 1:
        a = [rng.randint(-5, 5) for _ in range(n)]
    elif kind == 2:
        a = [rng.choice([-(2**63), 2**63 - 1, -1, 0]) for _ in range(n)]
    elif kind == 3:
        a = [(n + 1) * rng.randint(1, n) for _ in range(n)]
    elif kind == 4:
        a = [rng.randrange(-(2**63), 2**63) for _ in range(n)]
    else:
        d = rng.randint(1, max(1, n // 2))
        a = [i % d for i in range(n)]
    expected = 0
    for i in range(n):
        count = {}
        for x in a[i:]:
            count[x] = count.get(x, 0) + 1
            expected += 1 in count.values()
    run(PROGRAMS[0], str(n) + "\n" + " ".join(map(str, a)) + "\n", str(expected) + "\n")
