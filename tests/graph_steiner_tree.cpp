#include "tests/test.hpp"
#include "algo/graph/distances.hpp"
#include "algo/graph/steiner_tree.hpp"
using SteinerInput = vector<array<int, 3>>;

static int root(vector<int>& fa, int u)
{
  while (fa[u] != u) u = fa[u] = fa[fa[u]];
  return u;
}

// 只用 mask 里的点求最小生成树，连不通返回 inf。e 已按边权排好。
static int spanning_cost(int n, const SteinerInput& e, int mask)
{
  vector<int> fa(n + 1);
  iota(fa.begin(), fa.end(), 0LL);
  int left = popcount((u64)mask) - 1, sum = 0;
  for (auto [u, v, w] : e)
  {
    if (!(mask >> (u - 1) & 1) || !(mask >> (v - 1) & 1)) continue;
    int x = root(fa, u), y = root(fa, v);
    if (x != y) fa[x] = y, sum += w, --left;
  }
  return left ? inf : sum;
}

// 检查代价和方案：选出的边总和等于代价，并且连通 s 里的关键点。
static void check_plan(int n, const SteinerInput& e, const SteinerTree& t, int s,
                       int expected)
{
  CHECK(t.cost(s) == expected);
  auto ids = t.chosen(s);
  if (expected == inf)
  {
    CHECK(ids.empty());
    return;
  }
  vector<int> fa(n + 1);
  iota(fa.begin(), fa.end(), 0LL);
  int sum = 0;
  for (int id : ids)
  {
    CHECK(1 <= id && id <= ssize(e));
    auto [u, v, w] = e[id - 1];
    // 边权为正时不会重复选，也不会成圈。
    CHECK(!w || root(fa, u) != root(fa, v));
    fa[root(fa, u)] = root(fa, v);
    sum += w;
  }
  CHECK(sum == expected);
  int first = countr_zero((u64)s);
  for (int i = 0; i < ssize(t.key); ++i)
    if (s >> i & 1) CHECK(root(fa, t.key[i]) == root(fa, t.key[first]));
}

void test()
{
  // 只有一个关键点，不用选边。
  check_plan(1, {}, SteinerTree(1, {}, {1}), 1, 0);
  check_plan(2, {}, SteinerTree(2, {}, {1, 2}), 3, inf);
  // 同一个点写两遍。
  check_plan(2, {{1, 2, 5}}, SteinerTree(2, {{1, 2, 5}}, {2, 2, 1}), 7, 5);
  // 重边取小的，自环不选。
  SteinerInput e{{1, 1, 1}, {1, 2, 9}, {2, 1, 4}};
  SteinerTree pairs(2, e, {1, 2});
  check_plan(2, e, pairs, 3, 4);
  CHECK(pairs.chosen(3) == vector<int>{3});
  // 借用中间的点 4 更省。
  e = {{1, 4, 2}, {2, 4, 2}, {3, 4, 2}, {1, 2, 3}, {2, 3, 3}};
  SteinerTree star(4, e, {1, 2, 3});
  check_plan(4, e, star, star.all, 6);
  check_plan(4, e, star, 3, 3);
  // 边权 10 的 9 次方的长链，两头和正中间是关键点。
  e.clear();
  for (int i = 1; i < 1001; ++i) e.push_back({i, i + 1, 1000000000});
  check_plan(1001, e, SteinerTree(1001, e, {1001, 1, 501}), 7, 1000000000000);
  // 边权全是 0。
  for (auto& x : e) x[2] = 0;
  check_plan(1001, e, SteinerTree(1001, e, {1001, 1, 501}), 7, 0);

  stress("graph_steiner_tree_small",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 8), m = rnd(rng, 0, 14), kind = rnd(rng, 0, 2);
           int low = kind == 0 ? 0 : 1, top = kind == 2 ? 1000000000 : 4;
           SteinerInput e;
           for (int i = 0; i < m; ++i)
             e.push_back({rnd(rng, 1, n), rnd(rng, 1, n), rnd(rng, low, top)});
           vector<int> key(rnd(rng, 1, 7));
           for (int& u : key) u = rnd(rng, 1, n);
           record_case(n, e, key);
           // 枚举树上有哪些点，每种求一次最小生成树。
           auto sorted = e;
           ranges::sort(sorted, {}, [](auto& x) { return x[2]; });
           vector<int> tree(1LL << n, inf);
           for (int mask = 1; mask < ssize(tree); ++mask)
             tree[mask] = spanning_cost(n, sorted, mask);
           SteinerTree t(n, e, key);
           CHECK(t.all == (1LL << key.size()) - 1);
           for (int s = 1; s <= t.all; ++s)
           {
             int need = 0, best = inf;
             for (int i = 0; i < ssize(key); ++i)
               if (s >> i & 1) need |= 1LL << (key[i] - 1);
             for (int mask = 1; mask < ssize(tree); ++mask)
               if ((mask & need) == need) best = min(best, tree[mask]);
             check_plan(n, e, t, s, best);
           }
         });
  stress("graph_steiner_tree_medium",
         [](mt19937_64& rng)
         {
           // 两个关键点就是最短路，三个关键点枚举会合的点。
           int n = rnd(rng, 3, 60), m = rnd(rng, n / 2, 3 * n);
           SteinerInput e;
           for (int i = 0; i < m; ++i)
             e.push_back({rnd(rng, 1, n), rnd(rng, 1, n), rnd(rng, 0, 30)});
           vector<int> key{rnd(rng, 1, n), rnd(rng, 1, n), rnd(rng, 1, n)};
           record_case(n, e, key);
           auto g = weighted_graph(n, e, true);
           vector<vector<int>> d;
           for (int u : key) d.push_back(distances(g, u));
           SteinerTree t(n, e, key);
           check_plan(n, e, t, 3, d[0][key[1]]);
           check_plan(n, e, t, 5, d[0][key[2]]);
           check_plan(n, e, t, 6, d[1][key[2]]);
           int best = inf;
           for (int v = 1; v <= n; ++v)
             if (max({d[0][v], d[1][v], d[2][v]}) < inf)
               best = min(best, d[0][v] + d[1][v] + d[2][v]);
           check_plan(n, e, t, 7, best);
         });
}
