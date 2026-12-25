#include "tests/test.hpp"
#include "algo/graph/chordal.hpp"

namespace
{
using Edges = vector<array<int, 2>>;
using Matrix = vector<vector<char>>;

Matrix matrix(int n, const Edges& e)
{
  Matrix g(n + 1, vector<char>(n + 1));
  for (auto [u, v] : e)
    if (u != v) g[u][v] = g[v][u] = 1;
  return g;
}

// 按定义检查：每个点排在它后面的邻居两两相邻。
bool perfect(int n, const Matrix& g, const vector<int>& order)
{
  for (int i = 1; i <= n; ++i)
    for (int j = i + 1; j <= n; ++j)
      for (int k = j + 1; k <= n; ++k)
      {
        int u = order[i], v = order[j], w = order[k];
        if (g[u][v] && g[u][w] && !g[v][w]) return false;
      }
  return true;
}

// 找长度至少为 4 且没有弦的环：选出的点恰好各有两个邻居，并且连通。
bool has_hole(int n, const Matrix& g)
{
  for (int s = 0; s < 1LL << n; ++s)
  {
    if (popcount((u64)s) < 4) continue;
    vector<int> a(n + 1);
    bool two = true;
    for (int u = 1; u <= n; ++u)
      for (int v = 1; v <= n; ++v)
        if (g[u][v] && (s >> (u - 1) & 1) && (s >> (v - 1) & 1)) a[u] |= 1LL << (v - 1);
    for (int u = 1; u <= n; ++u)
      if ((s >> (u - 1) & 1) && popcount((u64)a[u]) != 2) two = false;
    if (!two) continue;
    int seen = s & -s;
    for (int i = 0; i < n; ++i)
      for (int u = 1; u <= n; ++u)
        if (seen >> (u - 1) & 1) seen |= a[u];
    if (seen == s) return true;
  }
  return false;
}

// 状压求最少颜色数。
int chromatic(int n, const Matrix& g)
{
  vector<int> dp(1LL << n, n);
  dp[0] = 0;
  for (int s = 1; s < 1LL << n; ++s)
    for (int t = s; t; t = (t - 1) & s)
    {
      bool ok = true;
      for (int u = 1; u <= n; ++u)
        for (int v = 1; v < u; ++v)
          if (g[u][v] && (t >> (u - 1) & 1) && (t >> (v - 1) & 1)) ok = false;
      if (ok) dp[s] = min(dp[s], dp[s ^ t] + 1);
    }
  return dp.back();
}

// 不断删掉一个邻居两两相邻的点，能删完就是弦图。
bool eliminate(int n, const Matrix& g)
{
  vector<char> dead(n + 1);
  for (int round = 1; round <= n; ++round)
  {
    int x = 0;
    for (int u = 1; u <= n && !x; ++u)
    {
      if (dead[u]) continue;
      bool ok = true;
      for (int v = 1; v <= n; ++v)
        for (int w = 1; w < v; ++w)
          if (!dead[v] && !dead[w] && g[u][v] && g[u][w] && !g[v][w]) ok = false;
      if (ok) x = u;
    }
    if (!x) return false;
    dead[x] = 1;
  }
  return true;
}

// 检查答案的形式，并核对是否是弦图。
ChordalGraph checked(int n, const Edges& e, const Matrix& g, bool expected)
{
  ChordalGraph c(n, e);
  CHECK(c.ok == expected);
  CHECK(ssize(c.order) == n + 1 && ssize(c.color) == n + 1);
  vector<int> count(n + 1);
  for (int i = 1; i <= n; ++i) ++count[c.order[i]];
  for (int v = 1; v <= n; ++v)
  {
    CHECK(count[v] == 1);
    CHECK(c.color[v] >= 1 && c.color[v] <= c.colors);
    for (int u = 1; u < v; ++u) CHECK(!g[u][v] || c.color[u] != c.color[v]);
  }
  CHECK(c.colors == *max_element(c.color.begin(), c.color.end()));
  CHECK(perfect(n, g, c.order) == expected);
  return c;
}

void small(int n, const Edges& e)
{
  auto g = matrix(n, e);
  auto c = checked(n, e, g, !has_hole(n, g));
  if (!c.ok) return;
  CHECK(c.colors == chromatic(n, g));
  // 按说明里的做法，从前往后贪心选互不相邻的点，个数应当最多。
  int chosen = 0, best = 0;
  auto bad = [&](int s, int v)
  {
    for (int u = 1; u <= n; ++u)
      if ((s >> (u - 1) & 1) && g[u][v]) return true;
    return false;
  };
  for (int i = 1; i <= n; ++i)
    if (!bad(chosen, c.order[i])) chosen |= 1LL << (c.order[i] - 1);
  for (int s = 0; s < 1LL << n; ++s)
  {
    bool ok = true;
    for (int v = 1; v <= n; ++v)
      if ((s >> (v - 1) & 1) && bad(s, v)) ok = false;
    if (ok) best = max<int>(best, popcount((u64)s));
  }
  CHECK(popcount((u64)chosen) == best);
}
} // namespace

void test()
{
  small(0, {});
  small(1, {});
  small(1, {{1, 1}});
  small(2, {{1, 2}, {2, 1}, {1, 2}, {2, 2}});
  CHECK(!ChordalGraph(4, {{1, 2}, {2, 3}, {3, 4}, {4, 1}}).ok);
  CHECK(ChordalGraph(4, {{1, 2}, {2, 3}, {3, 4}, {4, 1}, {1, 3}}).colors == 3);
  // 5 个点以内的图全部枚举。
  for (int n = 2; n <= 5; ++n)
  {
    Edges all;
    for (int u = 1; u <= n; ++u)
      for (int v = u + 1; v <= n; ++v) all.push_back({u, v});
    for (int s = 0; s < 1LL << ssize(all); ++s)
    {
      Edges e;
      for (int i = 0; i < ssize(all); ++i)
        if (s >> i & 1) e.push_back(all[i]);
      small(n, e);
    }
  }
  {
    // 长链、长环和大完全图。
    int n = 100000;
    Edges e;
    for (int i = 2; i <= n; ++i) e.push_back({i - 1, i});
    ChordalGraph path(n, e);
    CHECK(path.ok && path.colors == 2);
    e.push_back({n, 1});
    CHECK(!ChordalGraph(n, e).ok);
    // 星形图，中心的邻居特别多。
    e.clear();
    for (int i = 1; i < n; ++i) e.push_back({n, i});
    ChordalGraph star(n, e);
    CHECK(star.ok && star.colors == 2);
    e.clear();
    for (int u = 1; u <= 500; ++u)
      for (int v = 1; v < u; ++v) e.push_back({u, v});
    ChordalGraph clique(500, e);
    CHECK(clique.ok && clique.colors == 500);
  }
  stress("graph_chordal_small",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 7), m = rnd(rng, 0, 20);
           Edges e;
           for (int i = 0; i < m; ++i) e.push_back({rnd(rng, 1, n), rnd(rng, 1, n)});
           record_case(n, e);
           small(n, e);
         });
  stress("graph_chordal_large",
         [](mt19937_64& rng)
         {
           // 每个新点连向旧点 u 和 u 的一部分旧邻居，得到的一定是弦图。
           int n = rnd(rng, 1, 25), keep = rnd(rng, 0, 4), best = 1;
           vector<int> id(n + 1);
           iota(id.begin(), id.end(), 0);
           shuffle(id.begin() + 1, id.end(), rng);
           vector<vector<int>> a(n + 1);
           Edges e;
           for (int v = 2; v <= n; ++v)
           {
             if (!rnd(rng, 0, 9)) continue;
             int u = rnd(rng, 1, v - 1);
             for (int x : a[u])
               if (rnd(rng, 0, 4) <= keep) a[v].push_back(x);
             a[v].push_back(u);
             best = max<int>(best, ssize(a[v]) + 1);
             for (int x : a[v]) e.push_back({id[v], id[x]});
           }
           shuffle(e.begin(), e.end(), rng);
           record_case(n, e);
           CHECK(checked(n, e, matrix(n, e), true).colors == best);
           // 再随便加几条边，可能就不是弦图了。
           for (int i = rnd(rng, 1, 3); i; --i)
             e.push_back({rnd(rng, 1, n), rnd(rng, 1, n)});
           record_case(e);
           auto g = matrix(n, e);
           checked(n, e, g, eliminate(n, g));
         });
}
