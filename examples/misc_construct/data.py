"""接受一个种子参数，覆盖有解和无解。"""

import random
import sys

rng = random.Random(int(sys.argv[1]))
n = rng.randint(1, 20)
print(n, rng.randint(0, 3 * n))
