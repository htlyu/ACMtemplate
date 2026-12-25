// SDOI2014 LIS。读 T，多测每组给 n 及三列序列 a、正删除代价 b、优先级 c。
// 求使严格 LIS 长度下降的最小代价，等价时优先删除 c 较小的项。
// 输出代价、删除数量和升序下标。要求各组代价总和小于 inf。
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

// 主程序
void solve()
{
  int n;
  cin >> n;
  vector<int> a(n + 1), b(n + 1), c(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  for (int i = 1; i <= n; ++i) cin >> b[i];
  for (int i = 1; i <= n; ++i) cin >> c[i];
  int inf = accumulate(b.begin(), b.end(), 1LL);

  int s = 2 * n + 1, t = s + 1;
  Dinic f(t + 2 * n);
  vector<vector<int>> layer;
  for (int i = 1; i <= n; ++i)
  {
    int k = ranges::lower_bound(layer, a[i], {},
                                [&](const auto& row) { return a[row.back()]; }) -
            layer.begin();
    if (k == ssize(layer)) layer.emplace_back();
    layer[k].push_back(i);
    f.add_edge(i, i + n, b[i]);
    if (!k) f.add_edge(s, i, inf);
  }
  if (n)
    for (int i : layer.back()) f.add_edge(i + n, t, inf);

  // 相邻两层的前驱是窗口。按首窗右端切组，左半倒扫、右半顺扫，窗口每次只增。
  int tot = t;
  for (int k = 1; k < ssize(layer); ++k)
  {
    auto &p = layer[k - 1], &q = layer[k];
    int r = 0;
    for (int l = 0, h; l < ssize(q); l = h)
    {
      while (r < ssize(p) && p[r] < q[l]) ++r;
      h = l + 1;
      while (h < ssize(q) && a[p[r - 1]] < a[q[h]]) ++h;
      for (int d : {-1, 1})
      {
        int x = r, top = 0;
        for (int j = d < 0 ? h - 1 : l; l <= j && j < h; j += d)
        {
          int y = x;
          if (d < 0)
            while (y && a[p[y - 1]] < a[q[j]]) --y;
          else
            while (y < ssize(p) && p[y] < q[j]) ++y;
          if (x != y)
          {
            if (top) f.add_edge(top, tot + 1, inf);
            top = ++tot;
            for (int i = min(x, y); i < max(x, y); ++i) f.add_edge(p[i] + n, top, inf);
            x = y;
          }
          if (top) f.add_edge(top, q[j], inf);
        }
      }
    }
  }

  int best = f.max_flow(s, t);
  auto [k, id] = cut_components(f, s, t);
  // 固定新端点。源侧沿正残量向前，汇侧沿正残量反向扩张。
  vector<int> q;
  auto fix = [&](int x, int side)
  {
    if (id[x] == side) return;
    id[x] = side;
    q = {x};
    for (int j = 0; j < ssize(q); ++j)
    {
      int u = q[j];
      for (int i = f.head[u]; i; i = f.arc[i].next)
      {
        int v = f.arc[i].to;
        if (id[v] != side && f.arc[i ^ (side == k)].cap) id[v] = side, q.push_back(v);
      }
    }
  };
  vector<int> order(n);
  iota(order.begin(), order.end(), 1LL);
  sort(order.begin(), order.end(),
       [&](int i, int j) { return tie(c[i], i) < tie(c[j], j); });
  // 正容量弧至少有一侧残量，只有编号严格递增才可放进割。
  int count = 0;
  for (int i : order)
    if (id[i] < id[i + n]) fix(i, 1), fix(i + n, k), ++count;
  cout << best << ' ' << count << '\n';
  for (int i = 1; i <= n; ++i)
    if (id[i] == 1 && id[i + n] == k) cout << i << ' ';
  cout << '\n';
}

signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int tests;
  cin >> tests;
  while (tests--) solve();
}
