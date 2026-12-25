#ifndef ACM_DP_UNICYCLIC_FAST
#define ACM_DP_UNICYCLIC_FAST
namespace fast
{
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
    // 剥叶子时 parent 先借来存负的剩余度数。为 -1 就是叶子。
    for (int i = 1; i <= n; i++)
    {
      parent[i] = -ssize(g[i]);
      if (parent[i] == -1) order.push_back(i);
    }
    // 剥掉叶子 u，唯一还没剥的邻居 v 就是它的上级。
    for (int i = 0; i < ssize(order); i++)
    {
      int u = order[i];
      for (int v : g[u])
        if (parent[v] < 0)
        {
          parent[u] = v;
          parent[v]++;
          if (parent[v] == -1) order.push_back(v);
        }
    }
    // 剩下的点都在环上，沿着环走一圈收集起来。
    for (int i = 1; i <= n; i++)
      if (parent[i] < 0)
      {
        int id = ssize(cycles), u = i;
        cycles.emplace_back();
        while (u)
        {
          // 走过的点改成 0，找下一个时就不会再选它。
          parent[u] = 0;
          component[u] = id;
          cycles.back().push_back(u);
          int x = 0;
          for (int v : g[u])
            if (parent[v] < 0) x = v;
          u = x;
        }
      }
    // 从内到外，树上的点沿用上级的环编号。
    for (int u : views::reverse(order)) component[u] = component[parent[u]];
  }
  // w[u] 会逐步变成选 u 比不选 u 多得多少，不为正就不必选。
  int independent_set(vector<int> w) const
  {
    int ans = 0;
    // x 是 u 能多赚的，先算进答案。上级若被选，就要赔掉 x。
    for (int u : order)
    {
      int x = max(0LL, w[u]);
      ans += x;
      w[parent[u]] -= x;
    }
    // 首尾相邻，不能同选。b 是去掉尾的最优值，d 是去掉头的。
    // a 和 c 是各自再往前一个点时的最优值。
    for (auto& ring : cycles)
    {
      int a = 0, b = 0, c = 0, d = 0;
      for (int i = 1; i < ssize(ring); i++)
      {
        a = exchange(b, max(b, a + w[ring[i - 1]]));
        c = exchange(d, max(d, c + w[ring[i]]));
      }
      ans += max(b, d);
    }
    return ans;
  }
};
} // namespace fast
#endif
