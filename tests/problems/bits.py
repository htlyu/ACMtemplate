"""枚举低位掩码求极小极大值，逐项扫描动态多重集合。"""

from random import Random

PROGRAMS = ["string_minimax", "string_xor"]


def check(run, seed):
    g = Random(seed)
    a = [g.randrange(256) for _ in range(g.randrange(35))]
    prefix = g.getrandbits(56) << 8
    # 共同的高 56 位必须全部消掉。
    want = min(max((x ^ m for x in a), default=0) for m in range(256))
    run(PROGRAMS[0], str(len(a)) + "\n" + " ".join(str(x | prefix) for x in a) + "\n", want)

    a = []
    s = ["100"]
    ans = []
    for _ in range(100):
        op = g.choice("++--??")
        x = g.choice([0, 1, (1 << 64) - 1, 1 << 63, g.getrandbits(64)])
        if op == "-" and a and g.randrange(2):
            x = g.choice(a)
        s.append(f"{op} {x}")
        if op == "+":
            a.append(x)
        elif op == "-":
            if x in a:
                a.remove(x)
        else:
            ans.append(max((x ^ v for v in a), default=-1))
    run(PROGRAMS[1], "\n".join(s) + "\n", " ".join(map(str, ans)))
