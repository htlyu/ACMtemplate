from decimal import Decimal, localcontext
from random import Random

PROGRAMS = ["misc_fractional", "misc_subset"]


def check(run, seed):
    rng = Random(seed)
    high = 2**63 - 1
    low = -high - 1

    def number():
        return rng.choice([high, low, 0, 1, -1, rng.randint(-50, 50), rng.randint(low, high)])

    n = rng.randint(1, 10)
    length = number()
    x = [0] + [number() for _ in range(n)]
    b = [0] + [rng.choice([1, 2, high, rng.randint(1, 1000)]) for _ in range(n)]
    src = f"{n} {length}\n" + "".join(f"{x[i]} {b[i]}\n" for i in range(1, n + 1))

    with localcontext() as ctx:
        ctx.prec = 60
        cost = [[Decimal(abs(x[i] - x[j] - length)).sqrt() for j in range(i)] for i in range(n + 1)]

    def score(path):
        last = gain = 0
        total = Decimal(0)
        for i in path:
            assert last < i <= n
            total += cost[i][last]
            gain += b[i]
            last = i
        assert last == n
        return total / gain

    best = min(
        score([i + 1 for i in range(n - 1) if (mask >> i) & 1] + [n])
        for mask in range(1 << (n - 1))
    )
    got = score(map(int, run("misc_fractional", src).split()))
    assert abs(best - got) <= best * Decimal("2e-13"), (src, best, got)

    n = rng.randint(0, 15)
    cap = number()
    values = [number() for _ in range(n)]
    sums = [0]
    for v in values:
        sums += [s + v for s in sums]
    src = f"{n} {cap}\n" + " ".join(map(str, values)) + "\n"
    run("misc_subset", src, str(sum(s <= cap for s in sums)))
