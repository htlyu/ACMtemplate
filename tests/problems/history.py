from random import Random

PROGRAMS = ["data_structure_historical_max"]


def check(run, seed):
    rng = Random(seed)
    m = 10**9
    values = [-m - 1, -m, -1, 0, 1, m - 1, m]

    def val():
        return rng.choice(values) if rng.randrange(3) else rng.randint(-m, m)

    n, q = rng.randint(1, 55), 100
    a = [val() for _ in range(n)]
    high = a[:]
    lines = [str(n), " ".join(map(str, a)), str(q)]
    out = []
    for step in range(q):
        l = rng.randrange(n)
        r = rng.randint(l + 1, n)
        if rng.randrange(3) == 0:
            l, r = 0, n
        op = rng.choice("PPCCAQAQ" if step < q - 2 else "AQ")
        line = f"{op} {l + 1} {r}"
        if op in "PC":
            d = val()
            if op == "P":
                d = max(-m - 1 - min(a[l:r]), min(d, m - max(a[l:r])))
            for i in range(l, r):
                a[i] = a[i] + d if op == "P" else d
                high[i] = max(high[i], a[i])
            line += f" {d}"
        else:
            out.append(str(max((high if op == "A" else a)[l:r])))
        lines.append(line)
    run(PROGRAMS[0], "\n".join(lines) + "\n", "\n".join(out))
