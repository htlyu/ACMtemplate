#ifndef ACM_GRAPH_TRIANGLES_FAST
#define ACM_GRAPH_TRIANGLES_FAST
namespace fast
{
// 数无向图里的三角形：三个点两两有边。自环和重边会被忽略。
inline int count_triangles(int n, const vector<array<int, 2>>& edges)
{
  // d 是度数，重边重复算。
  vector<int> d(n + 1);
  for (auto [u, v] : edges)
    if (u != v)
    {
      ++d[u];
      ++d[v];
    }
  // active 是有边的点数，等于总格数减去度数为 0 的格数。
  int active = ssize(d) - ranges::count(d, 0);
  // 边很密时用位图：每个点一行，第 v 位为 1 表示与 v 相邻。
  if (ssize(edges) >= active * active / 16)
  {
    // 去掉没有边的点，其余重新编号，d 改存新编号。
    int cnt = 0;
    for (int& x : d)
      if (x) x = ++cnt;

    // 每行 k 个 64 位整数，只在小编号的行里记大编号。
    int k = active / 64 + 1, ans = 0;
    vector<u64> a((active + 1) * k);
    for (auto [u, v] : edges)
      if (u != v)
      {
        u = d[u];
        v = d[v];
        if (u > v) swap(u, v);
        a[u * k + v / 64] |= 1ULL << (v % 64);
      }
    // w 里每个 1 对应 i 的一个邻居 v，w &= w - 1 去掉最低的 1。
    // i 和 v 两行按位与，剩下几个 1 就有几个三角形。
    for (int i = 1; i <= active; ++i)
      for (int j = i / 64; j < k; ++j)
        for (u64 w = a[i * k + j]; w; w &= w - 1)
        {
          int v = 64 * j + countr_zero(w);
          for (int b = j; b < k; ++b) ans += popcount(a[i * k + b] & a[v * k + b]);
        }
    return ans;
  }
  // 边较稀时，每条边改成从度数小的点指向度数大的点，同度比编号。
  // a 连续存放所有点的出边，点 u 的一段从 p[u] 到 p[u+1] 之前。
  vector<int> p(n + 2);
  // first 返回一条边里当起点的那个端点。
  auto first = [&](int u, int v) { return pair{d[u], u} < pair{d[v], v} ? u : v; };
  for (auto [u, v] : edges)
    if (u != v) ++p[first(u, v)];
  partial_sum(p.begin(), p.end(), p.begin());
  vector<int> a(p.back());
  for (auto [u, v] : edges)
    if (u != v)
    {
      int z = first(u, v);
      // 两端点异或后再异或 z，得到另一个端点。
      a[--p[z]] = u ^ v ^ z;
    }
  // 去重边：d[v] 记成 -u 表示 u 的出边里已有 v，留下的往前挪。
  // a 里的点都会被写成负数，后面不会把旧度数错当标记。
  // k 是已留下的边数，p[u] 改成新的开头，p[u+1] 这时还是旧值。
  int k = 0;
  for (int u = 1; u <= n; ++u)
  {
    int j = p[u];
    p[u] = k;
    for (; j < p[u + 1]; ++j)
      if (d[a[j]] != -u)
      {
        d[a[j]] = -u;
        a[k++] = a[j];
      }
  }
  p[n + 1] = k;
  // 标记 u 指向的点，再走两步 u 到 v 到 w，w 有标记就是三角形。
  int ans = 0;
  for (int u = 1; u <= n; ++u)
  {
    for (int i = p[u]; i < p[u + 1]; ++i) d[a[i]] = u;
    for (int i = p[u]; i < p[u + 1]; ++i)
      for (int j = p[a[i]]; j < p[a[i] + 1]; ++j) ans += d[a[j]] == u;
  }
  return ans;
}
} // namespace fast
#endif
