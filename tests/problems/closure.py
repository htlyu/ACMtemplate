from random import Random

PROGRAMS = ["graph_antichain"]


def check(run, seed):
    rng = Random(seed)
    n = rng.randrange(1, 12)
    order = list(range(n))
    rng.shuffle(order)
    edges = []
    reach = [0] * n
    p = rng.randrange(10)
    for i, x in enumerate(order):
        for y in order[i + 1 :]:
            if rng.randrange(9) < p:
                edges.append((x, y))
                if rng.randrange(4) == 0:
                    edges.append((x, y))
                reach[x] |= 1 << y
    for x in reversed(order):
        for y in order:
            if reach[x] >> y & 1:
                reach[x] |= reach[y]
    rng.shuffle(edges)
    data = f"{n} {len(edges)}\n" + "".join(f"{x + 1} {y + 1}\n" for x, y in edges)
    got = run("graph_antichain", data).split()
    assert len(got) == 3
    assert all(len(a) == n and set(a) <= {"0", "1"} for a in got[1:])

    def legal(s):
        return all(not (s >> x & 1 and reach[x] & s) for x in order)

    width = possible = 0
    for s in range(1 << n):
        if legal(s):
            if s.bit_count() > width:
                width = s.bit_count()
                possible = 0
            if s.bit_count() == width:
                possible |= s
    picked = int(got[1][::-1], 2)
    assert int(got[0]) == picked.bit_count() == width and legal(picked)
    assert int(got[2][::-1], 2) == possible
