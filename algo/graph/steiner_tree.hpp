#ifndef ACM_GRAPH_WEIGHTED_ARC
#define ACM_GRAPH_WEIGHTED_ARC
// 一条出边：终点、边权、原边编号（不需要就不填）。
struct WeightedArc
{
  int to, weight, id = 0;
};
// g[u] 存从 u 出发的所有边。
using WeightedGraph = vector<vector<WeightedArc>>;
#endif

#ifndef ACM_GRAPH_WEIGHTED_GRAPH
#define ACM_GRAPH_WEIGHTED_GRAPH
// 把边表 {u,v,w} 转成邻接表。无向边拆成两条弧，编号相同。
inline WeightedGraph weighted_graph(int n, const vector<array<int, 3>>& edges,
                                    bool undirected = false)
{
  WeightedGraph g(n + 1);
  // 先数每个点有几条出边，一次开够空间，免得边加边扩容。
  vector<int> deg(n + 1);
  for (auto [u, v, w] : edges)
  {
    ++deg[u];
    if (undirected) ++deg[v];
  }
  for (int u = 1; u <= n; ++u) g[u].reserve(deg[u]);
  // 按输入顺序加边，编号从 1 开始。
  int id = 0;
  for (auto [u, v, w] : edges)
  {
    g[u].emplace_back(v, w, ++id);
    if (undirected) g[v].emplace_back(u, w, id);
  }
  return g;
}
#endif

#ifndef ACM_GRAPH_STEINER_TREE
#define ACM_GRAPH_STEINER_TREE
// 最小斯坦纳树：选总边权最小的边，把几个关键点连通，可以经过别的点。
struct SteinerTree
{
  // key 是关键点。点集用二进制数 s 表示，第 i 位对应 key[i]。
  // all 是全部关键点的集合。
  vector<array<int, 3>> e;
  vector<int> key;
  int all;
  // f[s][v] 是把 s 里的关键点和点 v 连通的最小代价。
  // 最后一个关键点只当终点 v 用，不放进 s，所以表能小一半。
  vector<vector<int>> f;
  // last[s][v] 是最后加上的边的编号。0 表示由两棵树在 v 合并而来，
  // 或者 v 就是出发的关键点。用 32 位存，省内存。
  // 只求代价时，e、last、chosen、collect 和用到它们的行都不抄。
  vector<vector<int32_t>> last;

  SteinerTree(int n, const vector<array<int, 3>>& edges, const vector<int>& key)
      : e(edges), key(key), all((1LL << key.size()) - 1),
        f(all / 2 + 1, vector<int>(n + 1, inf)), last(all / 2 + 1, vector<int32_t>(n + 1))
  {
    auto g = weighted_graph(n, edges, true);
    // 没有关键点时，单独一个点 v 不花钱。
    f[0].assign(n + 1, 0);
    for (int s = 1; s <= all / 2; ++s)
    {
      auto& d = f[s];
      // 只有一个关键点，从它自己出发。
      if (has_single_bit((u64)s)) d[key[countr_zero((u64)s)]] = 0;
      // 换题改这里：s 拆成 t 和 s^t，两棵树在 v 合并。
      // t 从大到小，s^t 就从小到大，走到 t < s^t 时后面都是重复的。
      for (int t = (s - 1) & s; t > (s ^ t); t = (t - 1) & s)
        for (int v = 1; v <= n; ++v) d[v] = min(d[v], f[t][v] + f[s ^ t][v]);
      // 再跑一次 Dijkstra，让树从 v 伸出一条路。所有点都是起点。
      priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> q;
      for (int v = 1; v <= n; ++v)
        if (d[v] < inf) q.push({d[v], v});
      while (!q.empty())
      {
        auto [x, u] = q.top();
        q.pop();
        // u 后来找到过更小的代价，这份是旧记录，扔掉。
        if (x != d[u]) continue;
        for (auto [v, w, id] : g[u])
        {
          // 换题改这里：y 是从 u 走一条边伸到 v 的代价。
          int y = x + w;
          if (y >= d[v]) continue;
          d[v] = y;
          last[s][v] = id;
          q.push({y, v});
        }
      }
    }
  }
  // 只连通 s 里的关键点的最小代价。编号最大的那个当终点，其余的查表。
  int cost(int s) const
  {
    int j = bit_width((u64)s) - 1;
    return f[s ^ (1LL << j)][key[j]];
  }
  // 返回这种方案选了哪些边的编号。
  vector<int> chosen(int s) const
  {
    vector<int> res;
    if (cost(s) == inf) return res;
    int j = bit_width((u64)s) - 1;
    collect(s ^ (1LL << j), key[j], res);
    return res;
  }
  // 递归还原 f[s][v] 的方案，把边号放进 res。chosen 会调用它。
  void collect(int s, int v, vector<int>& res) const
  {
    if (!s) return;
    // 沿最后加的边退回去。边的两端异或上 v，就是另一端。
    while (last[s][v])
    {
      int id = last[s][v];
      res.push_back(id);
      v ^= e[id - 1][0] ^ e[id - 1][1];
    }
    // 退到了合并的地方，找出当时怎么拆的，两边分别往回找。
    for (int t = (s - 1) & s; t; t = (t - 1) & s)
      if (f[t][v] + f[s ^ t][v] == f[s][v])
      {
        collect(t, v, res);
        collect(s ^ t, v, res);
        return;
      }
  }
};
#endif
