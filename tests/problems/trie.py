"""逐模式逐位置匹配，允许重复模式与负权。"""

import random

PROGRAMS = ["string_patterns", "string_dynamic_aho"]


def check(run, seed):
    def go(i, rows):
        return list(map(int, run(PROGRAMS[i], "\n".join(rows) + "\n").split()))

    g = random.Random(seed)

    def word(n=5):
        return "".join(g.choices("abc", k=g.randint(1, n)))

    n = g.randint(1, 16)
    p = [word() for _ in range(n)]
    text = word(40)
    assert go(0, [str(n), *p, text]) == [sum(s in text for s in p)], seed
    lines = []
    w = {}
    a = []
    for i in range(80):
        j = g.randint(1, 3)
        if j == 3:
            s = word(22)
            a.append(
                sum(v * sum(s.startswith(x, k) for k in range(len(s))) for x, v in w.items())
            )
        else:
            s = g.choice(p)
            w[s] = w.get(s, 0) + (1 if j == 1 else -1)
        lines.append(str(j) + " " + s)
    assert go(1, [str(len(lines)), *lines]) == a, seed
