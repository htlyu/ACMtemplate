"""每次独立拼接后缀，枚举每个新前缀的所有真边界。"""

from random import Random

PROGRAMS = ["string_prefix"]


def check(run, seed):
    g = Random(seed)
    letters = g.choice(["a", "ab", "xyz", "abcde"])

    def word(n):
        return "".join(g.choices(letters, k=g.randint(1, n)))

    s = word(30)
    q = [word(11) for _ in range(14)]
    answers = []
    for t in q:
        u = s
        for c in t:
            u += c
            answers.append(next(k for k in range(len(u) - 1, -1, -1) if u.endswith(u[:k])))
    run(PROGRAMS[0], f"{s} {len(q)}\n" + "\n".join(q) + "\n", " ".join(map(str, answers)))
