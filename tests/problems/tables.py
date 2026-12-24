from bisect import bisect_left, bisect_right, insort
from random import Random

PROGRAMS = ["misc_ordered"]


def check(run, seed):
    rng = Random(seed)
    lim = 1 << 63
    letters = [-lim, lim - 1, -1, 0, 1] + [rng.randint(-lim, lim - 1) for _ in range(23)]
    n = rng.randint(1, 400)
    a, lines, expected = [], [str(n)], []
    for _ in range(n):
        op = rng.choice([1, 1, 1, 2, 3, 4, 5, 6])
        x = rng.choice(letters)
        if op == 4 and rng.randrange(3):
            x = rng.randint(-1, len(a) + 1)
        lines.append(f"{op} {x}")
        if op == 1:
            insort(a, x)
        elif op == 2:
            if x in a:
                a.remove(x)
        elif op == 3:
            expected.append(bisect_left(a, x) + 1)
        elif op == 4:
            expected.append(a[x - 1] if 1 <= x <= len(a) else None)
        elif op == 5:
            i = bisect_left(a, x)
            expected.append(a[i - 1] if i else None)
        else:
            i = bisect_right(a, x)
            expected.append(a[i] if i < len(a) else None)
    run("misc_ordered", "\n".join(lines) + "\n", " ".join(map(str, expected)))
