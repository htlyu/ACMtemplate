"""枚举选择集合，验证可行性、最优值和返回方案。"""

from random import Random
from math import gcd
from itertools import combinations, product

PROGRAMS = [
    "graph_coprime_cards",
    "graph_group_sat",
    "graph_spaced_cover",
    "graph_colored_matching",
]


def check(run, seed):
    def read(stem, src):
        return run("graph_" + stem, src).split()

    def lines(data):
        return "".join(" ".join(map(str, t)) + "\n" for t in data)

    def test_cards(r):
        n = r.randint(1, 8)
        cards = [(r.randint(1, 80), r.randint(1, 80)) for _ in range(n)]
        source = str(n) + "\n" + lines(cards)
        ok = any(
            all(gcd(a, b) == 1 for a, b in combinations(lst, 2)) for lst in product(*cards)
        )
        assert read("coprime_cards", source) == ["Yes" if ok else "No"], source

    def test_group(r):
        n = r.randint(1, 9)
        edges = [(r.randint(1, n), r.randint(1, n)) for _ in range(r.randint(0, 12))]
        groups = [
            [r.randint(1, n) for _ in range(r.randint(0, 12))] for _ in range(r.randint(0, 6))
        ]
        source = (
            f"{n} {len(edges)} {len(groups)}\n"
            + lines(edges)
            + lines([[len(g), *g] for g in groups])
        )
        ok = any(
            all(x in picked or y in picked for x, y in edges)
            and all(sum(x in picked for x in group) <= 1 for group in groups)
            for mask in range(1 << n)
            for picked in ({i + 1 for i in range(n) if mask >> i & 1},)
        )
        assert read("group_sat", source) == ["TAK" if ok else "NIE"], source

    def test_spaced(r):
        n = r.randint(1, 10)
        edges = [(r.randint(1, n), r.randint(1, n)) for _ in range(r.randint(0, 16))]
        source = f"{n} {len(edges)}\n" + lines(edges)

        def score(mask):
            picked = [i + 1 for i in range(n) if mask >> i & 1]
            if not all(x in picked or y in picked for x, y in edges):
                return -1
            return min((b - a for a, b in zip(picked, picked[1:])), default=n)

        best = max(map(score, range(1 << n)))
        assert read("spaced_cover", source) == [str(best)], source

    def test_colored(r):
        n = r.randint(2, 9)
        m = r.randint(0, 10)
        edges = [
            (
                *r.sample(range(n), 2),
                r.randint(0, max(1, n // 2 + 1)),
                r.choice([0, r.randint(1, 14), 2**63 - 1]),
            )
            for _ in range(m)
        ]
        source = f"{n} {m}\n" + lines((a + 1, b + 1, c, w) for a, b, c, w in edges)

        def score(mask):
            got = 0
            occupied = [set() for _ in range(n)]
            for i, (u, v, c, w) in enumerate(edges):
                if mask >> i & 1:
                    c = -1
                    got = max(got, w)
                if c in occupied[u] or c in occupied[v]:
                    return None
                occupied[u].add(c)
                occupied[v].add(c)
            return got

        best = min(
            (val for mask in range(1 << m) if (val := score(mask)) is not None), default=None
        )
        got = read("colored_matching", source)
        if best is None:
            assert got == ["No"], (source, best, got)
            return
        assert got[0] == "Yes", (source, best, got)
        val, k, *lst = map(int, got[1:])
        assert all(1 <= i <= m for i in lst) and len(set(lst)) == len(lst) == k, (source, got)
        assert score(sum(1 << (i - 1) for i in lst)) == val == best, (source, best, got)

    for fn in (test_cards, test_group, test_spaced, test_colored):
        fn(Random(seed))
