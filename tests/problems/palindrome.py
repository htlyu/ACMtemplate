from random import Random

PROGRAMS = ["string_pal_suffix", "string_double", "string_score"]


def check(run, seed):
    g = Random(seed)
    letters = "abcdz"[: g.randint(1, 5)]

    def word(n):
        return "".join(g.choices(letters, k=g.randint(1, n)))

    s = word(37)
    if g.randrange(4) == 0:
        s += s[::-1]
        s *= 2

    def pals(s):
        return [s[i:] for i in range(len(s)) if s[i:] == s[i:][::-1]]

    suffixes = []
    best = 0
    for j in range(1, len(s) + 1):
        a = pals(s[:j])
        suffixes.append(str(len(a)))
        for p in a:
            if len(p) % 4 == 0 and p[: len(p) // 2] == p[len(p) // 2 :]:
                best = max(best, len(p))
    run(PROGRAMS[0], s + "\n", " ".join(suffixes))
    run(PROGRAMS[1], f"{len(s)}\n{s}\n", str(best))

    s = word(15)
    L = g.choice((0, 1, 2, 26, 127, g.randrange(300)))
    q = g.randint(1, 27)
    m = g.choice((1, 12, 97, 1_000_000_007, 2**63 - 1, g.randint(1, 2**63 - 1)))
    rows = [f"{L} {q} {m} {s}"]

    def total(s):
        return str(
            sum(
                (L - len(p) + 1) * pow(26, L - len(p), m)
                for j in range(1, len(s) + 1)
                for p in pals(s[:j])
                if len(p) <= L
            )
            % m
        )

    expected = [total(s)]
    for _ in range(q):
        if g.randrange(2):
            s = s[:-1]
            rows.append("2")
        else:
            t = word(4)
            s += t
            rows.append("1 " + t)
        expected.append(total(s))
    run(PROGRAMS[2], "\n".join(rows) + "\n", "\n".join(expected))
