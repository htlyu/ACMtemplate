"""对输出的两种排列实际拼串。小样例的无解结论用穷举确认。"""

from itertools import permutations
from pathlib import Path
from sys import argv

t = Path(argv[1]).read_text().split()
n, m = map(int, t[:2])
a, b = t[2 : 2 + n], t[2 + n :]
answer = list(map(int, Path(argv[2]).read_text().split()))


def cyclic(x, y):
    return y in (x + x)


if answer == [-1]:
    for p in permutations(a):
        for q in permutations(b):
            if cyclic("".join(p), "".join(q)):
                raise SystemExit("存在可行排列")
else:
    p, q = answer[:n], answer[n:]
    if sorted(p) != sorted(q) or sorted(p) != list(range(1, n + 1)):
        raise SystemExit("不是两个排列")
    if not cyclic("".join(a[i - 1] for i in p), "".join(b[i - 1] for i in q)):
        raise SystemExit("拼接后不满足循环同构")
