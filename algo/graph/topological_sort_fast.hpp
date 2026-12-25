#ifndef ACM_GRAPH_TOPOLOGICAL_SORT_FAST
#define ACM_GRAPH_TOPOLOGICAL_SORT_FAST
namespace fast
{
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
  // sign 为 -1 时存相反数，大根堆就会先弹出最小的编号。
  int n = max<int>(0, ssize(g) - 1), k = 0, sign = mode == Order::Smallest ? -1 : 1;
  bool early = mode == Order::Early, any = mode == Order::Any;
  // 平时 d[u] 是指向 u 的点里还没排的个数（重边重复算）。
  // Early 时 d[u] 是 u 的出边扫到第几条，-1 表示 u 已经排好。
  // head、next 是链表，head[v] 串起正在等 v 排好的点。
  vector<int> d(n + 1), ans(n), head(early ? n + 1 : 0), next(head.size());
  priority_queue<int> q;
  // 把点 u 放进候选。Early 时若 u 指向的点还有没排的，先去等它。
  auto put = [&](int u)
  {
    if (early)
    {
      int& i = d[u];
      while (i < ssize(g[u]) && d[g[u][i]] < 0) ++i;
      if (i < ssize(g[u]))
      {
        int v = g[u][i];
        next[u] = head[v];
        head[v] = u;
        return;
      }
    }
    // Any 时直接把 ans 当队列用，k 是队尾。
    if (any) ans[k++] = u;
    else q.push(sign * u);
  };
  // 统计每个点有几条入边。
  if (!early)
    for (int u = 1; u <= n; ++u)
      for (int v : g[u]) ++d[v];
  for (int u = 1; u <= n; ++u)
    if (!d[u]) put(u);
  // 每轮排好一个点。Early 从最后一个位置往前填。
  for (int i = 0; i < n; ++i)
  {
    int pos = early ? n - 1 - i : i;
    if (!any)
    {
      if (q.empty()) return nullopt;
      ans[pos] = sign * q.top();
      q.pop();
    }
    else if (i == k) return nullopt;
    int u = ans[pos];
    // u 排好了，通知受它影响的点。
    if (early)
    {
      d[u] = -1;
      while (int v = head[u])
      {
        // 先从链表取下 v，再放它，因为 put 可能改掉 next[v]。
        head[u] = next[v];
        put(v);
      }
    }
    else
      for (int v : g[u])
        if (--d[v] == 0) put(v);
  }
  return ans;
}
} // namespace fast
#endif
