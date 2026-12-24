"""求可达关系，枚举所有反链，确认最优大小、构造方案及其并集。"""

from pathlib import Path
from sys import argv

it = iter(map(int, Path(argv[1]).read_text().split()))
n, m = next(it), next(it)
arcs = [set() for _ in range(n)]
for _ in range(m):
    u, v = next(it) - 1, next(it) - 1
    arcs[u].add(v)
for k in range(n):
    for row in arcs:
        if k in row:
            row.update(arcs[k])
width, chosen, possible = Path(argv[2]).read_text().split()
if any(len(s) != n or set(s) - {"0", "1"} for s in (chosen, possible)):
    raise SystemExit("方案格式错误")
best = 0
solutions = []
for mask in range(1 << n):
    if any(mask >> i & 1 and mask >> j & 1 for i in range(n) for j in arcs[i]):
        continue
    if mask.bit_count() > best:
        best = mask.bit_count()
        solutions.clear()
    if mask.bit_count() == best:
        solutions.append(mask)
if int(width) != best or int(chosen[::-1], 2) not in solutions:
    raise SystemExit("反链不是最大反链")
union = 0
for mask in solutions:
    union |= mask
if int(possible[::-1], 2) != union:
    raise SystemExit("可行点集不正确")
