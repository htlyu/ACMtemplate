#include "tests/test.hpp"
#include "algo/data_structure/path_distinct.hpp"
#include "algo/data_structure/path_distinct_fast.hpp"
#include "algo/data_structure/tree_mo.hpp"
#include "algo/data_structure/tree_mo_fast.hpp"
#include "algo/tree/cartesian_tree.hpp"
#include "algo/tree/cartesian_tree_fast.hpp"
#include "algo/tree/hld.hpp"
#include "algo/tree/hld_fast.hpp"
#include "algo/tree/subtree_modes.hpp"
#include "algo/tree/subtree_modes_fast.hpp"
#include "algo/tree/virtual_colors.hpp"
#include "algo/tree/virtual_colors_fast.hpp"
#include "algo/tree/virtual_cut.hpp"
#include "algo/tree/virtual_cut_fast.hpp"
#include "algo/tree/virtual_tree.hpp"
#include "algo/tree/virtual_tree_fast.hpp"

// 随机树：链、菊花、浅树、深树、完全二叉树都会出现，编号再打乱。
vector<vector<int>> shape(mt19937_64& rng, int n)
{
  int kind = rnd(rng, 0, 4);
  vector<int> id(n + 1);
  iota(id.begin(), id.end(), 0LL);
  if (rnd(rng, 0, 1)) shuffle(id.begin() + 1, id.end(), rng);
  vector<vector<int>> g(n + 1);
  vector<int> fa(n + 1);
  for (int u = 2; u <= n; ++u)
  {
    int p = u - 1;
    if (kind == 1) p = 1;
    if (kind == 2) p = rnd(rng, 1, u - 1);
    if (kind == 3) p = rnd(rng, max<int>(1, u - 3), u - 1);
    if (kind == 4) p = u / 2;
    fa[u] = p;
    g[id[u]].push_back(id[p]);
    g[id[p]].push_back(id[u]);
  }
  record_case(n, kind, id, fa);
  return g;
}

vector<int> points(mt19937_64& rng, int n, int m)
{
  vector<int> a(m);
  for (int& u : a) u = rnd(rng, 1, n);
  return a;
}

void test_hld(mt19937_64& rng)
{
  int n = rnd(rng, 1, 40), root = rnd(rng, 1, n);
  auto g = shape(rng, n);
  Hld a(g, root);
  fast::Hld b(g, root);
  CHECK(a.n == b.n && a.root == b.root && a.parent == b.parent && a.depth == b.depth);
  CHECK(a.size == b.size && a.heavy == b.heavy && a.top == b.top);
  for (int u = 1; u <= n; ++u)
  {
    CHECK(b.rev[b.in[u]] == u && b.out[u] == b.in[u] + b.size[u] - 1);
    if (int p = b.parent[u]) CHECK(b.in[p] < b.in[u] && b.out[u] <= b.out[p]);
    if (int v = b.heavy[u]) CHECK(b.in[v] == b.in[u] + 1);
  }
  for (int q = 0; q < 20; ++q)
  {
    int u = rnd(rng, 1, n), v = rnd(rng, 1, n), k = rnd(rng, 0, n);
    CHECK(a.lca(u, v) == b.lca(u, v) && a.is_ancestor(u, v) == b.is_ancestor(u, v));
    CHECK(a.kth_ancestor(u, k) == b.kth_ancestor(u, k));
    auto ok = [&](int x) { return a.depth[x] >= k; };
    CHECK(a.highest_ancestor(u, ok) == b.highest_ancestor(u, ok));
    // 两边编号不同，所以比较路径上的原点。
    for (bool edges : {false, true})
    {
      vector<int> x, y;
      auto collect = [&](const auto& h, vector<int>& to)
      {
        return [&](int l, int r)
        {
          CHECK(l <= r);
          for (int i = l; i <= r; ++i) to.push_back(h.rev[i]);
        };
      };
      CHECK(a.path(u, v, collect(a, x), edges) == b.path(u, v, collect(b, y), edges));
      ranges::sort(x);
      ranges::sort(y);
      CHECK(x == y);
    }
  }
}

void test_mo(mt19937_64& rng)
{
  // 点多问少、点少问多都要有，排序时的分桶宽度才会不同。
  int n = rnd(rng, 1, rnd(rng, 0, 1) ? 80 : 6);
  int m = rnd(rng, 0, rnd(rng, 0, 1) ? 80 : 3), root = rnd(rng, 1, n);
  auto g = shape(rng, n);
  Hld a(g, root);
  fast::Hld b(g, root);
  vector<pair<int, int>> q(m);
  for (auto& [u, v] : q) u = rnd(rng, 1, n), v = rnd(rng, 1, n);
  int lim = array{1, 3, 1000000000}[rnd(rng, 0, 2)];
  vector<int> color(n + 1);
  // 第 0 格只占位，放什么都不该影响答案。
  for (int& c : color) c = rnd(rng, -lim, lim);
  record_case(root, q, color);
  CHECK(path_distinct(a, color, q) == fast::path_distinct(b, color, q));
  // 用随机权的异或当答案，能认出选中的是哪些点。
  vector<int> key(n + 1);
  for (int& x : key) x = rng() >> 1;
  int s = 0, t = 0;
  auto x = tree_mo(a, q, [&](int u) { s ^= key[u]; }, [&] { return s; });
  auto y = fast::tree_mo(b, q, [&](int u) { t ^= key[u]; }, [&] { return t; });
  CHECK(x == y);
}

void test_modes(mt19937_64& rng)
{
  int n = rnd(rng, 1, 60), kind = rnd(rng, 0, 4), k = rnd(rng, 1, n);
  auto g = shape(rng, n);
  vector<int> color(n + 1);
  // 第 0 格只占位，也填上，常会和别的点同色。
  for (int& c : color)
  {
    if (kind == 0) c = rnd(rng, 0, k);
    if (kind == 1) c = rnd(rng, -2, 2);
    if (kind == 2) c = rnd(rng, 0, 1) ? 1000000000 : -1000000000;
    // 余数相同的不同颜色，一定会撞进同一个桶。
    if (kind == 3) c = rnd(rng, 0, 5) * ((n - 1) | 1);
    if (kind == 4) c = rnd(rng, -1000000000, 1000000000);
  }
  int root = rnd(rng, 1, n);
  record_case(root, color);
  CHECK(subtree_modes(Hld(g, root), color) ==
        fast::subtree_modes(fast::Hld(g, root), color));
}

void test_virtual(mt19937_64& rng)
{
  int n = rnd(rng, 1, 40), root = rnd(rng, 1, n);
  auto g = shape(rng, n);
  Hld a(g, root);
  fast::Hld b(g, root);
  auto keys = points(rng, n, rnd(rng, 0, 20));
  record_case(root, keys);
  VirtualTree s(a, keys);
  fast::VirtualTree t(b, keys);
  CHECK(s.node.size() == t.node.size() && s.parent.size() == t.parent.size());
  CHECK(t.id.size() == keys.size() && t.node[1] == root && t.parent[1] == 0);
  for (int i = 0; i < ssize(keys); ++i) CHECK(t.node[t.id[i]] == keys[i]);
  // 局部编号可以不同，点集和原编号下的父亲必须相同。
  for (int u = 1; u <= n; ++u)
  {
    int i = s.index(a, u), j = t.index(b, u);
    CHECK(!i == !j);
    if (!i) continue;
    CHECK(t.node[j] == u && t.parent[j] < j);
    CHECK(s.node[s.parent[i]] == t.node[t.parent[j]]);
  }

  int lim = array{1, 20, 1000000000}[rnd(rng, 0, 2)];
  vector<int> order(n), cost(n + 1);
  for (int i = 1; i <= n; ++i) order[a.in[i] - 1] = i;
  for (int u : order)
    if (u != root)
    {
      int w = rnd(rng, 0, lim), p = a.parent[u];
      cost[u] = p == root ? w : min(cost[p], w);
    }
  // 占位格和根的费用不该用到，放个很小的数。
  cost[0] = cost[root] = -1;
  record_case(cost);
  if (rnd(rng, 0, 3)) erase(keys, root);
  CHECK(virtual_cut(a, cost, keys) == fast::virtual_cut(b, cost, keys));

  shuffle(order.begin(), order.end(), rng);
  vector<array<int, 2>> starts(rnd(rng, 0, min<int>(n, 12)));
  int fastest = array{1, 4, 1000000000}[rnd(rng, 0, 2)];
  for (int i = 0; i < ssize(starts); ++i) starts[i] = {order[i], rnd(rng, 1, fastest)};
  auto targets = points(rng, n, rnd(rng, 0, 20));
  record_case(starts, targets);
  CHECK(virtual_colors(a, starts, targets) == fast::virtual_colors(b, starts, targets));
}

void test_cartesian(mt19937_64& rng)
{
  int n = rnd(rng, 0, 40), lim = array{0, 3, 1000000000}[rnd(rng, 0, 2)];
  vector<int> a(n + 1);
  for (int& x : a) x = rnd(rng, -lim, lim);
  int kind = rnd(rng, 0, 3);
  if (kind == 1) sort(a.begin() + 1, a.end());
  if (kind == 2) sort(a.begin() + 1, a.end(), greater{});
  record_case(a);
  CartesianTree s(a);
  fast::CartesianTree t(a);
  CHECK(s.root == t.root && s.left == t.left && s.right == t.right);
}

void test()
{
  // 没有点的树，和正常版一样都能建。
  Hld none(vector<vector<int>>{});
  fast::Hld empty(vector<vector<int>>{});
  CHECK(empty.n == none.n && empty.root == none.root && fast::Hld().n == 0);
  CHECK(fast::VirtualTree(empty, {}).node == VirtualTree(none, {}).node);
  CHECK(fast::virtual_cut(empty, {}, {}) == 0);
  CHECK(fast::virtual_colors(empty, {}, {}).empty());
  CHECK(fast::path_distinct(empty, {0}, {}).empty());
  CHECK(fast::subtree_modes(empty, {0}) == subtree_modes(none, {0}));
  CHECK(fast::CartesianTree(vector<int>{}).root == 0);
  // 两条 10⁹ 的边都要断，总和超过 32 位。
  fast::Hld star({{}, {2, 3}, {1}, {1}});
  CHECK(fast::virtual_cut(star, {0, 0, 1000000000, 1000000000}, {3, 2}) == 2000000000);
  CHECK(fast::virtual_cut(star, {0, 1, 1, 1}, {3, 1}) == inf);

  // 点多一些时再比一次，问数从很少到很多。
  mt19937_64 rng(3);
  for (int m : {1, 30, 300, 1000, 1000, 4000, 4000, 4000})
  {
    int n = 1000;
    auto g = shape(rng, n);
    Hld a(g);
    fast::Hld b(g);
    vector<pair<int, int>> q(m);
    for (auto& [u, v] : q) u = rnd(rng, 1, n), v = rnd(rng, 1, n);
    vector<int> color(n + 1);
    for (int& c : color) c = rnd(rng, 0, m);
    CHECK(path_distinct(a, color, q) == fast::path_distinct(b, color, q));
    CHECK(subtree_modes(a, color) == fast::subtree_modes(b, color));
    // 颜色大到要换代表点，同时有很多次数相同的颜色。
    for (int& c : color) c = c * 999 - 500000000;
    CHECK(subtree_modes(a, color) == fast::subtree_modes(b, color));

    // 关键点很多，虚树很大。cost 越往下越小。
    vector<int> keys(m), cost(n + 1);
    for (int& u : keys) u = rnd(rng, 2, n);
    for (int i = 2; i <= n; ++i)
    {
      int u = a.rev[i], p = a.parent[u], w = rnd(rng, 0, 1000000000);
      cost[u] = p == 1 ? w : min(cost[p], w);
    }
    CHECK(virtual_cut(a, cost, keys) == fast::virtual_cut(b, cost, keys));
    VirtualTree s(a, keys);
    fast::VirtualTree t(b, keys);
    CHECK(s.node.size() == t.node.size());
    for (int i = 0; i < m; ++i)
    {
      int x = s.id[i], y = t.id[i];
      CHECK(s.node[x] == t.node[y] && s.node[s.parent[x]] == t.node[t.parent[y]]);
    }
    vector<array<int, 2>> starts;
    for (int u = 1; u <= n; ++u)
      if (rnd(rng, 0, 9) == 0) starts.push_back({u, rnd(rng, 1, 5)});
    CHECK(virtual_colors(a, starts, keys) == fast::virtual_colors(b, starts, keys));
  }

  stress("fast_hld", test_hld);
  stress("fast_tree_mo", test_mo);
  stress("fast_subtree_modes", test_modes);
  stress("fast_virtual", test_virtual);
  stress("fast_cartesian_tree", test_cartesian);
}
