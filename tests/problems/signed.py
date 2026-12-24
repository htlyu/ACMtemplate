"""小范围枚举所有可达和。"""

from random import Random

PROGRAMS = ["graph_residues"]


def check(run, seed):
    r = Random(seed)
    a = [r.randint(0, 100) for _ in range(r.randint(0, 14))]
    l = r.randint(-40, 400)
    u = r.randint(-40, 800)
    reach = {0}
    for x in range(max(0, u + 1)):
        if any(x - y in reach for y in a):
            reach.add(x)
    run(
        "graph_residues",
        f"{len(a)} {l} {u}\n" + " ".join(map(str, a)) + "\n",
        sum(l <= x <= u for x in reach),
    )
