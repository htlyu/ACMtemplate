"""枚举关系赋值，直接拼队列，按已知异或边搜索端点关系。"""

from itertools import product
from random import Random

PROGRAMS = [
    "data_structure_dictionary",
    "data_structure_food_chain",
    "data_structure_queue",
    "data_structure_xor",
]


def check(run, seed):
    g = Random(seed)
    n = g.randint(1, 6)
    words = list("abcdef"[:n])
    solutions = list(product(range(2), repeat=n))
    lines = [f"{n} 30 {n * n}", " ".join(words)]
    results = []
    for _ in range(30):
        a, b, k = g.randrange(n), g.randrange(n), g.randrange(2)
        lines.append(f"{k + 1} {words[a]} {words[b]}")
        good = [x for x in solutions if (x[a] ^ x[b]) == k]
        results.append("YES" if good else "NO")
        if good:
            solutions = good
    for a in range(n):
        for b in range(n):
            lines.append(f"{words[a]} {words[b]}")
            options = {x[a] ^ x[b] for x in solutions}
            results.append(str(1 + min(options)) if len(options) == 1 else "3")
    run(PROGRAMS[0], "\n".join(lines) + "\n", " ".join(results))

    solutions = list(product(range(3), repeat=n))
    wrong = 0
    lines = [f"{n} 36"]
    for _ in range(36):
        a, b, k = g.randrange(n + 1), g.randrange(n), g.randrange(2)
        if g.randrange(2):
            a, b = b, a
        lines.append(f"{k + 1} {a + 1} {b + 1}")
        good = [x for x in solutions if max(a, b) < n and (x[a] - x[b]) % 3 == k]
        if good:
            solutions = good
        else:
            wrong += 1
    run(PROGRAMS[1], "\n".join(lines) + "\n", wrong)

    people = [1, 30000, *g.sample(range(2, 30000), 15)]
    lines = ["72"]
    rows = {x: [x] for x in people}
    results = []
    for _ in range(72):
        a, b = g.choices(people, k=2)
        x, y = rows[a], rows[b]
        if not g.randrange(3):
            lines.append(f"M {a} {b}")
            if x is not y:
                y.extend(x)
                for c in x:
                    rows[c] = y
        else:
            lines.append(f"C {a} {b}")
            results.append(max(0, abs(x.index(a) - x.index(b)) - 1) if x is y else -1)
    run(PROGRAMS[2], "\n".join(lines) + "\n", " ".join(map(str, results)))

    m = 19
    prefix = [g.getrandbits(55) for _ in range(m + 1)]
    graph = [[] for _ in prefix]
    last = 0
    results = []
    lines = ["80"]
    for _ in range(80):
        x, y = g.randint(1, m), g.randint(1, m)
        a, b = min(x, y) - 1, max(x, y)
        pos = f"{x ^ last} {y ^ last}"
        if g.randrange(2):
            z = prefix[a] ^ prefix[b]
            lines.append(f"1 {pos} {z ^ last}")
            graph[a].append((b, z))
            graph[b].append((a, z))
        else:
            lines.append(f"2 {pos}")
            seen = {a: 0}
            stack = [a]
            for u in stack:
                for v, w in graph[u]:
                    if v not in seen:
                        seen[v] = seen[u] ^ w
                        stack.append(v)
            results.append(seen.get(b, -1))
            last = seen.get(b, 1)
    run(PROGRAMS[3], "\n".join(lines) + "\n", " ".join(map(str, results)))
