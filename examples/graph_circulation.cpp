// 读 n m 和 m 条有向边 (u,v,下界,上界)。求无源汇可行流。
// 输出 YES 及每条边的实际流量，或在无解时输出 NO。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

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

// 每条边的流量有下限和上限，求可行、最大或最小流。
struct BoundedFlow
{
  // value 是 s 到 t 的净流量，flow[i] 是第 i 条边的流量。
  struct Result
  {
    int value;
    vector<int> flow;
  };
  int n;
  // 每条边依次存起点、终点、下限、上限。
  vector<array<int, 4>> edges;
  explicit BoundedFlow(int n) : n(n) {}
  int add_edge(int u, int v, int lo, int hi)
  {
    edges.push_back({u, v, lo, hi});
    return ssize(edges);
  }
  // 没有源汇，要求每个点流入等于流出。
  optional<Result> circulation() const { return solve(0, 0, false, false); }
  optional<Result> max_flow(int s, int t, bool nonnegative = false) const
  {
    return solve(s, t, true, nonnegative);
  }
  optional<Result> min_flow(int s, int t, bool nonnegative = false) const
  {
    return solve(s, t, false, nonnegative);
  }

  // 上面三个函数的共同实现。s 为 0 表示没有源汇。
  optional<Result> solve(int s, int t, bool largest, bool nonnegative) const
  {
    Dinic f(n + 2);
    f.arc.reserve(2 * edges.size() + 2 * n + 6);
    // 先让每条边都流满下限，图里只留还能多流的量。
    // d[i] 是此时点 i 流入减流出的差。
    vector<int> d(n + 1);
    for (auto [u, v, lo, hi] : edges)
    {
      if (lo > hi) return nullopt;
      if (u != v && lo != hi) f.add_edge(u, v, hi - lo);
      d[u] -= lo;
      d[v] += lo;
    }
    // 流入多的点要多送出 d[i]，由超级源 n+1 供给。
    // 流出多的点要多收进 -d[i]，收到后交给超级汇 n+2。
    int need = 0, value = 0;
    for (int i = 1; i <= n; ++i)
    {
      if (d[i] > 0) f.add_edge(n + 1, i, d[i]), need += d[i];
      if (d[i] < 0) f.add_edge(i, n + 2, -d[i]);
    }
    if (need)
    {
      // s 和 t 本来不必收支相等，加辅助边让它们也能平衡。
      // a 是 t 到 s 的边，b 是 s 到 t 的边。有 b 时净流量可以为负。
      int a = s ? f.add_edge(t, s, inf) : 0;
      int b = s && !nonnegative ? f.add_edge(s, t, inf) : 0;
      // 补不齐就无解。
      if (f.max_flow(n + 1, n + 2, need) != need) return nullopt;
      // 净流量等于 a 的流量减 b 的流量。记下后禁用这两条边。
      // 超级源汇的边都已流满，不影响后面，不用删。
      if (a) value += f.edge(a).flow, f.disable(a);
      if (b) value -= f.edge(b).flow, f.disable(b);
    }
    // 求最大就从 s 继续送，求最小就从 t 往回退。
    // 要求非负时，最多退 value 这么多。
    if (s)
      value += largest ? f.max_flow(s, t) : -f.max_flow(t, s, nonnegative ? value : inf);
    vector<int> flow(edges.size() + 1);
    // 自环和上下限相等的边没进图，流量就是下限。
    // 其余的边按加边顺序在图里编号，j 是数到的边号。
    int j = 0;
    for (int i = 1; i <= ssize(edges); ++i)
    {
      auto [u, v, lo, hi] = edges[i - 1];
      flow[i] = lo;
      if (u == v || lo == hi) continue;
      ++j;
      flow[i] += f.edge(j).flow;
    }
    return Result{value, move(flow)};
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;
  BoundedFlow f(n);
  for (int i = 1; i <= m; ++i)
  {
    int u, v, lower, upper;
    cin >> u >> v >> lower >> upper;
    f.add_edge(u, v, lower, upper);
  }
  auto result = f.circulation();
  if (!result)
  {
    cout << "NO\n";
    return 0;
  }
  cout << "YES\n";
  for (int i = 1; i <= m; ++i) cout << result->flow[i] << '\n';
}
