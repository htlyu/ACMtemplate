from functools import lru_cache
from random import Random

PROGRAMS = ["graph_grid_game"]


def check(run, seed):
    rng = Random(seed)
    n = rng.randint(1, 4)
    m = rng.randint(1, 4)
    count = rng.randint(0, min(13, n * m))
    cells = sorted(rng.sample(range(n * m), count))
    opened = set(cells)
    grid = ["".join("." if i * m + j in opened else "#" for j in range(m)) for i in range(n)]
    adj = [
        [j for j, y in enumerate(cells) if abs(x // m - y // m) + abs(x % m - y % m) == 1]
        for x in cells
    ]

    @lru_cache(None)
    def win(u, seen):
        return any(not win(v, seen | (1 << v)) for v in adj[u] if not (seen >> v) & 1)

    starts = [f"{x // m + 1} {x % m + 1}" for i, x in enumerate(cells) if not win(i, 1 << i)]
    data = f"{n} {m}\n" + "\n".join(grid) + "\n"
    expected = "WIN\n" + "\n".join(starts) if starts else "LOSE"
    run("graph_grid_game", data, expected + "\n")
