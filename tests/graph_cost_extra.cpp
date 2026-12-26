#include "tests/test.hpp"
#include "algo/graph/integer_cost_flow.hpp"
#include "algo/graph/min_cost_flow.hpp"
#include "algo/graph/bounded_cost_flow.hpp"
constexpr int H = 1e9;
using Network = vector<array<int, 5>>;
// 每条边独立枚举最终流量，保留每个净流量下费用最小的可行解。
static map<int, i128> brute(int n, const Network& e, int s, int t,
                            const vector<int>& initial = {})
{
  vector<int> b(n + 1);
  map<int, i128> best;
  auto dfs = [&](auto&& self, int i, i128 cost) -> void
  {
    if (i == ssize(e))
    {
      for (int u = 1; u <= n; ++u)
        if (u != s && u != t && b[u]) return;
      auto [it, add] = best.try_emplace(b[s], cost);
      if (!add) it->second = min(it->second, cost);
      return;
    }
    auto [u, v, l, h, w] = e[i];
    for (int x = l; x <= h; ++x)
    {
      int delta = x - (initial.empty() ? 0 : initial[i + 1]);
      b[u] += delta;
      b[v] -= delta;
      self(self, i + 1, cost + i128(delta) * w);
      b[v] += delta;
      b[u] -= delta;
    }
  };
  dfs(dfs, 0, 0);
  return best;
}
static void witness(int n, const Network& e, int s, int t, int q, i128 cost,
                    const vector<int>& x, const vector<int>& old = {})
{
  CHECK(ssize(x) == ssize(e) + 1);
  vector<int> b(n + 1);
  for (int i = 0; i < ssize(e); ++i)
  {
    auto [u, v, l, h, w] = e[i];
    int f = x[i + 1];
    CHECK(l <= f && f <= h);
    if (!old.empty()) f -= old[i + 1];
    cost -= i128(f) * w;
    b[u] += f;
    b[v] -= f;
  }
  b[s] -= q;
  b[t] += q;
  CHECK(cost == 0 && ranges::all_of(b, [](int z) { return z == 0; }));
}
// 当前残量图用 Floyd 独立判可达负环。不可达区域不能改变流量。
static optional<pair<int, i128>> oracle(int n, Network e, int s, int t, int q,
                                        const vector<int>& x)
{
  if (q <= 0 || s == t) return pair{0LL, i128(0)};
  constexpr i128 inf = i128(1) << 100;
  vector<vector<i128>> d(n + 1, vector<i128>(n + 1, inf));
  for (int i = 1; i <= n; ++i) d[i][i] = 0;
  for (int i = 0; i < ssize(e); ++i)
  {
    auto [u, v, l, h, w] = e[i];
    if (x[i + 1] < h) d[u][v] = min(d[u][v], i128(w));
    if (x[i + 1] > l) d[v][u] = min(d[v][u], -i128(w));
  }
  for (int k = 1; k <= n; ++k)
    for (int i = 1; i <= n; ++i)
      if (d[i][k] < inf)
        for (int j = 1; j <= n; ++j)
          if (d[k][j] < inf) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
  for (int i = 1; i <= n; ++i)
    if (d[s][i] < inf && d[i][i] < 0) return nullopt;
  for (int i = 0; i < ssize(e); ++i)
  {
    auto& [u, v, l, h, w] = e[i];
    if (d[s][u] == inf) h = x[i + 1];
    if (d[s][v] == inf) l = x[i + 1];
  }
  auto best = brute(n, e, s, t, x);
  return *prev(best.upper_bound(q));
}
static void costs(mt19937_64& rng)
{
  int n = rnd(rng, 2, 6), m = rnd(rng, 0, 8);
  Network e;
  bool extreme = rng() % 8 == 0, free = rng() % 2;
  vector<int> p(n + 1);
  for (int& x : p) x = rnd(rng, -8, 8);
  for (int i = 0; i < m; ++i)
  {
    int u = rnd(rng, 1, n), v = rnd(rng, 1, n), w;
    if (extreme) w = rng() % 2 ? -H : H;
    else if (free) w = p[u] - p[v] + rnd(rng, 0, 2);
    else w = rnd(rng, -3, 3);
    e.push_back({u, v, 0, rnd(rng, 0, 2), w});
  }
  int s = rnd(rng, 1, n), t = rnd(rng, 1, n);
  if (s == t) t = t % n + 1;
  vector<array<int, 3>> queries{
      {s, t, rnd(rng, -1, 4)}, {s, t, 7}, {t, s, 3}, {rnd(rng, 1, n), rnd(rng, 1, n), 5}};
  record_case(n, e, queries);
  auto apply = [&]<template <class> class T>()
  {
    auto run = [&]<class C>()
    {
      constexpr bool real = is_floating_point_v<C>;
      if (real && extreme) return;
      T<C> f(n);
      vector<int> x(m + 1);
      int id = 0;
      for (auto [u, v, l, h, w] : e)
      {
        if constexpr (real) CHECK(f.add_edge(u, v, h, w / 4.0L) == ++id);
        else CHECK(f.add_edge(u, v, h, w) == ++id);
      }
      for (auto [a, b, q] : queries)
      {
        auto expected = oracle(n, e, a, b, q, x);
        auto result = f.send(a, b, q);
        CHECK(bool(result) == bool(expected));
        vector<int> y(m + 1);
        for (int i = 1; i <= m; ++i) y[i] = f.flow(i);
        if (!result)
        {
          CHECK(x == y);
          continue;
        }
        CHECK(result->first == expected->first);
        if constexpr (real) CHECK(result->second * 4 == expected->second);
        else CHECK(result->second == expected->second);
        witness(n, e, a, b, result->first, expected->second, y, x);
        x = move(y);
      }
    };
    run.template operator()<int>();
    run.template operator()<long double>();
    run.template operator()<double>();
  };
  apply.template operator()<MinCostFlow>();
}
static void circulation(mt19937_64& rng)
{
  int n = rnd(rng, 2, 6), m = rnd(rng, 0, 8);
  int s = rnd(rng, 1, n), t = rnd(rng, 1, n);
  if (t == s) s = s % n + 1;
  Network e;
  for (int i = 0; i < m; ++i)
  {
    int w = rnd(rng, -3, 3), l = rnd(rng, 0, 1);
    if (rng() % 4 == 0) w = rng() % 2 ? 1000000000 : -1000000000;
    e.push_back({rnd(rng, 1, n), rnd(rng, 1, n), l, l + rnd(rng, 0, 2), w});
  }
  record_case(n, s, t, e);
  auto best = brute(n, e, s, t);
  auto apply = [&](auto solve)
  {
    for (int q = -3; q <= 3; ++q)
    {
      auto a = solve(n, e, s, t, q);
      CHECK(bool(a) == best.contains(q));
      if (!a) continue;
      CHECK(a->first == best[q]);
      witness(n, e, s, t, q, best[q], a->second);
    }
  };
  apply(bounded_cost_flow);
}
constexpr int hi = H, lo = -H;
static void extremes()
{
  using T = MinCostFlow<>;
  {
    T f(2);
    f.add_edge(1, 2, 1, hi);
    f.add_edge(2, 1, 1, 1);
    auto a = f.send(1, 2, 1);
    CHECK(a && a->first == 1 && a->second == hi);
  }
  {
    T f(4);
    f.add_edge(1, 2, 1, -hi);
    f.add_edge(2, 3, 1, -1);
    f.add_edge(3, 1, 1, -1);
    f.add_edge(1, 4, 1, 1);
    CHECK(!f.send(1, 4));
    for (int i = 1; i <= 4; ++i) CHECK(!f.flow(i));
  }
  {
    T f(2);
    int a = f.add_edge(1, 2, 2, -hi), b = f.add_edge(1, 2, 2, hi);
    auto r = f.send(1, 2, 4);
    CHECK(r && r->first == 4 && r->second == 0 && f.flow(a) == 2 && f.flow(b) == 2);
    auto back = f.send(2, 1, 4);
    CHECK(back && back->second == 0 && back->first == 4 && !f.flow(a) && !f.flow(b));
  }
  {
    T f(5);
    f.add_edge(1, 5, 1, 0);
    f.add_edge(1, 2, 2, -hi);
    f.add_edge(2, 3, 2, hi);
    f.add_edge(3, 4, 2, hi);
    f.add_edge(4, 2, 2, 2);
    f.add_edge(4, 5, 2, -hi);
    auto a = f.send(1, 5, 3);
    CHECK(a && a->first == 3 && a->second == 0 && f.flow(5) == 0);
  }
  {
    T f(2, hi);
    f.add_edge(1, 2, 1, hi);
    f.add_edge(1, 2, 1, hi - 1);
    f.add_edge(1, 2, 1, -hi);
    auto a = f.send(1, 2, 1);
    CHECK(a && a->first == 1 && a->second == -hi);
  }
  {
    T f(3);

    int id = f.add_edge(1, 2, 1, lo);
    auto a = f.send(1, 2, 1);
    CHECK(a && a->first == 1 && a->second == lo && f.flow(id) == 1);
    f.add_edge(3, 2, 1, lo);
    auto b = f.send(3, 1, 1);
    CHECK(b && b->first == 1 && b->second == 0 && f.flow(id) == 0);
  }
}
// 下面的单价都是二进制下的有限小数，double 能准确存，所以可以判相等。
static void check_real()
{
  static_assert(is_same_v<RealCostFlow, MinCostFlow<long double>>);
  using F = RealCostFlow;
  CHECK(F(1).eps == (long double)1e-9 && MinCostFlow<>(1).eps == 0);
  {
    // 差 0.001 要分得开，差 1e-12 当成一样，先加的边不换。
    F a(2);
    a.add_edge(1, 2, 1, 0.5L);
    a.add_edge(1, 2, 1, 0.499L);
    CHECK(a.send(1, 2, 1) && !a.flow(1) && a.flow(2) == 1);
    F b(2);
    b.add_edge(1, 2, 1, 0.5L);
    b.add_edge(1, 2, 1, 0.5L - 1e-12L);
    CHECK(b.send(1, 2, 1) && b.flow(1) == 1 && !b.flow(2));
  }
  {
    // 0.1 + 0.2 与 0.3 存进去略有差别，两条路要当成同价。
    // 第一轮送一条，第二轮把剩下的一起送完，总费用 0.9。
    F a(3);
    a.add_edge(1, 2, 2, 0.1L);
    a.add_edge(2, 3, 2, 0.2L);
    a.add_edge(1, 3, 1, 0.3L);
    auto z = a.send(1, 3);
    CHECK(z && z->first == 3 && abs(z->second - 0.9L) < 1e-15L);
  }
  for (long double e : {nextafterl(1.L, 0.L), 1.L, 2.L, 1e18L})
  {
    // 早到的边价格高一，恰好等于阈值时不改前驱。
    F a(2, e);
    a.add_edge(1, 2, 1, 0);
    a.add_edge(1, 2, 1, -1);
    auto f = a.send(1, 2, 1);
    CHECK(f && f->first == 1 && f->second == (e < 1 ? -1 : 0));
    CHECK(a.flow(1) == (e >= 1) && a.flow(2) == (e < 1));
    CHECK(a.send(2, 1, 0) == pair{0LL, 0.L});
    CHECK(a.send(1, 1, 1) == pair{0LL, 0.L});
  }
  // 单价到 1e9，小数部分仍要算对。
  long double u = 1, mx = 1e9, hi = mx - u;
  {
    long double x = mx / 4 + 0.125L;
    F neg(2);
    neg.add_edge(1, 2, 1, -mx);
    neg.add_edge(1, 2, 3, x);
    auto a = neg.send(1, 2, 4);
    CHECK(a && a->first == 4 && a->second == 3 * x - mx);
    CHECK(neg.flow(1) == 1 && neg.flow(2) == 3);
  }
  {
    F loop(2);
    loop.add_edge(1, 1, 1, -mx);
    loop.add_edge(1, 2, 1, -mx);
    CHECK(!loop.send(1, 2, 1));
  }
  {
    // 绕路比直达只便宜 1/1024，也要选绕路。
    F close(5);
    close.add_edge(1, 5, 1, mx);
    close.add_edge(1, 2, 1, hi);
    close.add_edge(2, 3, 1, -u / 2);
    close.add_edge(3, 4, 1, -0x1p-10L);
    close.add_edge(4, 5, 1, 1.5L * u);
    auto a = close.send(1, 5, 1);
    CHECK(a && a->first == 1 && a->second == mx - 0x1p-10L && close.flow(1) == 0 &&
          close.flow(5) == 1);
  }
  for (int sign : {-1, 1})
  {
    F circle(3);
    circle.add_edge(1, 2, 1, sign * mx);
    circle.add_edge(2, 3, 1, -sign);
    circle.add_edge(3, 1, 1, sign * mx);
    auto ret = circle.send(1, 3, 1);
    if (sign < 0) CHECK(!ret);
    else CHECK(ret && ret->first == 1 && ret->second == hi);
    F direct(4);
    direct.add_edge(1, 2, 1, sign * hi);
    direct.add_edge(2, 3, 1, -sign * u / 2);
    direct.add_edge(3, 4, 1, -sign * mx);
    auto z = direct.send(1, 4, 1);
    CHECK(z && z->first == 1 && z->second == -sign * 1.5L * u);
    F parallel(4, sign < 0 ? mx : 0);
    parallel.add_edge(1, 4, 1, -sign * 1.5L * u);
    parallel.add_edge(1, 2, 1, sign * hi);
    parallel.add_edge(2, 3, 1, -sign * u / 2);
    parallel.add_edge(3, 4, 1, 0);
    z = parallel.send(1, 4, 1);
    CHECK(z && z->first == 1 && z->second == -sign * 1.5L * u && parallel.flow(1) == 1);
  }
  {
    int k = H;
    F many(4);
    many.add_edge(1, 2, k, hi);
    many.add_edge(2, 3, k, -u / 2);
    many.add_edge(3, 4, k, -hi + 4 * u);
    auto z = many.send(1, 4, k);
    CHECK(z && z->first == k && z->second == 3.5L * u * k);
  }
  // 单价差只有 d。eps 取 d 的四分之一，仍要选对路，不能误报负环。
  for (int e : {-10, -20, -40, -80, -220})
  {
    long double d = ldexpl(1.L, e);
    for (int split : {0, 1})
    {
      F f(5, d / 4);
      f.add_edge(1, 2, 1, 0);
      f.add_edge(1, 3, 1, 0);
      f.add_edge(2, 5, 1, 3 * d);
      f.add_edge(2, 4, 1, d);
      f.add_edge(3, 4, 1, 0);
      f.add_edge(4, 5, 1, d);
      auto a = f.send(1, 5, 2 - split);
      CHECK(a && a->first == 2 - split && a->second == (split ? d : 4 * d));
      if (split)
      {
        auto b = f.send(1, 5, 1);
        CHECK(b && b->first == 1 && b->second == 3 * d);
      }
      CHECK(f.flow(3) == 1 && f.flow(4) == 0 && f.flow(5) == 1);
    }
  }
  {
    F f(2, 1e-12L);
    f.add_edge(1, 2, 1, 1e-13L);
    f.add_edge(1, 2, 1, 0);
    auto a = f.send(1, 2, 1);
    CHECK(a && a->first == 1 && a->second == 1e-13L);
  }
  // 大单价来回抵消成 0 的环不是负环，剩下的小数不能丢。
  // 和不超过 2^51，double 也不会舍入。
  for (int e : {10, 20, 30, 40})
  {
    long double a = ldexpl(1.L, e);
    for (int n : {3, 4, 8, 11})
      for (long double x : {-1.L, 1.L, 3.25L, -9.5L})
      {
        F f(n, 0);
        f.add_edge(1, 2, 1, x);
        f.add_edge(2, 3, 1, a);
        f.add_edge(3, 2, 1, -a);
        auto v = f.send(1, 2);
        CHECK(v && v->first == 1 && v->second == x);
        CHECK(!f.flow(2) && !f.flow(3));
      }
    for (int i = 0; i < 13; ++i)
    {
      F g(11, 0);
      g.add_edge(1, 2, 1, 3 + i);
      g.add_edge(2, 3, 1, a);
      g.add_edge(3, 4, 1, a * 1024);
      g.add_edge(4, 5, 1, -a);
      g.add_edge(5, 2, 1, -a * 1024);
      auto v = g.send(1, 2);
      CHECK(v && v->first == 1 && v->second == 3 + i);
    }
    for (int i = 0; i < 6; ++i)
    {
      F g(9, 0);
      long double b = ldexpl(a, -e / 2);
      g.add_edge(1, 2, 1, i + 1);
      g.add_edge(2, 3, 1, b);
      g.add_edge(3, 4, 1, a);
      g.add_edge(4, 5, 1, -a);
      g.add_edge(5, 2, 1, -b);
      auto t = g.send(1, 2);
      CHECK(t && t->first == 1 && t->second == i + 1);
    }
    {
      F f(4);
      f.add_edge(1, 2, 1, a);
      f.add_edge(2, 3, 1, 1);
      f.add_edge(3, 4, 1, -a);
      auto v = f.send(1, 4);
      CHECK(v && v->first == 1 && v->second == 1);
    }
  }

  // 两批流量各 1e9 份，费用几乎抵消，剩下 -q/1024。
  int q = H;
  F f(2);
  f.add_edge(1, 2, q, -(1 + 0x1p-10L));
  f.add_edge(1, 2, q, 1);
  auto z = f.send(1, 2, 2 * q);
  CHECK(z && z->first == 2 * q && z->second == -q * 0x1p-10L);
  for (int len = 1; len <= 10; len++)
  {
    F g(2 * len + 2, 0);
    g.add_edge(1, 2, 1, 1);
    for (int i = 0; i < len; i++) g.add_edge(i + 2, i + 3, 1, ldexpl(1.L, 4 * (i + 1)));
    for (int i = 0; i < len; i++)
      g.add_edge(i + 2 + len, i + 3 + len, 1, -ldexpl(1.L, 4 * (i + 1)));
    auto a = g.send(1, 2 * len + 2, 1);
    CHECK(a && a->first == 1 && a->second == 1);
    g.add_edge(1, 2 * len + 2, 1, 0);
    CHECK(!g.send(1, 2 * len + 2, 1));
  }
}

void test()
{
  extremes();
  check_real();
  {
    // 两条平行边都必须流满。单价差小于 eps，费用仍应按实际流量计算。
    RealCostFlow f(2);
    f.add_edge(1, 2, 1, 0);
    f.add_edge(1, 2, H, 0x1p-30L);
    auto a = f.send(1, 2);
    CHECK(a && a->first == H + 1 && a->second == H * 0x1p-30L);
  }
  {
    // 单价和容量至多 1e9，单批费用达到正负 1e19，最终费用正好为 0。
    MinCostFlow<> f(20);
    for (int j : {0, 9})
    {
      int u = 1;
      for (int i = 2; i <= 11; ++i)
      {
        int v = i == 11 ? 20 : i + j;
        f.add_edge(u, v, H, j ? H : -H);
        u = v;
      }
    }
    auto a = f.send(1, 20);
    CHECK(a && a->first == 2 * H && a->second == 0);
  }
  MinCostFlow<> f(7);
  for (int i = 1; i < 7; ++i) f.add_edge(i, i + 1, H, i <= 3 ? H : -H);
  auto a = f.send(1, 7);
  CHECK(a && a->first == H && a->second == 0);
  MinCostFlow<> g(2);
  g.add_edge(1, 2, 1, H);
  auto z = g.send(1, 2, 1);
  CHECK(z && z->first == 1 && z->second == H);
  stress("graph_cost_residual", costs);
  stress("graph_cost_signed", circulation);
}
