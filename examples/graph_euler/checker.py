"""按度数和连通性判定可行性，再核对实际边序与方向。"""

from pathlib import Path
from sys import argv

it = iter(map(int, Path(argv[1]).read_text().split()))
kind, n, m = next(it), next(it), next(it)
edges = [(next(it), next(it)) for _ in range(m)]
graph = [set() for _ in range(n + 1)]
degree = [0] * (n + 1)
for u, v in edges:
    graph[u].add(v)
    graph[v].add(u)
    degree[u] += 1
    degree[v] += 1 if kind == 1 else -1
vertices = {u for edge in edges for u in edge}
seen = set()
stack = [edges[0][0]] if m else []
while stack:
    u = stack.pop()
    if u not in seen:
        seen.add(u)
        stack.extend(graph[u])
possible = seen == vertices and all(x % 2 == 0 if kind == 1 else x == 0 for x in degree)
answer, *tokens = Path(argv[2]).read_text().split()
if not possible:
    if answer != "NO" or tokens:
        raise SystemExit("无解应输出 NO")
else:
    order = list(map(int, tokens))
    if answer != "YES" or sorted(map(abs, order)) != list(range(1, m + 1)):
        raise SystemExit("有解时应恰好经过每条边一次")
    if kind == 2 and any(i < 0 for i in order):
        raise SystemExit("有向边不能逆行")
    walk = [edges[i - 1] if i > 0 else edges[-i - 1][::-1] for i in order]
    if any(walk[i - 1][1] != walk[i][0] for i in range(m)):
        raise SystemExit("边序未构成连续回路")
