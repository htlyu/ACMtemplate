"""子集状态判断欧拉轨迹，多解按边、编号与字符串拼接校验。"""

from random import Random
from collections import Counter
from itertools import permutations

PROGRAMS = ["graph_euler", "graph_neighbors", "graph_necklace", "graph_cyclic_words"]


def check(run, seed):
    def verify(stem, src, oracle):
        assert oracle(run(stem, src).split())

    def possible(e, directed, closed):
        if not e:
            return True
        m = len(e)
        starts = (
            [x for edge in e[:1] for x in edge] if closed else {x for edge in e for x in edge}
        )
        for s in starts:
            dp = [set() for _ in range(1 << m)]
            dp[0].add(s)
            for state in range(1 << m):
                if not dp[state]:
                    continue
                for i, (x, y) in enumerate(e):
                    if (state >> i) & 1:
                        continue
                    if x in dp[state]:
                        dp[state | 1 << i].add(y)
                    if not directed and y in dp[state]:
                        dp[state | 1 << i].add(x)
            if (s in dp[-1]) if closed else dp[-1]:
                return True
        return False

    def euler(r):
        n = r.randint(1, 6)
        m = r.randint(0, 8)
        directed = r.choice([True, False])
        if r.randrange(2):
            order = [r.randint(1, n) for _ in range(m)]
            e = [(order[i - 1], x) for i, x in enumerate(order)]
            r.shuffle(e)
        else:
            e = [(r.randint(1, n), r.randint(1, n)) for _ in range(m)]
        src = f"{1 + directed} {n} {m}\n" + "".join(f"{x} {y}\n" for x, y in e)
        feasible = possible(e, directed, True)

        def oracle(tok):
            if tok == ["NO"]:
                return not feasible
            if not feasible or not tok or tok[0] != "YES":
                return False
            ids = list(map(int, tok[1:]))
            if sorted(map(abs, ids)) != list(range(1, m + 1)):
                return False
            if directed and any(i < 0 for i in ids):
                return False
            arcs = [e[i - 1] if i > 0 else e[-i - 1][::-1] for i in ids]
            return all(arcs[i - 1][1] == x for i, (x, y) in enumerate(arcs))

        verify("graph_euler", src, oracle)

    def neighbors(r):
        n = r.randint(1, 8)
        e = [(r.randint(1, 6), r.randint(1, 6)) for _ in range(n - 1)]
        if r.randrange(4):
            e = [tuple(sorted(z)) for z in e]
        src = (
            f"{n}\n"
            + " ".join(str(z[0]) for z in e)
            + "\n"
            + " ".join(str(z[1]) for z in e)
            + "\n"
        )
        feasible = all(x <= y for x, y in e) and possible(e, False, False)

        def oracle(tok):
            if tok == ["-1"]:
                return not feasible
            a = list(map(int, tok))
            return (
                feasible
                and len(a) == n
                and Counter(tuple(sorted((x, y))) for x, y in zip(a, a[1:])) == Counter(e)
            )

        verify("graph_neighbors", src, oracle)

    def necklace(r):
        n = r.randint(1, 5)
        m = r.choice([1, 3, 6, 20])
        a = [r.randrange(1 << m) for _ in range(2 * n)]
        src = f"{n}\n" + "".join(f"{a[i]} {a[i + 1]}\n" for i in range(0, len(a), 2))

        def score(seq):
            v = 0
            for i in range(n):
                v |= a[seq[2 * i - 1]] ^ a[seq[2 * i]]
            return (v & -v).bit_length() - 1 if v else 20

        opt = 0
        # Rotate and reverse any optimum to make its first oriented bead (0,1).
        for p in permutations(range(1, n)):
            for mask in range(1 << (n - 1)):
                seq = [0, 1]
                for i, x in enumerate(p):
                    f = 2 * x + ((mask >> i) & 1)
                    seq.extend((f, f ^ 1))
                opt = max(opt, score(seq))

        def oracle(tok):
            k, *b = map(int, tok)
            seq = [x - 1 for x in b]
            return (
                k == opt
                and sorted(seq) == list(range(2 * n))
                and all((seq[2 * i] ^ 1) == seq[2 * i + 1] for i in range(n))
                and score(seq) == opt
            )

        verify("graph_necklace", src, oracle)

    def cyclic(r):
        n = r.randint(1, 6)
        m = r.randint(1, 5)
        word = lambda: "".join(r.choice("abc") for _ in range(m))
        a = [word() for _ in range(n)]
        if r.randrange(2):
            s = "".join(r.sample(a, n))
            t = r.randrange(n * m)
            s = s[t:] + s[:t]
            b = [s[i : i + m] for i in range(0, n * m, m)]
            r.shuffle(b)
        else:
            b = [word() for _ in range(n)]
        src = f"{n} {m}\n" + "\n".join(a + b) + "\n"

        def feasible():
            bag = Counter(b)
            for p in permutations(a[1:]):
                s = (a[0] + "".join(p)) * 2
                for k in range(m):
                    if Counter(s[i : i + m] for i in range(k, n * m, m)) == bag:
                        return True
            return False

        def oracle(tok):
            if tok == ["-1"]:
                return not feasible()
            ids = [int(x) - 1 for x in tok]
            if sorted(ids[:n]) != list(range(n)) or sorted(ids[n:]) != list(range(n)):
                return False
            s = "".join(a[i] for i in ids[:n])
            t = "".join(b[i] for i in ids[n:])
            return t in s + s

        verify("graph_cyclic_words", src, oracle)

    r = Random(seed)
    euler(r)
    neighbors(r)
    necklace(r)
    cyclic(r)
