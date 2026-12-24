"""任意合法构造均可，输入与选手输出读取自不同文件。"""

import sys
from pathlib import Path

n, m = map(int, Path(sys.argv[1]).read_text().split())
a = list(map(int, Path(sys.argv[2]).read_text().split()))
if n <= 0 or m < n:
    valid = a == [-1]
else:
    valid = len(a) == n and all(x > 0 for x in a) and sum(a) == m
if not valid:
    sys.exit("数量、正性、总和或无解标记有误")
