#ifndef ACM_GRAPH_PROFIT_CUT
#define ACM_GRAPH_PROFIT_CUT
// 选一个点集，使点权和减去“从集合指向外面的边”的罚分最大。
struct ProfitCut
{
  // c 是这条弧的残量，next 是同一起点的下一条弧。
  // 编号都用 32 位存，省内存也更快。
  struct Arc
  {
    int32_t to, next;
    int c;
  };
  int n;
  // x[u] 一开始填点权，之后是 u 的余额，正是盈利，负是亏损。
  // head[u] 是 u 的第一条弧，0 表示没有。弧 i 的反向弧是 i ^ 1。
  vector<int> x;
  vector<int32_t> head;
  vector<Arc> e{{}, {}};
  ProfitCut(int n, int m) : n(n), x(n + 1), head(n + 1) { e.reserve(2 * m + 2); }
  // 选了 u 却没选 v 就罚 c。
  void add(int u, int v, int c)
  {
    if (u == v || !c) return;
    // u 盈利而 v 亏损时，加边时就先从 u 转 z 给 v。
    int z = clamp<int>(min(x[u], -x[v]), 0, c);
    x[u] -= z;
    x[v] += z;
    e.push_back({(int32_t)v, exchange(head[u], e.size()), c - z});
    e.push_back({(int32_t)u, exchange(head[v], e.size()), z});
  }
  // 返回标记数组，标记为 1 的点在每个最优点集里都出现。
  vector<char> cut()
  {
    // d[u] 是从盈利点走到 u 的步数，等于 limit 表示走不到。
    int limit = min<int>(n, ssize(e) / 2);
    vector<int32_t> q, d(n + 1);
    // rounds 数有几轮把下面的 left 用完，back 表示正在反着做。
    int rounds = 0;
    bool back = false;
    while (true)
    {
      // 从所有盈利点一起 BFS，只走残量大于 0 的弧。
      q.clear();
      for (int u = 1; u <= n; ++u)
        if (x[u] > 0) q.push_back(u), d[u] = 0;
        else d[u] = limit;
      // need 存走得到的亏损点，cnt 是盈利点的个数。
      queue<int32_t> need;
      int cnt = q.size();
      for (int j = 0; j < ssize(q); ++j)
      {
        int u = q[j];
        if (x[u] < 0) need.push(u);
        for (int i = head[u]; i; i = e[i].next)
        {
          int v = e[i].to;
          if (e[i].c && d[v] == limit) d[v] = d[u] + 1, q.push_back(v);
        }
      }
      // 走不到任何亏损点，就把走得到的点全选上，这就是答案。
      bool done = need.empty();
      if (done && !back)
      {
        vector<char> side(n + 1);
        for (int u : q) side[u] = 1;
        return side;
      }
      // 亏损点向步数更小的点要钱。总共只许把步数调高 n 次，
      // 用完就回去重新 BFS，换成准确的步数。
      auto cur = head;
      int left = n;
      while (!need.empty() && left)
      {
        int v = need.front();
        need.pop();
        auto& i = cur[v];
        while (x[v] < 0 && i)
        {
          int u = e[i].to;
          int& c = e[i ^ 1].c;
          // c 是弧 u 到 v 的残量，沿它从 u 转 z 给 v。
          if (c && d[v] > d[u])
          {
            int z = min(-x[v], c);
            c -= z;
            e[i].c += z;
            // u 被要走太多，自己变成亏损时，也排队去要钱。
            if (x[u] > 0 && x[u] <= z) --cnt;
            if (x[u] >= 0 && x[u] < z) need.push(u);
            x[v] += z;
            x[u] -= z;
            // 盈利点一个不剩，最优值是 0，什么都不选。
            if (!cnt && !back) return vector<char>(n + 1);
          }
          else i = e[i].next;
        }
        // 弧都试完仍亏损，把步数加一再试，加到 limit 就放弃。
        if (x[v] < 0)
        {
          --left;
          ++d[v];
          if (d[v] < limit) i = head[v], need.push(v);
        }
      }
      // 累计四轮用完次数还没做完，就把弧和余额都反过来做。
      // 反着做完再翻回来，下一次 BFS 就能得到答案。
      if (!left && !back) ++rounds;
      if (done || (!left && !back && rounds == 4))
      {
        for (int i = 2; i < ssize(e); i += 2) swap(e[i].c, e[i ^ 1].c);
        for (int u = 1; u <= n; u++) x[u] = -x[u];
        back = !back;
      }
    }
  }
};
#endif

#ifndef ACM_GRAPH_CLOSURE
#define ACM_GRAPH_CLOSURE
// 选了 u 就必须选 v 时，求最大点权和，返回权和与选中的点。
inline pair<int, vector<int>> maximum_closure(const vector<int>& w,
                                              const vector<array<int, 2>>& edges)
{
  int n = ssize(w) - 1, value = 0;
  ProfitCut f(n, edges.size());
  for (int u = 1; u <= n; ++u) f.x[u] = w[u];
  // 违反一条依赖就罚 inf，罚完不会有正收益。
  for (auto [u, v] : edges) f.add(u, v, inf);
  // side 标记所有最优选法共有的点，它们自己也是最优选法。
  auto side = f.cut();
  vector<int> a;
  for (int u = 1; u <= n; ++u)
    if (side[u]) a.push_back(u), value += w[u];
  return {value, move(a)};
}
#endif
