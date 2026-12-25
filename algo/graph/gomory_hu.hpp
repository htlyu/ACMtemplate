#ifndef ACM_GRAPH_DINIC
#define ACM_GRAPH_DINIC
// 最大流与最小割。
struct Dinic
{
  // cap 是这条弧还能通过的量，next 是同一起点的下一条弧。
  // 点号和弧号用 32 位存，省内存也更快。
  struct Arc
  {
    int32_t to, next;
    int cap;
  };
  // 返回给调用者看的一条原边。
  struct Edge
  {
    int from, to, capacity, flow;
  };
  int n;
  // head[u] 是 u 的第一条弧，0 表示没有。
  vector<int32_t> head;
  // 第 id 条边占弧 2*id 和 2*id+1，后者是反向弧，用 i ^ 1 互找。
  vector<Arc> arc{{}, {}};
  explicit Dinic(int n) : n(n), head(n + 1) {}
  int edge_count() const { return ssize(arc) / 2 - 1; }
  int add_edge(int u, int v, int cap)
  {
    arc.push_back({(int32_t)v, head[u], cap});
    head[u] = ssize(arc) - 1;
    arc.push_back({(int32_t)u, head[v], 0});
    head[v] = ssize(arc) - 1;
    return edge_count();
  }
  Edge edge(int id) const
  {
    auto a = arc[2 * id], b = arc[2 * id + 1];
    return {b.to, a.to, a.cap + b.cap, b.cap};
  }
  // 禁用一条边。若边上已有流量，要先自己把流退掉。
  void disable(int id) { arc[2 * id].cap = arc[2 * id + 1].cap = 0; }

  // 从 s 沿还有残量的弧走，backward 表示逆着弧走。
  // 给了 stop 就求层数（s 为 1），否则只标记能否走到。
  template <class T = int32_t> vector<T> bfs(int s, bool backward, int stop = 0) const
  {
    vector<T> d(n + 1);
    vector<int32_t> q{(int32_t)s};
    d[s] = 1;
    for (int j = 0; j < ssize(q); ++j)
    {
      int u = q[j];
      for (int i = head[u]; i; i = arc[i].next)
      {
        int v = arc[i].to;
        if (d[v] || !arc[i ^ backward].cap) continue;
        d[v] = stop ? d[u] + 1 : 1;
        if (v == stop) return d;
        q.push_back(v);
      }
    }
    return d;
  }
  // 标记与 s 同侧的点。backward 时标记能走到 s 的点。
  vector<char> min_cut(int s, bool backward = false) const
  {
    return bfs<char>(s, backward);
  }

  // 每轮先分层，再从 s 往更靠近 t 的点推水，推不动就退回。
  int max_flow(int s, int t, int limit = inf)
  {
    if (s == t) return 0;
    // water[u] 是停在 u、还没推走的水量。
    vector<int> water(n + 1);
    water[s] = limit;
    while (water[s])
    {
      auto d = bfs(t, true, s);
      if (!d[s]) break;
      // cur[u] 是 u 正在试的弧。为负表示往前的弧已试完，改为退水。
      auto cur = head;
      // sent[e] 是本轮经过边 e 的净流量，退水不能超过它。
      vector<int> sent(edge_count() + 1);
      deque<int> q{s};
      while (!q.empty())
      {
        int u = q.front();
        q.pop_front();
        while (water[u] && cur[u])
        {
          bool back = cur[u] < 0;
          int i = abs(cur[u]), v = arc[i].to;
          // f 是这条弧此刻最多能推或退的量。
          // 退水只退给离 t 远一步的点，而且只退本轮送来的。
          // 推水只推给离 t 近一步、还没开始退水的点。
          int f = 0;
          if (back && d[v] == d[u] + 1) f = sent[i / 2];
          if (!back && d[v] == d[u] - 1 && cur[v] > 0) f = arc[i].cap;
          if (f)
          {
            f = min(f, water[u]);
            if (!water[v] && v != t) q.push_back(v);
            water[u] -= f;
            water[v] += f;
            arc[i].cap -= f;
            arc[i ^ 1].cap += f;
            sent[i / 2] += back ? -f : f;
            if (!water[u]) break;
          }
          // 换下一条弧。前进的弧用完后，从头开始试退水。
          cur[u] = back ? -arc[i].next : arc[i].next;
          if (!cur[u] && u != s) cur[u] = -head[u];
        }
      }
    }
    return water[t];
  }
};
#endif

#ifndef ACM_GRAPH_GOMORY_HU
#define ACM_GRAPH_GOMORY_HU
// 最小割树：求无向图里每两个点之间的最小割，只跑 n-1 次最大流。
struct GomoryHu
{
  // cut[u][v] 是 u 和 v 的最小割，cut[u][u] 是 inf。
  vector<vector<int>> cut;
  // 树边 {u, 父亲, 两点的最小割}，共 n-1 条，父亲的编号更小。
  vector<array<int, 3>> tree;
  GomoryHu(int n, const vector<array<int, 3>>& edges)
      : cut(n + 1, vector<int>(n + 1, inf))
  {
    // deg[u] 是 u 的边权和，u 与别的点的最小割不会超过它。
    vector<int> deg(n + 1), fa(n + 1, 1);
    Dinic net(n);
    for (auto [u, v, c] : edges)
      if (u != v)
      {
        // 无向边：反向弧的容量也设成 c，不用加两条边。
        net.add_edge(u, v, c);
        net.arc.back().cap = c;
        deg[u] += c, deg[v] += c;
      }
    for (int u = 2; u <= n; ++u)
    {
      // 每次在没流过水的网络上求 u 和当前父亲 p 的最小割 z。
      int p = fa[u];
      auto f = net;
      int z = f.max_flow(u, p, min(deg[u], deg[p]));
      auto side = f.min_cut(u);
      tree.push_back({u, p, z});
      // 前面的点到 u 都要经过 p，取路上最小的一条树边。
      for (int v = 1; v < u; ++v) cut[u][v] = cut[v][u] = min(z, cut[p][v]);
      // 后面的点若也挂在 p 下，又和 u 在割的同一侧，改挂到 u 下。
      for (int v = u + 1; v <= n; ++v)
        if (fa[v] == p && side[v]) fa[v] = u;
    }
  }
};
#endif
