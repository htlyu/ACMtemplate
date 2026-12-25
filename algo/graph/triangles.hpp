#ifndef ACM_GRAPH_TRIANGLES
#define ACM_GRAPH_TRIANGLES
// 数无向图里的三角形：三个点两两有边。自环和重边会被忽略。
inline int count_triangles(int n, const vector<array<int, 2>>& edges)
{
  // deg 是度数，重边重复算也不影响结果。
  vector<int> deg(n + 1);
  for (auto [u, v] : edges)
    if (u != v)
    {
      ++deg[u];
      ++deg[v];
    }
  // 每条边改成从度数小的点指向度数大的点，度数相同就比编号。
  auto before = [&](int u, int v) { return deg[u] != deg[v] ? deg[u] < deg[v] : u < v; };

  // to 连续存放所有出边，点 u 的出边是 to 的第 l[u] 到 r[u]-1 项。
  // 先数每个点有几条出边，前缀和之后 l[u] 是 u 这一段的末尾。
  vector<int> l(n + 2), r(n + 1);
  for (auto [u, v] : edges)
    if (u != v) ++l[before(u, v) ? u : v];
  partial_sum(l.begin(), l.end(), l.begin());
  // 从末尾往前填，填完后 l[u] 正好退到这一段的开头。
  vector<int> to(l[n + 1]);
  for (auto [u, v] : edges)
    if (u != v)
    {
      if (before(u, v)) to[--l[u]] = v;
      else to[--l[v]] = u;
    }

  // 去重边：vis[v] = u 表示 u 的出边里已经有 v，没有的才留下。
  vector<int> vis(n + 1);
  for (int u = 1; u <= n; ++u)
  {
    r[u] = l[u];
    for (int i = l[u]; i < l[u + 1]; ++i)
    {
      int v = to[i];
      if (vis[v] == u) continue;
      vis[v] = u;
      to[r[u]++] = v;
    }
  }

  // 标记 u 指向的点，再走两步 u 到 v 到 w，w 有标记就是三角形。
  fill(vis.begin(), vis.end(), 0);
  int ans = 0;
  for (int u = 1; u <= n; ++u)
  {
    for (int i = l[u]; i < r[u]; ++i) vis[to[i]] = u;
    for (int i = l[u]; i < r[u]; ++i)
    {
      int v = to[i];
      for (int j = l[v]; j < r[v]; ++j)
      {
        int w = to[j];
        // 换题改这里：u、v、w 是一个三角形，每个只会到这里一次。
        if (vis[w] == u) ++ans;
      }
    }
  }
  return ans;
}
#endif
