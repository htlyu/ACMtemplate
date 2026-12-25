from random import Random

PROGRAMS = ["string_pal_suffix", "string_double"]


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
