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

#ifndef ACM_GRAPH_SCC_IDS
#define ACM_GRAPH_SCC_IDS
// 求强连通分量（能互相走到的一组点），不用递归。
// next(u) 每次给出 u 的一个邻点，给完返回 0。
auto scc_ids(int n, auto next)
{
  // id 为 0：没访问。负数：能回到的最早的访问号。正数：分量号。
  // p 先存父亲，点走完后改存栈里的下一个点。
  // 用 32 位存，省内存也更快。
  vector<int32_t> p(n + 1), id(n + 1);
  // t 是下一个访问号，从 -n 递增，所以始终是负数。top 是栈顶。
  int t = -n, cnt = 0, top = 0;
  for (int s = 1; s <= n; ++s)
  {
    // u 是当前点，v 是它的下一个邻点。u 退回 0 就结束这一轮。
    for (int u = 0, v = s;; v = next(u))
    {
      if (!v)
      {
        // u 的邻点走完了，记为 v，准备退回它的父亲。
        v = u;
        u = abs(p[v]);
        // 父亲记成负数，说明 v 能回到更早的点，先进栈等着。
        if (p[v] < 0) p[v] = exchange(top, v);
        else
        {
          // v 是根。栈顶那些 id 不小于 id[v] 的点与它同组。
          ++cnt;
          while (top && id[top] >= id[v])
          {
            id[top] = cnt;
            top = p[top];
          }
          id[v] = cnt;
        }
      }
      if (!id[v])
      {
        // 第一次见到 v，走进去。
        p[v] = u;
        u = v;
        id[u] = t++;
      }
      else if (id[v] < id[u])
      {
        // v 能回到更早的点，u 也能。用负号记下，重复设置也不变。
        p[u] = -abs(p[u]);
        id[u] = id[v];
      }
      if (!u) break;
    }
  }
  return pair{cnt, vector<int>(id.begin(), id.end())};
}
#endif

#ifndef ACM_GRAPH_CUT_COMPONENTS
#define ACM_GRAPH_CUT_COMPONENTS
// 求完最大流后，把能沿残量互相走到的点归为一组，共 k 组。
// 任何最小割里，1 号组都在 s 侧，k 号组都在 t 侧。
inline auto cut_components(const Dinic& f, int s, int t)
{
  // cur[u] 是 u 下一条要看的弧。all 是 t 还没连过的最大点号。
  auto cur = f.head;
  int all = f.n;
  return scc_ids(f.n,
                 [&](int u) -> int
                 {
                   // 假想 t 到每个点都有弧，逐个返回。
                   if (u == t && all) return all--;
                   auto& i = cur[u];
                   while (i > 0)
                   {
                     auto a = f.arc[i];
                     i = a.next;
                     if (a.cap) return a.to;
                   }
                   // 真弧看完后，再给一条假想的到 s 的弧。
                   // 给过就记成 -1，再来问就返回 0，表示 u 没有弧了。
                   if (i < 0) return 0;
                   i = -1;
                   return s;
                 });
}
#endif

#ifndef ACM_GRAPH_MIN_CUT
#define ACM_GRAPH_MIN_CUT
// possible：有某个最小割割到它。required：每个最小割都割到它。
struct CutEdge
{
  bool possible, required;
};

// 求完最大流后调用，返回值按边号访问，0 号不用。
inline vector<CutEdge> cut_edges(const Dinic& f, int s, int t)
{
  // id[u] 是点 u 的组号，共 k 组。1 号组总在 s 侧，k 号组总在 t 侧。
  auto [k, id] = cut_components(f, s, t);
  vector<CutEdge> ans(f.edge_count() + 1);
  // ask 存还要细查的零容量边。src、dst 给这些边的起点组、终点组
  // 重新从 1 编号，src_count、dst_count 是两种组各有几个。
  vector<int> ask, src(k + 1), dst(k + 1);
  int src_count = 0, dst_count = 0;
  for (int i = 1; i <= f.edge_count(); ++i)
  {
    auto [from, to, cap, flow] = f.edge(i);
    int u = id[from], v = id[to];
    // 起点组号更小：可能被割。起点组号更大、容量为 0 且两端都在
    // 中间组：先记下，稍后查起点能否走到终点。其余都不可能。
    if (u < v) ans[i] = {true, u == 1 && v == k};
    else if (!cap && 1 < v && v < u && u < k)
    {
      if (!src[u]) src[u] = ++src_count;
      if (!dst[v]) dst[v] = ++dst_count;
      ask.push_back(i);
    }
  }
  if (ask.empty()) return ans;
  // 从个数较少的一头出发。back 表示从终点组逆着弧走。
  // 交换后，src 总是出发那一头的编号。
  bool back = src_count > dst_count;
  if (back) swap(src, dst), swap(src_count, dst_count);
  // 把同组的点串成链表：first[a] 是 a 组的第一个点，
  // next[u] 是与 u 同组的下一个点，0 表示没有。
  vector<int> first(k + 1), next(f.n + 1);
  for (int u = 1; u <= f.n; ++u) next[u] = exchange(first[id[u]], u);
  // 每批处理 64 个出发组，一个组占 64 位整数里的一位。
  for (int base = 1; base <= src_count; base += 64)
  {
    // mask[a] 的第 d 位为 1：本批第 d 个出发组能走到 a 组，
    // back 时指逆着弧走到。
    vector<u64> mask(k + 1);
    // 弧只从大组号到小组号，所以从大到小扫一遍就能传完。
    // back 时逆着走，改为从小到大。
    for (int j = 2; j < k; ++j)
    {
      int a = back ? j : k + 1 - j, d = src[a] - base;
      if (0 <= d && d < 64) mask[a] |= 1ULL << d;
      if (mask[a])
        for (int u = first[a]; u; u = next[u])
          for (int i = f.head[u]; i; i = f.arc[i].next)
            if (f.arc[i ^ back].cap) mask[id[f.arc[i].to]] |= mask[a];
    }
    // 走得到就不可能被割，走不到就可能。
    for (int i : ask)
    {
      auto [from, to, cap, flow] = f.edge(i);
      if (back) swap(from, to);
      int d = src[id[from]] - base;
      if (0 <= d && d < 64) ans[i].possible = !(mask[id[to]] >> d & 1);
    }
  }
  return ans;
}
#endif
