#include "tests/test.hpp"
#include "algo/graph/min_cost_flow.hpp"
#include "algo/graph/bounded_flow.hpp"
#include "algo/graph/bounded_cost_flow.hpp"

using Edges = vector<array<int, 5>>;

// 枚举每条边的实际流量，对每个源汇流值记录最小费用。
static map<int, i128> enumerate(int n, const Edges& edges)
{
  map<int, i128> best;
  vector<int> delta(n + 1);
  auto search = [&](auto&& self, int i, i128 cost) -> void
  {
    if (i == ssize(edges))
    {
      for (int u = 2; u < n; ++u)
        if (delta[u]) return;
      int value = delta[1];
      if (!best.contains(value) || best[value] > cost) best[value] = cost;
      return;
    }
    auto [u, v, lo, hi, w] = edges[i];
    for (int x = lo; x <= hi; ++x)
    {
      delta[u] += x;
      delta[v] -= x;
      self(self, i + 1, cost + x * w);
      delta[u] -= x;
      delta[v] += x;
    }
  };
  search(search, 0, 0);
  return best;
}

static int check_flow(int n, const Edges& edges, const vector<int>& flow, int value)
{
  CHECK(flow.size() == edges.size() + 1);
  vector<int> delta(n + 1);
  int cost = 0;
  for (int id = 1; id <= ssize(edges); ++id)
  {
    auto [u, v, lo, hi, w] = edges[id - 1];
    CHECK(lo <= flow[id] && flow[id] <= hi);
    delta[u] += flow[id];
    delta[v] -= flow[id];
    cost += w * flow[id];
  }
  delta[1] -= value;
  delta[n] += value;
  for (int x : delta) CHECK(!x);
  return cost;
}

static void check_bounds(mt19937_64& rng)
{
  int n = rnd(rng, 2, 5), m = rnd(rng, 0, 7);
  record_case(n, m);
  BoundedFlow f(n);
  Edges edges;
  for (int i = 1; i <= m; ++i)
  {
    int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
    int lo = rnd(rng, 0, 1), hi = rnd(rng, lo, 3);
    edges.push_back({u, v, lo, hi, rnd(rng, -5, 4)});
    record_case(u, v, lo, hi, edges.back()[4]);
    CHECK(f.add_edge(u, v, lo, hi) == i);
  }
  auto best = enumerate(n, edges);
  auto circulation = f.circulation();
  CHECK(circulation.has_value() == best.contains(0));
  if (circulation) check_flow(n, edges, circulation->flow, 0);
  for (bool nonnegative : {false, true})
  {
    auto lo = f.min_flow(1, n, nonnegative), hi = f.max_flow(1, n, nonnegative);
    auto first = nonnegative ? best.lower_bound(0LL) : best.begin();
    CHECK(lo.has_value() == (first != best.end()));
    CHECK(hi.has_value() == lo.has_value());
    if (lo)
    {
      CHECK(lo->value == first->first);
      CHECK(hi->value == best.rbegin()->first);
      check_flow(n, edges, lo->flow, lo->value);
      check_flow(n, edges, hi->flow, hi->value);
    }
  }
  auto min_cost = bounded_cost_flow(n, edges);
  CHECK(min_cost.has_value() == best.contains(0));
  if (min_cost)
  {
    CHECK(min_cost->first == best[0]);
    CHECK(check_flow(n, edges, min_cost->second, 0) == min_cost->first);
  }
  for (int demand = -3; demand <= 3; ++demand)
  {
    auto result = bounded_cost_flow(n, edges, 1, n, demand);
    CHECK(result.has_value() == best.contains(demand));
    if (result)
    {
      CHECK(result->first == best[demand]);
      CHECK(check_flow(n, edges, result->second, demand) == result->first);
    }
  }
}

// 单价是整数的十分之一，存进实数有舍入。总费用绝对值不到 100，
// 每次加法误差约 1e-14，所以费用误差界取 1e-12。
// 单价差至少 0.1，远大于 eps。选路和负环判断必须和整数一样。
template <class Real> static void check_tenths(int n, Edges edges, int limit)
{
  MinCostFlow<Real> f(n);
  for (auto [u, v, lo, cap, w] : edges) f.add_edge(u, v, cap, w / Real(10));
  vector<int> d(n + 1, inf);
  d[1] = 0;
  bool cycle = false;
  for (int r = 1; r <= n; ++r)
  {
    auto next = d;
    for (auto [u, v, lo, cap, w] : edges)
      if (cap && d[u] != inf) next[v] = min(next[v], d[u] + w);
    if (r == n) cycle = d != next;
    d.swap(next);
  }
  // 仅最初从源可达的边能被送流。孤立负环不能靠环流降低枚举答案。
  for (auto& e : edges)
    if (d[e[0]] == inf) e[3] = 0;
  auto best = enumerate(n, edges);
  int sent = 0, paid = 0;
  for (int q : {limit, inf})
  {
    auto got = f.send(1, n, q);
    if (cycle)
    {
      if (q) CHECK(!got);
      else CHECK(got == pair{0LL, Real(0)});
      for (int i = 1; i <= ssize(edges); ++i) CHECK(!f.flow(i));
      if (q) break;
      continue;
    }
    auto [flow, total] = *prev(best.upper_bound(q));
    int cost = total;
    CHECK(got && got->first == flow - sent);
    CHECK(abs(got->second - (cost - paid) / Real(10)) < 1e-12L);
    vector<int> x(edges.size() + 1);
    for (int i = 1; i <= ssize(edges); ++i) x[i] = f.flow(i);
    CHECK(check_flow(n, edges, x, flow) == cost);
    paid = cost;
    sent = flow;
  }
}

// 几十个点的图，单价是三位小数，和整数版逐次对比。
// 一条路的单价绝对值不到 1e3，double 累加 30 次误差不到 1e-11。
// 流量不到 1e3，所以费用误差界取 1e-8。整数版已由小图枚举核对。
template <class Real> static void check_decimal(mt19937_64& rng)
{
  int n = rnd(rng, 2, 30), m = rnd(rng, 1, 150), limit = rnd(rng, 1, 20);
  record_case(n, m, limit);
  MinCostFlow<> f(n);
  MinCostFlow<Real> real(n);
  vector<int> potential(n + 1);
  for (int& x : potential) x = rnd(rng, -50000, 50000);
  Edges edges;
  for (int i = 1; i <= m; ++i)
  {
    int u = rnd(rng, 1, n), v = rnd(rng, 1, n), cap = rnd(rng, 0, 5);
    // 势能差让正反边绕一圈正好为 0，实数里却常差一点点。
    int w = rnd(rng, 0, 2) * rnd(rng, 0, 9999) + potential[u] - potential[v];
    edges.push_back({u, v, 0, cap, w});
    f.add_edge(u, v, cap, w);
    real.add_edge(u, v, cap, w / Real(1000));
  }
  record_case(edges);
  int value = 0, total = 0;
  for (int q : {limit, inf})
  {
    auto a = f.send(1, n, q);
    auto b = real.send(1, n, q);
    CHECK(a && b && a->first == b->first);
    CHECK(abs(b->second - a->second / Real(1000)) < 1e-8L);
    value += a->first;
    total += a->second;
    vector<int> x(m + 1);
    for (int i = 1; i <= m; ++i) x[i] = real.flow(i);
    CHECK(check_flow(n, edges, x, value) == total);
  }
}

static void check_cost(mt19937_64& rng)
{
  int n = rnd(rng, 2, 5), m = rnd(rng, 0, 8);
  record_case(n, m);
  Edges edges;
  MinCostFlow<> f(n);
  MinCostFlow<long double> real(n);
  vector<int> potential(n + 1);
  for (int& x : potential) x = rnd(rng, -6, 6);
  for (int i = 1; i <= m; ++i)
  {
    int u = rnd(rng, 1, n), v = rnd(rng, 1, n), cap = rnd(rng, 0, 2);
    // 允许负边，但保证任意环的费用非负。
    int w = rnd(rng, 0, 6) + potential[u] - potential[v];
    edges.push_back({u, v, 0, cap, w});
    record_case(u, v, cap, w);
    CHECK(f.add_edge(u, v, cap, w) == i);
    CHECK(real.add_edge(u, v, cap, w / 8.L) == i);
  }
  auto best = enumerate(n, edges);
  int limit = rnd(rng, 0, 5);
  record_case("limit", limit);
  check_tenths<long double>(n, edges, limit);
  check_tenths<double>(n, edges, limit);
  auto [value, cost] = *prev(best.upper_bound(limit));
  auto a = f.send(1, n, limit);
  auto b = real.send(1, n, limit);
  CHECK(a && a->first == value && a->second == cost);
  CHECK(b && b->first == value && b->second == cost / 8.L);
  auto more = f.send(1, n);
  auto extra = real.send(1, n);
  auto [max_flow, total] = *best.rbegin();
  CHECK(more && more->first + value == max_flow && more->second + cost == total);
  CHECK(extra && extra->first + value == max_flow);
  CHECK(extra->second + b->second == total / 8.L);
  vector<int> flow(m + 1);
  for (int i = 1; i <= m; ++i) flow[i] = f.flow(i);
  CHECK(check_flow(n, edges, flow, max_flow) == total);
  for (int i = 1; i <= m; ++i) flow[i] = real.flow(i);
  CHECK(check_flow(n, edges, flow, max_flow) == total);
}

void test()
{
  BoundedFlow f(2);
  f.add_edge(2, 1, 3, 6);
  CHECK(f.min_flow(1, 2)->value == -6);
  CHECK(f.max_flow(1, 2)->value == -3);
  CHECK(!f.max_flow(1, 2, true));
  f.add_edge(1, 2, 3, 1);
  CHECK(!f.circulation());
  CHECK(bounded_cost_flow(1, {}, 1, 1, 0)->first == 0);
  MinCostFlow<> g(2);
  g.add_edge(1, 2, 1, -1);
  g.add_edge(2, 1, 1, -1);
  CHECK(!g.send(1, 2));
  MinCostFlow<> wide(2);
  wide.add_edge(1, 2, 1000000000, -1000000000);
  CHECK(wide.send(1, 2)->second == -1000000000000000000);
  CHECK(bounded_cost_flow(1, {{1, 1, 0, 2, -1000000000}})->first == -2000000000);
  // 初始流满时费用约 -1e20，调整后只剩 3 份。
  Edges cheap(100, {1, 2, 0, 1000000000, -1000000000});
  CHECK(bounded_cost_flow(2, cheap, 1, 2, 3)->first == -3000000000);
  // 0.1 + 0.2 - 0.3 存进实数后不是 0，两种符号里必有一种略小于 0。
  // eps 若为 0 就会误报负环。
  for (int sign : {-1, 1})
  {
    Edges zero{{1, 2, 0, 1, sign}, {2, 3, 0, 1, 2 * sign}, {3, 1, 0, 1, -3 * sign}};
    check_tenths<long double>(3, zero, 1);
    check_tenths<double>(3, zero, 1);
  }
  // GROUP=graph_cost ROUNDS=1 SEED=20275709，零上限之后继续求流。
  Edges later{{1, 3, 0, 2, 4},  {3, 2, 0, 2, 2},  {2, 1, 0, 0, 0},
              {1, 2, 0, 1, 11}, {2, 1, 0, 2, -6}, {2, 3, 0, 0, 0}};
  check_tenths<long double>(3, later, 0);
  check_tenths<double>(3, later, 0);
  stress("graph_bounds", check_bounds);
  stress("graph_cost", check_cost);
  stress("graph_cost_decimal", check_decimal<double>);
  stress("graph_cost_decimal_long", check_decimal<long double>);
}
