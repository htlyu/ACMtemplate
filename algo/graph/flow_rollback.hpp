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

#ifndef ACM_GRAPH_FLOW_ROLLBACK
#define ACM_GRAPH_FLOW_ROLLBACK
// 从已求好的最大流里删掉边 id，返回最大流减少了多少。
inline int remove_flow_edge(Dinic& f, int s, int t, int id)
{
  // 边从 u 到 v，正流着 x。删掉后 u 多出 x，v 缺少 x。
  auto [u, v, cap, x] = f.edge(id);
  f.disable(id);
  if (u == s && v == t) return x;
  // 尽量从 a 送 d 到 b，返回没送成的量。
  // rev 为真时从 a 倒着搜，水实际从 b 流到 a。
  auto send = [&](int a, int b, int d, bool rev = false)
  {
    if (a == b || !d) return 0LL;
    // refund 表示这次是退流，只许走反向弧，即取消已有的流。
    // left 是还能检查几条弧。p 是当前点，i 是正在试的弧，
    // in 是走进 p 的弧。表头改成负数，表示点在当前路径上。
    bool refund = b == (rev ? t : s);
    int left = f.arc.size(), p = a, i = f.head[p], in = 0;
    f.head[p] = -i;
    for (;;)
    {
      if (i && d && left)
      {
        --left;
        // q 是下一个点。水实际流过弧 e，它的反向弧是 e ^ 1。
        // 不是退流时，中途不许经过 s 和 t。
        int q = f.arc[i].to, e = i ^ rev;
        bool ok = refund ? e & 1 : q == b || (q != s && q != t);
        if (ok && f.arc[e].cap && f.head[q] > 0)
        {
          int push = min(d, f.arc[e].cap);
          f.arc[e ^ 1].cap += push;
          // 先当作 push 都能送到。残量减去 d 后，
          // 为正是弧上剩余的，为负是弧太窄而过不去的量。
          f.arc[e].cap -= d;
          // to 暂时借来存上一条弧。退回时正站在 q，能把它还原。
          f.arc[i].to = exchange(in, i);
          p = q;
          i = f.head[p];
          f.head[p] = -i;
          d = p == b ? 0 : push;
          continue;
        }
      }
      else
      {
        // 从 p 退回上一个点，并恢复表头和终点。
        f.head[p] = -f.head[p];
        if (!in) break;
        i = in;
        in = exchange(f.arc[i].to, p);
        p = f.arc[i ^ 1].to;
        // d 是后面没送成的量，要还给弧。r 若为负，
        // 说明当初还有 -r 过不去，也算没送成，加进 d。
        auto &r = f.arc[i ^ rev].cap, &back = f.arc[i ^ !rev].cap;
        back -= d;
        tie(r, d) = pair{d + max(r, 0LL), d - min(r, 0LL)};
      }
      i = f.arc[i].next;
    }
    // 检查次数用完就停止试探，剩下的交给 Dinic。
    return left ? d : d - f.max_flow(rev ? b : a, rev ? a : b, d);
  };
  // 先让水从 u 绕到 v，还差 d。
  int d = v == t ? send(v, u, x, true) : send(u, v, x);
  // 再试 u 直接送到 t，或 s 直接补给 v，最多一边能成。
  // u 就是 s 或 v 就是 t 时，没有这一步可做。
  bool both = u != s && v != t;
  // extra 是 u 仍多出的量，lack 是 v 仍缺少的量。
  int extra = both ? send(u, t, d) : d;
  int lack = both ? send(v, s, d, true) : d;
  // u 多的退回 s，v 缺的就从它送往 t 的流里取消。
  send(u, s, extra);
  send(v, t, lack, true);
  return min(extra, lack);
}
#endif
