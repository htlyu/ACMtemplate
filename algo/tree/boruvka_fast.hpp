#ifndef ACM_TREE_BORUVKA_FAST
#define ACM_TREE_BORUVKA_FAST
namespace fast
{
// 求最小生成树的总权值，不连通时返回空。边是 (u,v,w)。
inline optional<int> boruvka(int n, const vector<array<int, 3>>& edges)
{
  if (ssize(edges) < n - 1) return nullopt;
  // w[i] 是第 i 块向外最轻的边权。p 从第二轮起存所在块号的负数。
  vector<int> p(n + 1, inf), w = p;
  int sum = 0;
  // k 是当前块数，每轮至少减半。
  for (int k = n; k > 1;)
  {
    // to[i] 是第 i 块最轻的边通向哪一块，inf 表示还没找到。
    // 首轮借用 p。之后借 w 的 k+1 到 2k 项，上一轮已清成 inf。
    int* to = k == n ? p.data() : w.data() + k;
    for (auto [u, v, x] : edges)
    {
      if (k < n) u = -p[u], v = -p[v];
      if (u == v) continue;
      // 边权相同时统一取后读到的，避免几块互相选成一个大环。
      if (x <= w[u]) to[u] = v, w[u] = x;
      if (x <= w[v]) to[v] = u, w[v] = x;
    }
    // 把选中的边加进答案。exchange 取出 w[i]，同时把它清成 inf。
    // 两块互选同一条边时只加一次，并让其中一块当新块的代表，
    // 它的 to 改存新块号的负数 -1、-2 等。m 减到负几，就有几个新块。
    int m = 0;
    for (int i = 1; i <= k; i++)
    {
      int v = to[i], x = exchange(w[i], inf);
      if (v == inf) return nullopt;
      if (to[v] == i) to[i] = --m;
      else sum += x;
    }
    // 只剩一个新块，已经全部连通。
    if (m == -1) break;
    // u 先顺着 to 走到代表，v 再走一遍，把沿途各块都改成新块号。
    for (int i = 1; i <= k; i++)
    {
      int u = i, v = i;
      while (to[u] > 0) u = to[u];
      while (to[v] > 0) v = exchange(to[v], to[u]);
    }
    // 把每个原点的块号换成新块号。首轮 p 就是 to，已经是新块号。
    if (k < n)
      for (int i = 1; i <= n; i++) p[i] = to[-p[i]];
    k = -m;
  }
  return sum;
}
} // namespace fast
#endif
