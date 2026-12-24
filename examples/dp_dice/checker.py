"""小数据校验器，按步长递增做 BFS，检查最短性和字典序。"""

import sys
from collections import deque
from pathlib import Path


def solve(s, limit):
    n = len(s) - 1
    q = deque([0])
    path = {0: []}
    while q:
        u = q.popleft()
        if u == n:
            return path[u]
        for v in range(u + 1, min(u + limit, n) + 1):
            if s[v] == "0" and v not in path:
                path[v] = path[u] + [v - u]
                q.append(v)
    return [-1]


if __name__ == "__main__":
    n, m, board = Path(sys.argv[1]).read_text().split()
    moves = list(map(int, Path(sys.argv[2]).read_text().split()))
    if len(board) != int(n) + 1 or moves != solve(board, int(m)):
        sys.exit("走法不合法、步数非最短或字典序非最小")
