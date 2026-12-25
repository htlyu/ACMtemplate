#include "tests/test.hpp"
#include "algo/graph/weighted_general_matching.hpp"
using WeightedEdges = vector<array<int, 3>>;

// 检查搭档互相对应、确实有正权边、权值和等于 weight。
static int solve_valid(int n, const WeightedEdges& e)
{
  WeightedGeneralMatching f(n, e);
  CHECK(ssize(f.mate) == n + 1);
  map<array<int, 2>, int> w;
  for (auto [u, v, c] : e)
    if (u != v) w[{min(u, v), max(u, v)}] = max(w[{min(u, v), max(u, v)}], c);
  int sum = 0;
  for (int u = 1; u <= n; ++u)
  {
    int v = f.mate[u];
    if (!v) continue;
    CHECK(1 <= v && v <= n && u != v && f.mate[v] == u);
    int c = w[{min(u, v), max(u, v)}];
    CHECK(c > 0);
    if (u < v) sum += c;
  }
  CHECK(sum == f.weight);
  return sum;
}

// 小图：best[s] 是只用点集 s 时的最大边权和。
static void check_small(int n, const WeightedEdges& e)
{
  vector w(n, vector<int>(n));
  vector<int> best(1LL << n);
  for (auto [u, v, c] : e)
    if (u != v) w[u - 1][v - 1] = w[v - 1][u - 1] = max(w[u - 1][v - 1], c);
  for (int s = 1; s < ssize(best); ++s)
  {
    int u = countr_zero((u64)s), t = s & (s - 1);
    best[s] = best[t];
    for (int v = 0; v < n; ++v)
      if (t >> v & 1) best[s] = max(best[s], best[t ^ (1LL << v)] + w[u][v]);
  }
  CHECK(solve_valid(n, e) == best.back());
}

static void brute(mt19937_64& rng)
{
  int n = rnd(rng, 0, 10), top = array{1, 3, 10, 1000000000}[rnd(rng, 0, 3)];
  WeightedEdges e;
  if (n)
    for (int i = rnd(rng, 0, rnd(rng, 0, 1) ? 14 : 50); i; --i)
      e.push_back({rnd(rng, 1, n), rnd(rng, 1, n), rnd(rng, -top / 4, top)});
  record_case(n, e);
  check_small(n, e);
}

// 中等图：先定好答案再造边权。点有价 y，互相嵌套或不相交的奇数点集有价 z。
// 边权不超过两端的 y 加上同时包含两端的 z，则匹配的总权不超过
// 所有 y 之和，再加每个点集的 z*(点数-1)/2。让相邻两点配对取到等号。
static void planted(mt19937_64& rng)
{
  int n = rnd(rng, 1, 40), top = rnd(rng, 0, 1) ? 3 : 1000000;
  vector<array<int, 3>> sets;
  for (int i = rnd(rng, 0, n); i; --i)
  {
    int l = rnd(rng, 1, n), r = l + 2 * rnd(rng, 1, 8), ok = r <= n;
    for (auto [a, b, z] : sets)
      ok &= r < a || b < l || (a <= l && r <= b) || (l <= a && b <= r);
    if (ok) sets.push_back({l, r, rnd(rng, 1, top)});
  }
  vector<int> y(n + 1), p(n + 1);
  int want = 0;
  for (int v = 1; v <= n; ++v)
  {
    y[v] = v == n && n % 2 ? 0 : rnd(rng, 0, 1) * rnd(rng, 1, top);
    want += y[v];
  }
  for (auto [l, r, z] : sets) want += z * (r - l) / 2;
  iota(p.begin(), p.end(), 0);
  shuffle(p.begin() + 1, p.end(), rng);
  WeightedEdges e;
  int dense = rnd(rng, 1, 4), loose = rnd(rng, 0, 2);
  for (int v = 1; v <= n; ++v)
    for (int u = 1; u < v; ++u)
    {
      bool pair = v % 2 == 0 && u == v - 1;
      if (!pair && rnd(rng, 1, 4) > dense) continue;
      int c = y[u] + y[v];
      for (auto [l, r, z] : sets)
        if (l <= u && v <= r) c += z;
      if (!pair) c -= rnd(rng, 0, loose);
      if (rnd(rng, 0, 1)) e.push_back({p[u], p[v], c});
      else e.push_back({p[v], p[u], c});
    }
  shuffle(e.begin(), e.end(), rng);
  record_case(n, e);
  CHECK(solve_valid(n, e) == want);
}

// 每条边加上大数 K，先保证对数最多，再让权值和最大。
// best[s] 是只用点集 s 时的 {对数, 权值和}，没有边的两个点不能配。
static void most_pairs(mt19937_64& rng)
{
  int n = rnd(rng, 1, 9), top = array{2, 30, 1000000000}[rnd(rng, 0, 2)];
  int big = n * top + 1;
  vector w(n, vector<int>(n, -inf));
  WeightedEdges e;
  for (int i = rnd(rng, 0, 3 * n); i; --i)
  {
    int u = rnd(rng, 1, n), v = rnd(rng, 1, n), c = rnd(rng, -top, top);
    if (u == v) continue;
    e.push_back({u, v, c + big});
    w[u - 1][v - 1] = w[v - 1][u - 1] = max(w[u - 1][v - 1], c);
  }
  record_case(n, e);
  vector<array<int, 2>> best(1LL << n);
  for (int s = 1; s < ssize(best); ++s)
  {
    int u = countr_zero((u64)s), t = s & (s - 1);
    best[s] = best[t];
    for (int v = 0; v < n; ++v)
      if (t >> v & 1 && w[u][v] != -inf)
      {
        auto [k, sum] = best[t ^ (1LL << v)];
        best[s] = max(best[s], {k + 1, sum + w[u][v]});
      }
  }
  auto [pairs, sum] = best.back();
  CHECK(solve_valid(n, e) == pairs * big + sum);
}

// 四个点以内，每条边权为 0 到 3 的全部图；五个点时边权为 0 到 2。
static void exhaustive()
{
  for (int n = 2; n <= 5; ++n)
  {
    int k = n == 5 ? 3 : 4, all = 1;
    for (int i = n * (n - 1) / 2; i; --i) all *= k;
    for (int s = 0; s < all; ++s)
    {
      WeightedEdges e;
      int t = s;
      for (int u = 1; u <= n; ++u)
        for (int v = 1; v < u; ++v) e.push_back({u, v, t % k}), t /= k;
      check_small(n, e);
    }
  }
}

void test()
{
  CHECK(solve_valid(0, {}) == 0);
  CHECK(solve_valid(1, {}) == 0);
  // 自环、负权边、零权边都不选，重边取最大的。
  CHECK(solve_valid(1, {{1, 1, 9}}) == 0);
  CHECK(solve_valid(2, {{1, 1, 9}, {1, 2, -3}, {2, 1, 0}}) == 0);
  CHECK(solve_valid(2, {{1, 2, 3}, {2, 1, 7}, {1, 2, 5}}) == 7);
  // 只选中间一条比选两边两条更好。
  CHECK(solve_valid(4, {{1, 2, 2}, {2, 3, 5}, {3, 4, 2}}) == 5);
  // 每条边加上 100 后，先保证条数最多，再比边权。
  CHECK(solve_valid(4, {{1, 2, 102}, {2, 3, 105}, {3, 4, 102}}) == 204);
  // 边权全相同的完全图，奇数个点时有一个轮空。
  for (int n : {6, 7, 60, 61})
  {
    WeightedEdges e;
    for (int u = 1; u <= n; ++u)
      for (int v = 1; v < u; ++v) e.push_back({u, v, 1000000000});
    CHECK(solve_valid(n, e) == n / 2 * 1000000000);
  }
  // 没有边的点夹在中间，编号最大的点也要能配上。
  CHECK(solve_valid(5, {{5, 2, 4}}) == 4);
  // 顶标降到 0 的点让出搭档：先配上的 1-2 要拆掉。
  CHECK(solve_valid(3, {{1, 2, 3}, {2, 3, 4}}) == 4);
  exhaustive();
  stress("graph_weighted_general_matching", brute);
  stress("graph_weighted_general_matching_planted", planted);
  stress("graph_weighted_general_matching_pairs", most_pairs);
}
