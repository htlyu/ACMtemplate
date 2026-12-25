#ifndef ACM_GRAPH_TOPOLOGICAL_SORT
#define ACM_GRAPH_TOPOLOGICAL_SORT
// 选哪一种顺序：任意、字典序最小、字典序最大、让小编号尽早。
enum class TopologicalOrder
{
  Any,
  Smallest,
  Largest,
  Early
};

// 拓扑排序：每条边 u 到 v 都让 u 排在 v 前面。有环返回 nullopt。
inline optional<vector<int>>
topological_sort(const vector<vector<int>>& g,
                 TopologicalOrder mode = TopologicalOrder::Any)
{
  using Order = TopologicalOrder;
  int n = ssize(g) - 1;
  // deg[v] 是指向 v 的点里还没排的个数，重边重复算。
  vector<int> deg(g.size()), ans;
  for (int u = 1; u <= n; ++u)
    for (int v : g[u]) ++deg[v];
  if (mode == Order::Early)
  {
    // 建反图（每条边掉头），求字典序最大的顺序，再整个倒过来。
    // v 在反图里有 deg[v] 条出边，先留好空间。
    vector<vector<int>> r(g.size());
    for (int v = 1; v <= n; ++v) r[v].reserve(deg[v]);
    for (int u = 1; u <= n; ++u)
      for (int v : g[u]) r[v].push_back(u);
    auto res = topological_sort(r, Order::Largest);
    if (res) ranges::reverse(*res);
    return res;
  }
  ans.reserve(g.size());
  if (mode == Order::Any)
  {
    // ans 直接当队列用，i 是队头。
    for (int u = 1; u <= n; ++u)
      if (!deg[u]) ans.push_back(u);
    for (int i = 0; i < ssize(ans); ++i)
      for (int v : g[ans[i]])
      {
        --deg[v];
        if (deg[v] == 0) ans.push_back(v);
      }
  }
  else
  {
    // 大根堆先弹最大的。求最小时存相反数，先弹的就是最小的编号。
    // 换题改这里：想按别的标准先后排，就改堆里存的东西。
    int sign = mode == Order::Smallest ? -1 : 1;
    priority_queue<int> q;
    for (int u = 1; u <= n; ++u)
      if (!deg[u]) q.push(sign * u);
    while (!q.empty())
    {
      int u = sign * q.top();
      q.pop();
      ans.push_back(u);
      for (int v : g[u])
      {
        --deg[v];
        if (deg[v] == 0) q.push(sign * v);
      }
    }
  }
  // 没排完，说明剩下的点里有环。
  if (ssize(ans) < n) return nullopt;
  return ans;
}
#endif
