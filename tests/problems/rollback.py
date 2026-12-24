"""枚举两端点，按路径颜色集合计数。"""

from random import Random

PROGRAMS = ["data_structure_color_paths"]


def check(run, seed):
    g = Random(seed)
    n = g.randint(1, 42)
    color = [g.randrange(n) for _ in range(n)]
    if seed % 9 == 0:
        color = [seed % n] * n
    if seed % 9 == 1:
        color = g.sample(range(n), n)
    adj = [[] for _ in color]
    edges = []
    for i in range(1, n):
        j = g.randrange(i)
        adj[i].append(j)
        adj[j].append(i)
        edges.append(f"{i + 1} {j + 1}")
    g.shuffle(edges)
    ans = [0] * n
    for x in range(n):
        stack = [(x, -1, set())]
        for u, p, seen in stack:
            colors = seen | {color[u]}
            if u >= x:
                for c in colors:
                    ans[c] += 1
            stack.extend((v, u, colors) for v in adj[u] if v != p)
    text = [str(n), " ".join(str(c + 1) for c in color), *edges]
    run(PROGRAMS[0], "\n".join(text) + "\n", " ".join(map(str, ans)))
