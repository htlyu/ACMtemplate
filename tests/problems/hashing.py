from random import Random

PROGRAMS = ["tree_best_root", "tree_extra_leaf"]


def check(run, seed):
    g = Random(seed)
    n = g.randint(1, 23)

    def tree(k):
        p = list(range(1, k + 1))
        g.shuffle(p)
        return [(p[i], p[g.randrange(i)]) for i in range(1, k)]

    def edges(e):
        return "".join(f"{u} {v}\n" for u, v in e)

    def graph(e):
        t = [[] for _ in range(len(e) + 2)]
        for u, v in e:
            t[u].append(v)
            t[v].append(u)
        return t

    def shape(t, u, p, bag):
        s = "(" + "".join(sorted(shape(t, v, u, bag) for v in t[u] if v != p)) + ")"
        bag.add(s)
        return s

    a = tree(n)
    t = graph(a)
    scores = []
    all_roots = set()
    for u in range(1, n + 1):
        used = set()
        all_roots.add(shape(t, u, 0, used))
        scores.append(len(used))
    run(PROGRAMS[0], str(n) + "\n" + edges(a), str(scores.index(max(scores)) + 1))
    if g.randrange(3):
        p = list(range(n + 2))
        g.shuffle(p)
        k = p.index(0)
        p[0], p[k] = p[k], p[0]
        b = [(p[u], p[v]) for u, v in a + [(n + 1, g.randint(1, n))]]
        g.shuffle(b)
    else:
        b = tree(n + 1)
    t = graph(b)
    ans = -1
    for u in range(1, n + 2):
        if len(t[u]) == 1 and shape(t, t[u][0], u, set()) in all_roots:
            ans = u
            break
    run(PROGRAMS[1], str(n) + "\n" + edges(a) + edges(b), str(ans))
