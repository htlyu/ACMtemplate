from random import Random

PROGRAMS = ["string_documents", "string_positions"]


def check(run, seed):
    g = Random(seed)
    alphabet = "abcde"[: g.randint(1, 5)]

    def word():
        return "".join(g.choices(alphabet, k=g.randint(1, 24)))

    def interval(n):
        i, j = sorted((g.randint(1, n), g.randint(1, n)))
        return i, j

    s = word()
    docs = []
    for _ in range(g.randint(1, 11)):
        docs.append(g.choice(docs) if docs and g.randrange(4) == 0 else word())
    rows = [s, str(len(docs)), *docs]
    q = g.randint(1, 36)
    rows.append(str(q))
    expected = []
    for _ in range(q):
        l, r = interval(len(docs))
        i, j = interval(len(s))
        rows.append(f"{l} {r} {i} {j}")
        p = s[i - 1 : j]
        vals = [sum(w.startswith(p, k) for k in range(len(w))) for w in docs[l - 1 : r]]
        best = max(vals)
        expected.append(f"{l + vals.index(best)} {best}")
    run(PROGRAMS[0], "\n".join(rows) + "\n", "\n".join(expected) + "\n")

    rows = [f"{len(s)} {q}", s]
    expected = []
    for _ in range(q):
        a, b = interval(len(s))
        c, d = interval(len(s))
        rows.append(f"{a} {b} {c} {d}")
        pattern = s[c - 1 : d]
        expected.append(
            str(max(k for k in range(len(pattern) + 1) if pattern[:k] in s[a - 1 : b]))
        )
    run(PROGRAMS[1], "\n".join(rows) + "\n", "\n".join(expected) + "\n")
