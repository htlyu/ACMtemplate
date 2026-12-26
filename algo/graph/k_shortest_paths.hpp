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

#ifndef ACM_GRAPH_DIJKSTRA
#define ACM_GRAPH_DIJKSTRA
// 最短距离、路上的前一个点、进来的那条边的编号、确定的先后。
struct ShortestPaths
{
  vector<int> dist, parent, edge, order;
};

// 从 s 出发求最短路和路线，边权不能为负。
inline ShortestPaths dijkstra(const WeightedGraph& g, int s)
{
  int n = ssize(g) - 1;
  ShortestPaths p{vector<int>(n + 1, inf), vector<int>(n + 1), vector<int>(n + 1), {}};
  // 图里一个点都没有，直接返回。
  if (n <= 0) return p;
  // last[v] 是走到 v 的最后一条边的边权，done[v] 表示 v 已经确定。
  vector<int> last(n + 1);
  vector<char> done(n + 1);
  // 小根堆，存（距离，最后一条边的边权，点号）。
  // 距离相同时，最后一条边短的先出堆。
  using Node = array<int, 3>;
  priority_queue<Node, vector<Node>, greater<>> q;
  p.dist[s] = 0;
  q.push({0, 0, s});
  while (!q.empty())
  {
    int x = q.top()[0], u = q.top()[2];
    q.pop();
    // 确定过的点再次出堆，是旧记录，扔掉。
    if (done[u]) continue;
    done[u] = 1;
    p.order.push_back(u);
    for (auto [v, w, id] : g[u])
    {
      // 换题改这里：t 是经过 u 到 v 的距离。
      int t = x + w;
      // 更近就更新。一样近时，最后一条边更短也更新。
      // 已确定的点不能再改，否则 0 权边会让 parent 绕成圈。
      if (t < p.dist[v] || (t == p.dist[v] && !done[v] && w < last[v]))
      {
        p.dist[v] = t;
        p.parent[v] = u;
        p.edge[v] = id;
        last[v] = w;
        q.push({t, w, v});
      }
    }
  }
  return p;
}
#endif

#ifndef ACM_GRAPH_K_SHORTEST_PATHS
#define ACM_GRAPH_K_SHORTEST_PATHS
// 从 s 到 t 前 k 短的路线长度，从小到大。路线可以重复经过点和边。
inline vector<int> k_shortest_paths(int n, const vector<array<int, 3>>& edges, int s,
                                    int t, int k)
{
  // 把边倒过来，从 t 出发求每个点到 t 的最短距离。
  // 每个点的最短路下一步组成一棵树，parent 是下一个点，edge 是边号。
  int m = edges.size();
  WeightedGraph g(n + 1);
  for (int i = 1; i <= m; ++i)
  {
    auto [u, v, w] = edges[i - 1];
    g[v].emplace_back(u, w, i);
  }
  auto p = dijkstra(g, t);
  auto& d = p.dist;
  if (d[s] == inf) return {};
  if (k == 1) return {d[s]};

  // 左偏树的点。val 是走这条边比走最短路多花的长度，to 是边的终点。
  // dis 是一直往右走能经过几个点。编号用 32 位存，省内存也更快。
  struct Node
  {
    int val = 0;
    int32_t ls = 0, rs = 0, dis = 0, to = 0;
  };
  vector<Node> h(m + 1);
  // 合并堆顶为 x、y 的两堆，返回新堆顶。
  // copy 为真时先复制再改，合并后原来的两堆还能照常用。
  auto meld = [&](auto&& self, int x, int y, bool copy) -> int
  {
    // 0 是空堆。有一堆是空的，相加正好得到另一堆。
    if (!x || !y) return x + y;
    if (h[y].val < h[x].val) swap(x, y);
    if (copy)
    {
      h.push_back(h[x]);
      x = ssize(h) - 1;
    }
    // 小的当堆顶，它的右孩子接着和 y 合并。
    // 右边太长就左右交换，保证往右走不超过约 log₂(m) 步。
    int l = h[x].ls, r = self(self, h[x].rs, y, copy);
    if (h[l].dis < h[r].dis) swap(l, r);
    h[x].ls = l;
    h[x].rs = r;
    h[x].dis = h[r].dis + 1;
    return x;
  };

  // 走不在树上的边叫拐弯。每个点先把自己能拐的出边放进自己的堆。
  // i 号边就是 i 号堆点。
  vector<int> root(n + 1);
  for (int i = 1; i <= m; ++i)
  {
    auto [u, v, w] = edges[i - 1];
    if (d[v] == inf || p.edge[u] == i) continue;
    h[i] = {w + d[v] - d[u], 0, 0, 1, (int32_t)v};
    root[u] = meld(meld, root[u], i, false);
  }
  // 离 t 由近到远，并上树上下一个点的堆。那个堆别人还要用，所以复制。
  // 之后 root[u] 里是从 u 沿树走到 t，一路上能拐出去的所有边。
  for (int u : p.order) root[u] = meld(meld, root[p.parent[u]], root[u], true);

  // 每条路线用（长度，最后一次拐弯的堆点）表示，每次取最短的。
  vector<int> res{d[s]};
  priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> q;
  auto push = [&](int x, int i)
  {
    if (i) q.push({x + h[i].val, i});
  };
  push(d[s], root[s]);
  while (ssize(res) < k && !q.empty())
  {
    auto [x, i] = q.top();
    q.pop();
    res.push_back(x);
    // 最后一次拐弯换成堆里的两个孩子，或者拐完再拐一次。
    push(x - h[i].val, h[i].ls);
    push(x - h[i].val, h[i].rs);
    push(x, root[h[i].to]);
  }
  return res;
}
#endif
