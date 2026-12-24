from random import Random

PROGRAMS = ["string_bitset", "string_shortest", "string_borders", "string_partitions"]


def check(run, seed):
    g = Random(seed)
    letters = "abcxyz"[: g.randint(1, 6)]
    n = g.choice([1, 63, 64, 65, 127, 128, 129, g.randint(1, 310)])

    def word(k):
        return "".join(g.choices(letters, k=k))

    s = word(n)

    def pattern():
        if g.randrange(3) == 0:
            return word(g.randint(1, 66))
        i = g.randrange(n)
        return s[i : i + g.randint(1, n)]

    q = g.randint(4, 48)
    rows = [s, str(q)]
    expected = []
    for _ in range(q):
        if g.randrange(4) == 0:
            i = g.randrange(n)
            c = g.choice(letters)
            s = s[:i] + c + s[i + 1 :]
            rows.append(f"1 {i + 1} {c}")
        else:
            p = pattern()
            l, r = sorted([g.randrange(n), g.randrange(n)])
            rows.append(f"2 {l + 1} {r + 1} {p}")
            expected.append(str(sum(s.startswith(p, i) for i in range(l, r + 2 - len(p)))))
    run(PROGRAMS[0], "\n".join(rows) + "\n", "\n".join(expected))
    rows = [s, str(q)]
    expected = []
    for _ in range(q):
        p = pattern()
        pos = [i for i in range(n) if s.startswith(p, i)]
        k = g.randint(1, min(150, len(pos) + 3))
        rows.append(f"{k} {p}")
        expected.append(
            str(
                min(
                    (pos[i + k - 1] + len(p) - pos[i] for i in range(len(pos) - k + 1)),
                    default=-1,
                )
            )
        )
    run(PROGRAMS[1], "\n".join(rows) + "\n", "\n".join(expected))
    n = g.randint(1, 50)
    rows = [str(n)]
    expected = []
    ans = 0
    a = []
    wt = []
    for i in range(n):
        x = g.randrange(min(len(letters), n))
        y = g.randint(-30, 30)
        w = g.choice([-(1 << 63), (1 << 63) - 1, g.randint(-20, 20)])
        rows.append(f"{(x - ans) % n} {y} {w}")
        a.append(x)
        wt.append(w)
        ans += y * sum(wt[j] for j in range(i + 1) if a[j:] == a[: i + 1 - j])
        expected.append(str(ans))
    run(PROGRAMS[2], "\n".join(rows) + "\n", "\n".join(expected))
    s = word(g.randint(1, 100))
    t = []
    l, r = 0, len(s) - 1
    while l <= r:
        t.append(s[l])
        if l < r:
            t.append(s[r])
        l += 1
        r -= 1
    f = [1]
    for i in range(1, len(t) + 1):
        f.append(sum(f[j] for j in range(i - 2, -1, -2) if t[j:i] == t[j:i][::-1]) % 1000000007)
    run(PROGRAMS[3], s + "\n", str(f[-1]))
