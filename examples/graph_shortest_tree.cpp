// CF545E。读 n m、m 条无向非负边和源点 s，输出最短路径树最小边权和及边号。
// 不连通时只覆盖源点可达的点。两条反向弧必须保留同一输入编号。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

// 一条出边：终点、边权、原边编号（不需要就不填）。
struct WeightedArc
{
  int to, weight, id = 0;
};
// g[u] 存从 u 出发的所有边。
using WeightedGraph = vector<vector<WeightedArc>>;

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

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m, s;
  cin >> n >> m;
  vector<array<int, 3>> edges(m);
  for (auto& [u, v, w] : edges) cin >> u >> v >> w;
  cin >> s;
  auto paths = dijkstra(weighted_graph(n, edges, true), s);
  int weight = 0;
  for (int id : paths.edge)
    if (id) weight += edges[id - 1][2];
  cout << weight << '\n';
  for (int id : paths.edge)
    if (id) cout << id << ' ';
  cout << '\n';
}
