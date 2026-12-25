#include "tests/test.hpp"
#include "algo/misc/argmin_int.hpp"
#include "algo/misc/fractional.hpp"
#include "algo/misc/inversions.hpp"
#include "algo/misc/kth_smallest.hpp"
#include "algo/misc/merge_intervals.hpp"
#include "algo/misc/subset_count.hpp"
#include "algo/misc/ternary_search.hpp"
#include "algo/tree/boruvka.hpp"
#include "algo/tree/centroid_pairs.hpp"
#include "algo/tree/kruskal_tree.hpp"
#include "algo/tree/tree_hash.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/misc/argmin_int_fast.hpp"
#include "algo/misc/fractional_fast.hpp"
#include "algo/misc/inversions_fast.hpp"
#include "algo/misc/kth_smallest_fast.hpp"
#include "algo/misc/merge_intervals_fast.hpp"
#include "algo/misc/subset_count_fast.hpp"
#include "algo/misc/ternary_search_fast.hpp"
#include "algo/tree/boruvka_fast.hpp"
#include "algo/tree/centroid_pairs_fast.hpp"
#include "algo/tree/kruskal_tree_fast.hpp"
#include "algo/tree/tree_hash_fast.hpp"
} // namespace fast

const int big = 1000000000;

// 1 到 n 的随机排列。
vector<int> labels(mt19937_64& rng, int n)
{
  vector<int> p(n + 1);
  iota(p.begin(), p.end(), 0LL);
  shuffle(p.begin() + 1, p.end(), rng);
  return p;
}

// 随机树的边：任意形状、链、菊花、细长、二叉，编号打乱。
vector<pair<int, int>> tree_edges(mt19937_64& rng, int n)
{
  int type = rnd(rng, 0, 4);
  auto p = labels(rng, n);
  vector<pair<int, int>> e;
  for (int i = 2; i <= n; ++i)
  {
    int f = i / 2;
    if (type == 0) f = 1 + rng() % (i - 1);
    if (type == 1) f = i - 1;
    if (type == 2) f = 1;
    if (type == 3) f = i - 1 - rng() % min(4LL, i - 1);
    e.push_back({p[i], p[f]});
  }
  return e;
}

// 随机数组：值域有大有小，有时整体有序，或首尾一段不升。
vector<int> random_array(mt19937_64& rng, int n)
{
  int m = array{0LL, 1LL, 8LL, big, big * big}[rnd(rng, 0, 4)], type = rnd(rng, 0, 4);
  vector<int> a(n + 1);
  for (int& x : a) x = (int)(rng() % u64(2 * m + 1)) - m;
  if (type == 1) sort(a.begin() + 1, a.end());
  if (type == 2) sort(a.begin() + 1, a.end(), greater());
  if (type == 3) sort(a.begin() + 1 + n / 2, a.end(), greater());
  // 差距悬殊的值，会让平均值划分很偏。
  if (type == 4)
    for (int i = 1; i <= n; ++i) a[i] = (1LL << rng() % 60) * (rng() % 2 ? 1 : -1);
  if (n && type < 3 && rnd(rng, 0, 1))
    for (int k = 0; k < 3; ++k) swap(a[rnd(rng, 1, n)], a[rnd(rng, 1, n)]);
  return a;
}

void check_array(mt19937_64& rng, int n)
{
  auto a = random_array(rng, n);
  if (n <= 60) record_case(a);
  auto b = a, c = a;
  CHECK(fast::count_inversions(b) == count_inversions(c));
  CHECK(b == c);
  if (!n) return;
  int l = rnd(rng, 1, n), r = rnd(rng, l, n);
  if (rnd(rng, 0, 1)) l = 1, r = n;
  int k = rnd(rng, 0, r - l + 2), m = l + k - 1;
  b = c = a;
  auto x = fast::kth_smallest(b, l, r, k), y = kth_smallest(c, l, r, k);
  CHECK(x == y);
  if (!x) CHECK(b == a);
  else
  {
    CHECK(b[m] == *x);
    for (int i = l; i <= r; ++i) CHECK(i < m ? b[i] <= *x : b[i] >= *x);
    // 区间外不动，区间内只换顺序。
    sort(a.begin() + l, a.begin() + r + 1);
    sort(b.begin() + l, b.begin() + r + 1);
    CHECK(a == b);
  }
}

void check_ratio(mt19937_64& rng, int n)
{
  int k = rnd(rng, 0, 4) ? rnd(rng, 1, n) : n, x = rnd(rng, 0, 1) ? big : 5;
  int y = rnd(rng, 0, 1) ? big : 3;
  vector<pair<int, int>> a(n);
  for (auto& [u, v] : a) u = rnd(rng, -x, x), v = rnd(rng, 1, y);
  auto p = fast::max_ratio(a, k), q = max_ratio(a, k);
  CHECK(abs(p - q) <= 1e-12L * max(1.0L, abs(q)));
}

void check_intervals(mt19937_64& rng, int n)
{
  int x = array{10LL, 3 * n + 1, big}[rnd(rng, 0, 2)], type = rnd(rng, 0, 3);
  int len = rnd(rng, 0, 1) ? 3 : x / max(1LL, n);
  vector<pair<int, int>> a(n);
  for (auto& [l, r] : a) l = rnd(rng, -x, x), r = l + rnd(rng, 0, len);
  if (type == 1) ranges::sort(a);
  if (type == 2) ranges::sort(a, greater());
  if (type == 3 && n) a.back() = {-x, x + len};
  CHECK(fast::merge_intervals(a) == merge_intervals(a));
}

WeightedGraph weighted(mt19937_64& rng, int n, int l, int r)
{
  WeightedGraph g(n + 1);
  for (auto [u, v] : tree_edges(rng, n))
  {
    int w = rnd(rng, l, r);
    g[u].push_back({v, w});
    g[v].push_back({u, w});
  }
  return g;
}

void check_pairs(mt19937_64& rng, int n)
{
  int r = array{0LL, 3LL, big}[rnd(rng, 0, 2)], l = rnd(rng, 0, 1) ? -r : min(r, 1LL);
  auto g = weighted(rng, n, l, r);
  for (int k : {-1LL, 0LL, rnd(rng, l, r), rnd(rng, l, r) * rnd(rng, 1, 10), r * n})
    CHECK(fast::centroid_pairs(g, k) == centroid_pairs(g, k));
}

// 点连同若干多余的边。permit 为真时可能不连通。
vector<array<int, 3>> edges(mt19937_64& rng, int n, bool permit)
{
  int m = array{0LL, 3LL, big}[rnd(rng, 0, 2)], extra = rnd(rng, 0, 2 * n);
  vector<array<int, 3>> e;
  for (auto [u, v] : tree_edges(rng, n)) e.push_back({u, v, rnd(rng, -m, m)});
  if (permit && n > 1)
    for (int k = rnd(rng, 1, 3); k-- && !e.empty();) e.pop_back();
  while (n && extra--) e.push_back({rnd(rng, 1, n), rnd(rng, 1, n), rnd(rng, -m, m)});
  shuffle(e.begin(), e.end(), rng);
  return e;
}

// 块对应的原图的点，从小到大。
vector<int> block(const auto& t, int p)
{
  vector<int> a;
  if (!p) return a;
  for (int i = t.h.in[p]; i <= t.h.out[p]; ++i)
    if (t.h.rev[i] <= t.n) a.push_back(t.h.rev[i]);
  ranges::sort(a);
  return a;
}

void check_forest(mt19937_64& rng, const auto& a, const auto& b, vector<int> values)
{
  int n = a.n;
  CHECK(n == b.n && a.h.n == b.h.n && a.h.root == b.h.root && a.vertex == b.vertex);
  // 编号要连续，父亲的编号段要包住儿子的。
  for (int u = 1; u <= b.h.n; ++u)
  {
    CHECK(b.h.rev[b.h.in[u]] == u);
    if (u != b.h.root) CHECK(b.h.is_ancestor(b.h.parent[u], u));
  }
  for (int q = 0; n && q < 25; ++q)
  {
    int u = rnd(rng, 1, n), v = rnd(rng, 1, n), p = a.lca(u, v), r = b.lca(u, v);
    CHECK(!p == !r && (!p || a.weight[p] == b.weight[r]));
    int x = values[rnd(rng, 0, ssize(values) - 1)] + rnd(rng, -1, 1);
    for (bool strict : {false, true})
    {
      int p = a.component(u, x, strict), r = b.component(u, x, strict);
      CHECK(!p == !r && (!p || a.weight[p] == b.weight[r]));
      CHECK(block(a, p) == block(b, r));
    }
  }
}

void check_edges(mt19937_64& rng, int n)
{
  auto e = edges(rng, n, rnd(rng, 0, 1));
  if (n <= 12) record_case(n, e);
  CHECK(fast::boruvka(n, e) == boruvka(n, e));
  bool desc = rnd(rng, 0, 1);
  vector<int> values{0};
  for (auto [u, v, w] : e) values.push_back(w);
  check_forest(rng, KruskalTree(n, e, desc), fast::KruskalTree(n, e, desc), values);
  // 点权版，邻接表存两个方向。
  vector<vector<int>> g(n + 1);
  for (auto [u, v, w] : e) g[u].push_back(v), g[v].push_back(u);
  values.resize(n + 1);
  int m = rnd(rng, 0, 1) ? 3 : big;
  for (int& x : values) x = rnd(rng, -m, m);
  if (!rnd(rng, 0, 3)) sort(values.begin() + 1, values.end());
  check_forest(rng, KruskalTree(g, values, desc), fast::KruskalTree(g, values, desc),
               values);
}

void check_hash(mt19937_64& rng, int n)
{
  vector<vector<int>> g(n + 1);
  for (auto [u, v] : tree_edges(rng, n)) g[u].push_back(v), g[v].push_back(u);
  TreeHash a(g);
  fast::TreeHash b(g);
  CHECK(a.distinct_subtrees() == b.distinct_subtrees());
  CHECK(a.parent == b.parent && a.order.size() == b.order.size());
  // 两边的种子不同，只能比较哪些点同形。
  map<u64, u64> to, back;
  for (int u = 1; u <= n; ++u)
    for (auto [x, y] : {pair{a.sub[u], b.sub[u]}, pair{a.all[u], b.all[u]}})
    {
      CHECK(to.emplace(x, y).first->second == y);
      CHECK(back.emplace(y, x).first->second == x);
    }
}

// 短区间上枚举谷底位置和平底长度，顺便数算了几次 f。
void check_valleys()
{
  for (int n = 1; n <= 40; ++n)
    for (int x = 0; x < n; ++x)
      for (int y : {x, x + 1, n - 1})
      {
        map<int, int> used;
        auto f = [&](int i)
        {
          CHECK(-7 <= i && i < n - 7 && ++used[i] == 1);
          i += 7;
          return i < x ? 100 * (x - i) : max(0LL, i - y);
        };
        CHECK(fast::argmin_int(-7, n - 8, f) == x - 7);
        CHECK(ssize(used) <= 1.45 * log2(n) + 2);
      }
  // 区间两端到 1e18，谷底在端点或中间。
  int m = big * big;
  for (int x : {-m, -m + 1, -1LL, 0LL, 12345678987654321LL, m - 1, m})
    CHECK(fast::argmin_int(-m, m, [&](int i) { return abs(i - x); }) == x);
}

// 实数峰值：峰在端点、峰顶是平的、区间离原点很远、区间只有一点。
void check_peaks()
{
  for (long double l : {-1e9L, -3.0L, 0.0L, 1e9L})
    for (long double len : {0.0L, 1e-6L, 1.0L, 1e9L})
      for (long double p : {0.0L, 0.3L, 0.5L, 1.0L})
        for (long double q : {0.0L, 0.2L})
        {
          long double r = l + len, x = l + len * p, y = min(r, x + len * q);
          int calls = 0;
          auto f = [&](long double t)
          {
            ++calls;
            CHECK(l <= t && t <= r);
            return t < x ? t - x : min(0.0L, y - t);
          };
          auto a = fast::argmax_real(l, r, f);
          auto eps = 1e-14L * (abs(l) + abs(r));
          CHECK(l <= a && a <= r && x - eps <= a && a <= y + eps && calls <= 138);
        }
}

// 两份同样的树用一条边连起来，两侧正好各占一半。
void check_twins(mt19937_64& rng, int n)
{
  vector<vector<int>> g(2 * n + 1);
  auto p = labels(rng, 2 * n);
  auto link = [&](int u, int v) { g[p[u]].push_back(p[v]), g[p[v]].push_back(p[u]); };
  for (auto [u, v] : tree_edges(rng, n)) link(u, v), link(u + n, v + n);
  int x = rnd(rng, 1, n);
  link(x, n + (rnd(rng, 0, 1) ? x : rnd(rng, 1, n)));
  CHECK(fast::TreeHash(g).distinct_subtrees() == TreeHash(g).distinct_subtrees());
}

void test()
{
  {
    vector<int> none, one{7};
    CHECK(!fast::count_inversions(none) && !fast::count_inversions(one));
    CHECK(!fast::kth_smallest(one, 1, 0, 0) && !fast::kth_smallest(one, 1, 0, 1));
    CHECK(fast::count_subsets_leq({}, 0) == 1 && fast::count_subsets_leq({0}, -1) == 0);
    CHECK(fast::merge_intervals({}).empty());
    CHECK(fast::centroid_pairs({}, 5) == 0 &&
          fast::centroid_pairs(WeightedGraph(2), 5) == 0);
    CHECK(fast::boruvka(0, {}) == 0 && fast::boruvka(1, {}) == 0 &&
          !fast::boruvka(2, {}));
    CHECK(fast::TreeHash({}).distinct_subtrees() == vector<int>{0});
    CHECK(fast::TreeHash({{}, {}}).distinct_subtrees() == vector<int>({0, 1}));
    // 方案数最多的情形：62 个数全相等、全为 0、正负各半。
    vector<int> a(63, 1);
    for (int k : {-1, 0, 30, 31, 62})
      CHECK(fast::count_subsets_leq(a, k) == count_subsets_leq(a, k));
    a.assign(63, 0);
    CHECK(fast::count_subsets_leq(a, 0) == 1LL << 62 && !fast::count_subsets_leq(a, -1));
    for (int i = 1; i <= 62; ++i) a[i] = i % 2 ? big : -big;
    CHECK(fast::count_subsets_leq(a, 0) == count_subsets_leq(a, 0));
    // 上界取无穷大或无穷小，全合格或全不合格。
    a = {0, big, -big, 0, 7, 7, 7};
    CHECK(fast::count_subsets_leq(a, inf) == 64 && !fast::count_subsets_leq(a, -inf));
  }
  mt19937_64 rng(20261224);
  check_valleys();
  check_peaks();
  // 抽样只看得到每段正中的数，让这些数特别小或特别大，专骗分界值。
  for (int n : {256, 1000, 2000, 20000})
    for (int s : {-1, 1})
    {
      vector<int> a(n + 1);
      int d = n / 128;
      for (int i = 0; i < n; ++i) a[i + 1] = i % d == d / 2 ? s * big : rnd(rng, 0, n);
      auto b = a;
      ranges::sort(b.begin() + 1, b.end());
      for (int k : {1LL, 2LL, n / 3, n / 2, n - 1, n})
      {
        auto c = a;
        CHECK(fast::kth_smallest(c, 1, n, k) == b[k]);
      }
    }
  // 两边元素更多时，子集计数的合并与正常版对拍。
  for (int m : {5LL, 1000LL, big})
    for (int k = 0; k < 4; ++k)
    {
      vector<int> a(27);
      for (int& x : a) x = rnd(rng, k % 2 ? -m : 0, m);
      int s = accumulate(a.begin() + 1, a.end(), 0LL);
      for (int x : {s / 2, s / 3, s - m})
        CHECK(fast::count_subsets_leq(a, x) == count_subsets_leq(a, x));
    }
  // 各处换做法的规模：插入排序 48，抽样 128，基数排序 512。
  for (int n : {47, 48, 49, 127, 128, 129, 255, 256, 511, 512, 513, 3000})
    for (int k = 0; k < 6; ++k) check_array(rng, n), check_pairs(rng, n);
  for (int n : {1000, 4000})
  {
    check_ratio(rng, n), check_intervals(rng, n);
    check_edges(rng, n), check_hash(rng, n);
  }
  check_array(rng, 100000);
  check_pairs(rng, 20000);

  stress("fast_array",
         [](auto& rng)
         {
           check_array(rng, rnd(rng, 0, 60));
           if (!rnd(rng, 0, 9)) check_array(rng, rnd(rng, 100, 600));
         });
  stress("fast_ratio_intervals",
         [](auto& rng)
         {
           check_ratio(rng, rnd(rng, 1, 30));
           check_intervals(rng, rnd(rng, 0, 30));
         });
  stress("fast_search",
         [](auto& rng)
         {
           int m = rnd(rng, 0, 1) ? 30 : big;
           int l = rnd(rng, -m, m), r = rnd(rng, 0, 1) ? rnd(rng, l, m) : min(m, l + 5);
           // 谷底是 [x, y]，两侧坡度不同。
           int x = rnd(rng, -m, m), y = x + rnd(rng, 0, 3), k = rnd(rng, 1, 5);
           auto f = [&](int i)
           {
             CHECK(l <= i && i <= r);
             return i < x ? k * (x - i) : max(0LL, i - y);
           };
           CHECK(fast::argmin_int(l, r, f) == argmin_int(l, r, f));
           long double c = x + 0.25L;
           auto g = [&](long double t) { return t < c ? k * (t - c) : c - t; };
           auto a = fast::argmax_real(l, r, g), b = argmax_real(l, r, g);
           CHECK(l <= a && a <= r && abs(a - b) <= 1e-12L * m);
         });
  stress("fast_subset",
         [](auto& rng)
         {
           int m = array{3LL, 100LL, big, big * 1000000}[rnd(rng, 0, 3)];
           int n = rnd(rng, 0, 16), low = rnd(rng, 0, 1) ? -m : 0, sum = 0;
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) sum += a[i] = rnd(rng, low, m);
           record_case(a);
           for (int k : {-1LL, 0LL, sum, sum - 1, sum / 2, rnd(rng, -m, m), -m * 20})
             CHECK(fast::count_subsets_leq(a, k) == count_subsets_leq(a, k));
         });
  stress("fast_pairs", [](auto& rng) { check_pairs(rng, rnd(rng, 0, 25)); });
  stress("fast_edges", [](auto& rng) { check_edges(rng, rnd(rng, 0, 14)); });
  stress("fast_hash",
         [](auto& rng)
         {
           check_hash(rng, rnd(rng, 0, 24));
           check_twins(rng, rnd(rng, 1, 12));
         });
}
