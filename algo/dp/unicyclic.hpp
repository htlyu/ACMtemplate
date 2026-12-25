#ifndef ACM_DP_UNICYCLIC
#define ACM_DP_UNICYCLIC
// 每个连通块恰有一个环的无向图：找环，求最大权独立集。
struct Unicyclic
{
  // parent：朝环方向的上级，环上的点为 0。component：所在环的编号。
  // order：不在环上的点，按从外到内剥掉的顺序排列。
  vector<int> parent, component, order;
  // cycles[id] 按环的顺序存点，编号从 1 开始，0 号空着。
  vector<vector<int>> cycles{{}};
  Unicyclic(const vector<vector<int>>& g) : parent(g.size()), component(g.size())
  {
    int n = ssize(g) - 1;
    // deg[u]：u 还剩几条边。剩 1 条就是叶子，排队等着剥掉。
    vector<int> deg(n + 1);
    for (int i = 1; i <= n; i++)
    {
      deg[i] = ssize(g[i]);
      if (deg[i] == 1) order.push_back(i);
    }
    // 剥掉叶子 u，唯一还没剥的邻居 v 就是它的上级。
    for (int i = 0; i < ssize(order); i++)
    {
      int u = order[i];
      for (int v : g[u])
        if (deg[v] > 1)
        {
          parent[u] = v;
          deg[v]--;
          if (deg[v] == 1) order.push_back(v);
        }
    }
    // 剩下的点都在环上，沿着环走一圈收集起来。
    for (int i = 1; i <= n; i++)
      if (deg[i] > 1 && !component[i])
      {
        int id = ssize(cycles), u = i;
        cycles.emplace_back();
        while (u)
        {
          component[u] = id;
          cycles[id].push_back(u);
          // 找下一个还没走过的环上点，找不到就是绕完了。
          int x = 0;
          for (int v : g[u])
            if (deg[v] > 1 && !component[v]) x = v;
          u = x;
        }
      }
    // 从内到外，树上的点沿用上级的环编号。
    for (int u : views::reverse(order)) component[u] = component[parent[u]];
  }
  int independent_set(const vector<int>& w) const
  {
    // f0[u]、f1[u]：只看挂在 u 下面的树，不选 u 和选 u 的最大权和。
    vector<int> f0(w.size()), f1 = w;
    for (int u : order)
    {
      int p = parent[u];
      // 换题改这里：上级不选时 u 随意，上级选了 u 就不能选。
      f0[p] += max(f0[u], f1[u]);
      f1[p] += f0[u];
    }
    int ans = 0;
    for (int id = 1; id < ssize(cycles); id++)
    {
      auto& c = cycles[id];
      int best = 0;
      // 首尾相邻，所以先定下第一个点：s 为 1 就选，为 0 不选。
      for (int s = 0; s < 2; s++)
      {
        // 再沿环往后推。a、b：当前点不选、选的最大权和。
        int a = s ? -inf : f0[c[0]], b = s ? f1[c[0]] : -inf;
        for (int i = 1; i < ssize(c); i++)
        {
          int na = max(a, b) + f0[c[i]];
          b = a + f1[c[i]];
          a = na;
        }
        // 第一个点选了，最后一个点就不能选。
        best = max(best, s ? a : max(a, b));
      }
      ans += best;
    }
    return ans;
  }
};
#endif
