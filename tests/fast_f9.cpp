#include "tests/test.hpp"
#include "algo/graph/bipartite_coloring.hpp"
#include "algo/graph/block_cut_paths.hpp"
#include "algo/graph/cactus.hpp"
#include "algo/graph/euler_path.hpp"
#include "algo/graph/lowlink.hpp"
#include "algo/graph/min_cycle.hpp"
#include "algo/graph/triangles.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/graph/bipartite_coloring_fast.hpp"
#include "algo/graph/block_cut_paths_fast.hpp"
#include "algo/graph/cactus_fast.hpp"
#include "algo/graph/euler_path_fast.hpp"
#include "algo/graph/lowlink_fast.hpp"
#include "algo/graph/min_cycle_fast.hpp"
#include "algo/graph/triangles_fast.hpp"
} // namespace fast

// 随机无向图：稀疏、稠密、树状、带大量重边和自环的都会出现。
vector<array<int, 2>> graph(mt19937_64& rng, int n, int m)
{
  vector<array<int, 2>> e;
  if (!n) return e;
  int kind = rnd(rng, 0, 3);
  // 先放一棵树，让图更容易连通。1 是链状，2 是随机树，3 是满二叉树。
  if (kind)
    for (int u = 2; u <= n; ++u)
      e.push_back({kind == 1 ? u - 1 : kind == 2 ? rnd(rng, 1, u - 1) : u / 2, u});
  int span = rnd(rng, 0, 1) ? n : 3;
  for (int i = 0; i < m; ++i)
  {
    int u = rnd(rng, 1, n);
    e.push_back({u, rnd(rng, max<int>(1, u - span), min(n, u + span))});
  }
  for (auto& [u, v] : e)
    if (rnd(rng, 0, 1)) swap(u, v);
  shuffle(e.begin(), e.end(), rng);
  return e;
}

// 点数：多数很小，偶尔大一些，也会出现 0 和 1。
int size(mt19937_64& rng, int low)
{
  return rnd(rng, 0, 9) ? rnd(rng, low, 12) : rnd(rng, low, 100);
}

int weight(mt19937_64& rng)
{
  int k = rnd(rng, 0, 3);
  return k == 0 ? 1000000000 : k == 1 ? rnd(rng, 0, 1000000000) : rnd(rng, 0, 4);
}

void test_bipartite(mt19937_64& rng)
{
  int n = size(rng, 0);
  auto e = graph(rng, n, rnd(rng, 0, 2 * n));
  // 一半的数据改成只连奇偶不同的点，保证有解，再打乱编号。
  if (rnd(rng, 0, 1))
  {
    vector<int> id(n + 1);
    iota(id.begin(), id.end(), 0LL);
    shuffle(id.begin() + 1, id.end(), rng);
    erase_if(e, [](auto a) { return (a[0] + a[1]) % 2 == 0; });
    for (auto& [u, v] : e) u = id[u], v = id[v];
  }
  record_case(n, e);
  CHECK(fast::bipartite_coloring(n, e) == bipartite_coloring(n, e));
}

void test_lowlink(mt19937_64& rng)
{
  int n = size(rng, 0);
  auto e = graph(rng, n, rnd(rng, 0, 2 * n));
  record_case(n, e);
  Lowlink a(n, e);
  fast::Lowlink b(n, e);
  CHECK(a.count == b.count && a.component == b.component && a.roots == b.roots);
  CHECK(a.bridge == b.bridge && a.cut == b.cut && a.orientation == b.orientation);
  CHECK(a.blocks == b.blocks);
  for (bool join : {false, true})
  {
    auto x = a.block_tree(join), y = b.block_tree(join);
    for (auto* g : {&x, &y})
      for (auto& row : *g) ranges::sort(row);
    CHECK(x == y);
  }
}

void test_block_cut(mt19937_64& rng)
{
  int n = size(rng, 0);
  auto e = graph(rng, n, rnd(rng, 0, 3) ? rnd(rng, 0, n) : rnd(rng, 0, 2 * n));
  vector<int> w(n + 1);
  auto value = [&] { return rnd(rng, 0, 1) ? weight(rng) : -weight(rng); };
  for (int& x : w) x = value();
  record_case(n, w, e);
  BlockCutPaths a(w, e);
  fast::BlockCutPaths b(w, e);
  for (int q = 0; n && q < 60; ++q)
  {
    int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
    CHECK(a.mandatory(u, v) == b.mandatory(u, v));
    CHECK(a.minimum(u, v) == b.minimum(u, v));
    int x = value();
    record_case(u, x);
    a.set(u, x);
    b.set(u, x);
  }
}

void test_cactus(mt19937_64& rng)
{
  int n = size(rng, 0);
  vector<int> id(n + 1);
  iota(id.begin(), id.end(), 0LL);
  shuffle(id.begin() + 1, id.end(), rng);
  vector<array<int, 3>> e;
  // 每次从旧点 p 长出一条链，再决定是否连回 p。两个点的环就是重边。
  // 环多数很短，偶尔接近整张图那么长。
  int far = rnd(rng, 0, 1) ? n : 3;
  int longest = rnd(rng, 0, 3) ? rnd(rng, 1, 8) : n + 1;
  for (int i = 2; i <= n;)
  {
    if (!rnd(rng, 0, 9))
    {
      // 点 i 另起一个连通块，之后的点仍可能连到任何旧点。
      ++i;
      continue;
    }
    int p = rnd(rng, max<int>(1, i - far), i - 1), x = p;
    for (int k = rnd(rng, 1, longest); k-- && i <= n; x = i++)
      e.push_back({id[x], id[i], weight(rng)});
    if (rnd(rng, 0, 2)) e.push_back({id[x], id[p], weight(rng)});
  }
  if (n && !rnd(rng, 0, 3)) e.push_back({id[1], id[1], weight(rng)});
  shuffle(e.begin(), e.end(), rng);
  record_case(n, e);
  Cactus a(n, e);
  fast::Cactus b(n, e);
  for (int q = 0; n && q < 150; ++q)
  {
    int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
    CHECK(a.distance(u, v) == b.distance(u, v));
  }
}

void test_euler(mt19937_64& rng)
{
  int n = size(rng, 0), m = n ? rnd(rng, 0, 2 * n) : 0;
  bool directed = rnd(rng, 0, 1), circuit = rnd(rng, 0, 1);
  vector<array<int, 2>> e;
  if (rnd(rng, 0, 3))
  {
    // 随机走一趟，保证路径有解。再偶尔改掉一条边。
    int u = n ? rnd(rng, 1, n) : 0, s = u;
    for (int i = 1; i <= m; ++i)
    {
      int v = i == m && circuit ? s : rnd(rng, 1, n);
      e.push_back({u, v});
      if (!directed && rnd(rng, 0, 1)) swap(e.back()[0], e.back()[1]);
      u = v;
    }
    if (m && !rnd(rng, 0, 3)) e[rnd(rng, 0, m - 1)][0] = rnd(rng, 1, n);
    shuffle(e.begin(), e.end(), rng);
  }
  else e = graph(rng, n, m);
  m = e.size();
  record_case(n, e, directed, circuit);
  auto a = euler_path(n, e, directed, circuit);
  auto b = fast::euler_path(n, e, directed, circuit);
  CHECK(!a == !b);
  if (!b) return;
  // 走法不唯一，直接检查合法性。
  CHECK(ssize(b->edges) == m && b->vertices.size() == a->vertices.size());
  if (!m) CHECK(b->vertices == a->vertices);
  vector<char> used(m + 1);
  for (int i = 0; i < m; ++i)
  {
    int x = b->edges[i], k = abs(x);
    CHECK(1 <= k && k <= m && !used[k] && (x > 0 || !directed));
    used[k] = true;
    auto [u, v] = e[k - 1];
    if (x < 0) swap(u, v);
    CHECK(b->vertices[i] == u && b->vertices[i + 1] == v);
  }
  if (m && circuit) CHECK(b->vertices[0] == b->vertices[m]);
}

void test_cycle(mt19937_64& rng)
{
  int n = rnd(rng, 0, 9) ? rnd(rng, 0, 9) : rnd(rng, 0, 40);
  vector<array<int, 3>> e;
  for (auto [u, v] : graph(rng, n, rnd(rng, 0, n * rnd(rng, 1, 4))))
    e.push_back({u, v, weight(rng)});
  record_case(n, e);
  CHECK(fast::min_cycle(n, e) == min_cycle(n, e));
}

void test_triangles(mt19937_64& rng)
{
  int n = rnd(rng, 0, 3) ? rnd(rng, 0, 12) : rnd(rng, 60, 200);
  // 边数在 n*n/16 附近，位图和邻接表两个分支都会走到。
  auto e = graph(rng, n, rnd(rng, 0, n * n / 8));
  // 再放几个小团，稀疏图里也有三角形。
  for (int k = n ? rnd(rng, 0, 3) : 0; k--;)
  {
    int l = rnd(rng, 1, n), r = min(n, l + rnd(rng, 0, 7));
    for (int u = l; u <= r; ++u)
      for (int v = l; v < u; ++v) e.push_back({u, v});
  }
  shuffle(e.begin(), e.end(), rng);
  record_case(n, e);
  CHECK(fast::count_triangles(n, e) == count_triangles(n, e));
}

void test()
{
  // 3 号点单独一块，走不到。
  CHECK(fast::Cactus(3, {{1, 2, 5}}).distance(1, 3) == inf);
  stress("fast_bipartite_coloring", test_bipartite);
  stress("fast_lowlink", test_lowlink);
  stress("fast_block_cut_paths", test_block_cut);
  stress("fast_cactus", test_cactus);
  stress("fast_euler_path", test_euler);
  stress("fast_min_cycle", test_cycle);
  stress("fast_triangles", test_triangles);
}
