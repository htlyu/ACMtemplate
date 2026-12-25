from random import Random

PROGRAMS = ["misc_subset"]


def check(run, seed):
    rng = Random(seed)
    high = 10**9
    low = -high - 1

    def number():
        return rng.choice([high, low, 0, 1, -1, rng.randint(-50, 50), rng.randint(low, high)])

    n = rng.randint(0, 15)
    cap = number()
    values = [number() for _ in range(n)]
    sums = [0]
    for v in values:
        sums += [s + v for s in sums]
    src = f"{n} {cap}\n" + " ".join(map(str, values)) + "\n"
    run("misc_subset", src, str(sum(s <= cap for s in sums)))
