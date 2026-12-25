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

#ifndef ACM_GRAPH_VERTEX_CUT
#define ACM_GRAPH_VERTEX_CUT
// 删掉总费用最小的一些点，使 s 和 t 不连通。无解返回空。
// cost[i] 是删点 i 的费用，填 inf 表示这个点不许删。
inline optional<pair<int, vector<int>>> vertex_cut(const vector<int>& cost,
                                                   const vector<array<int, 2>>& edges,
                                                   int s, int t, bool allow_ends = false)
{
  // 图是无向的，交换 s 和 t 不影响答案。让 s 是较便宜的一端。
  if (cost[s] > cost[t]) swap(s, t);
  int n = ssize(cost) - 1;
  // 每个点拆成入点 in 和出点 out，中间的边容量是删点费用。
  // s 和 t 不拆。
  vector<int> in(n + 1), out(n + 1);
  iota(in.begin(), in.end(), 0);
  iota(out.begin(), out.end(), n);
  out[s] = s;
  out[t] = t;
  // s 的邻居，入点直接并进 s；t 的邻居，出点直接并进 t。
  for (auto [u, v] : edges)
  {
    if (u == t || v == s) swap(u, v);
    if (u == s) in[v] = s;
    if (v == t) out[u] = t;
  }
  // s 和 t 直接相连，删中间的点没有用，只能删端点。
  if (in[t] == s)
  {
    if (allow_ends && cost[s] < inf) return pair{cost[s], vector<int>{s}};
    return nullopt;
  }
  Dinic f(2 * n);
  for (int i = 1; i <= n; ++i)
    if (i != s && i != t) f.add_edge(in[i], out[i], cost[i]);
  // 原图的边不能割，容量取 inf。两个方向都要连。
  for (auto [u, v] : edges)
    if (u != v)
    {
      if (out[u] != t && in[v] != s) f.add_edge(out[u], in[v], inf);
      if (out[v] != t && in[u] != s) f.add_edge(out[v], in[u], inf);
    }
  // 允许删端点时，删 s 的费用就是答案的上限。
  int total = f.max_flow(s, t, allow_ends ? cost[s] : inf);
  // 有一条路上的点都不许删，流量才会到 inf，这时无解。
  if (total == inf) return nullopt;
  if (allow_ends && total == cost[s]) return pair{total, vector<int>{s}};
  // side 标记割开后与 s 同侧的点。
  auto side = f.min_cut(s);
  vector<int> chosen;
  // 入点在 s 一侧、出点在另一侧，这个点就是要删的。
  for (int i = 1; i <= n; ++i)
    if (side[in[i]] && !side[out[i]]) chosen.push_back(i);
  return pair{total, move(chosen)};
}
#endif
