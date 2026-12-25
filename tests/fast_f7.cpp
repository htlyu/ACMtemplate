#include "tests/test.hpp"
#include "algo/dp/dynamic_independent_set.hpp"
#include "algo/dp/knapsack_bounded.hpp"
#include "algo/dp/knapsack_group.hpp"
#include "algo/dp/lower_hull.hpp"
#include "algo/dp/monotone_dp.hpp"
#include "algo/dp/partition_cost.hpp"
#include "algo/dp/reroot_distances.hpp"
#include "algo/dp/top_k_penalty.hpp"
#include "algo/dp/tree_knapsack.hpp"
#include "algo/dp/unicyclic.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/dp/dynamic_independent_set_fast.hpp"
#include "algo/dp/knapsack_bounded_fast.hpp"
#include "algo/dp/knapsack_group_fast.hpp"
#include "algo/dp/lower_hull_fast.hpp"
#include "algo/dp/monotone_dp_fast.hpp"
#include "algo/dp/partition_cost_fast.hpp"
#include "algo/dp/reroot_distances_fast.hpp"
#include "algo/dp/top_k_penalty_fast.hpp"
#include "algo/dp/tree_knapsack_fast.hpp"
#include "algo/dp/unicyclic_fast.hpp"
} // namespace fast

const int H = 1e9;

// 小范围的数容易相等，偶尔混入正负十亿。
int value(mt19937_64& rng)
{
  int x = rnd(rng, -8, 8);
  return x == -8 ? -H : x == 8 ? H : x;
}
vector<int> values(mt19937_64& rng, int n)
{
  vector<int> w(n);
  for (int& x : w) x = value(rng);
  return w;
}

// 随机树，形状在随机、偏链、偏星、纯链、纯星之间换。点号打乱。
vector<vector<int>> tree(mt19937_64& rng, int n)
{
  vector<vector<int>> g(n + 1);
  vector<int> id(n + 1);
  iota(id.begin(), id.end(), 0LL);
  if (n && rnd(rng, 0, 1)) shuffle(id.begin() + 1, id.end(), rng);
  int kind = rnd(rng, 0, 4);
  for (int i = 2; i <= n; ++i)
  {
    int l = kind == 1 ? max(1LL, i - 3) : kind == 3 ? i - 1 : 1;
    int r = kind == 2 ? min(3LL, i - 1) : kind == 4 ? 1 : i - 1;
    int u = id[i], v = id[rnd(rng, l, r)];
    g[u].push_back(v), g[v].push_back(u);
  }
  return g;
}

void check_top(const vector<pair<int, int>>& a)
{
  CHECK(fast::top_k_penalty(a) == top_k_penalty(a));
}

void test()
{
  // 空树、空输入。
  vector<vector<int>> empty(1);
  CHECK(fast::DynamicIndependentSet(empty, {0}).best() == 0);
  CHECK(fast::reroot_distances(empty) == reroot_distances(empty));
  CHECK(fast::tree_knapsack(empty, {0}, 3) == tree_knapsack(empty, {0}, 3));
  CHECK(fast::Unicyclic(empty).independent_set({0}) == 0);
  check_top({});
  CHECK(fast::min_partition_cost({5}) == 0);
  // 禁止的组填 inf，无解时返回 inf。
  CHECK(fast::min_partition_cost({0, inf, inf, inf, 5, inf, 7, inf}) == inf);
  CHECK(fast::min_partition_cost({0, 3, inf, inf, inf, inf, 4, inf}) == 7);

  stress("fast_dynamic_independent_set",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 60);
           auto g = tree(rng, n);
           auto w = values(rng, n + 1);
           record_case(g, w);
           DynamicIndependentSet a(g, w);
           fast::DynamicIndependentSet b(g, w);
           CHECK(a.best() == b.best());
           for (int q = 0; q < 40; ++q)
           {
             int u = rnd(rng, 1, n), x = value(rng);
             record_case(u, x);
             a.set(u, x), b.set(u, x);
             CHECK(a.best() == b.best());
           }
         });

  stress("fast_knapsack",
         [](auto& rng)
         {
           int c = rnd(rng, 0, 120);
           vector<int> a(c + 1, rnd(rng, 0, 1) ? -inf : 0);
           a[0] = 0;
           auto b = a;
           for (int t = 0; t < 12; ++t)
           {
             int v = rnd(rng, 1, rnd(rng, 0, 1) ? 5 : c + 2);
             int w = value(rng), s = rnd(rng, 0, rnd(rng, 0, 1) ? 4 : c + 2);
             record_case(c, v, w, s);
             knapsack_bounded(a, v, w, s), fast::knapsack_bounded(b, v, w, s);
             CHECK(a == b);
             vector<pair<int, int>> items(rnd(rng, 0, 4));
             for (auto& [x, y] : items) x = rnd(rng, 0, c + 2), y = value(rng);
             record_case(items);
             knapsack_group(a, items), fast::knapsack_group(b, items);
             CHECK(a == b);
           }
         });
  // 分组背包按 1024 分块，容量取在块边界两侧。
  mt19937_64 rng(7);
  for (int n : {1, 1023, 1024, 1025, 2047, 2048, 2049, 5000})
    for (int fill : {0LL, -inf})
    {
      vector<int> a(n, fill);
      a[0] = 0;
      auto b = a;
      for (int t = 0; t < 6; ++t)
      {
        vector<pair<int, int>> items(6);
        for (auto& [x, y] : items) x = rnd(rng, 0, t & 1 ? n : 9), y = value(rng);
        knapsack_group(a, items), fast::knapsack_group(b, items);
        CHECK(a == b);
        int v = rnd(rng, 1, 40), w = value(rng), s = rnd(rng, 0, 60);
        knapsack_bounded(a, v, w, s), fast::knapsack_bounded(b, v, w, s);
        CHECK(a == b);
      }
    }

  stress("fast_lower_hull",
         [](auto& rng)
         {
           LowerHull a, c;
           fast::LowerHull b, d;
           int big = rnd(rng, 0, 1), lim = big ? H : 30;
           int x = -lim, top = big ? H * H : 100, k = -lim;
           for (int q = 0; q < 80; ++q)
           {
             x = min(lim, x + rnd(rng, 0, big ? H / 15 : 2));
             int y = rnd(rng, -top, top);
             // 一部分点排在抛物线附近，让凸壳上留下很多点。
             if (rnd(rng, 0, 2)) y = big ? x * x / 2 : x * x + rnd(rng, -2, 2);
             record_case(x, y, k);
             a.add(x, y), b.add(x, y), c.add(x, y), d.add(x, y);
             int r = rnd(rng, -lim, lim);
             CHECK(a.query(r) == b.query(r));
             k = min(lim, k + rnd(rng, 0, big ? H / 20 : 2));
             CHECK(c.query_increasing(k) == d.query_increasing(k));
             r = rnd(rng, k, lim);
             CHECK(c.query(r) == d.query(r));
           }
         });

  stress("fast_monotone_dp",
         [](auto& rng)
         {
           int n = rnd(rng, 0, 140), kind = rnd(rng, 0, 3);
           int target = rnd(rng, -3, 40), fee = rnd(rng, -5, 60);
           vector<int> s(n + 1), extra(n + 1);
           for (int i = 1; i <= n; ++i) s[i] = s[i - 1] + rnd(rng, 0, 4);
           for (int& x : extra) x = rnd(rng, -9, 9);
           record_case(n, kind, target, fee, s, extra);
           auto cost = [&](int j, int i)
           {
             CHECK(0 <= j && j < i && i <= n);
             int len = s[i] - s[j] - target;
             if (kind == 0) return len * len + fee;
             // 只和一端有关的费用不影响单调性，能造出频繁换候选的数据。
             if (kind == 1) return (i - j) * (i - j) + extra[i] * 20 + extra[j] * 9;
             if (kind == 2) return fee * H + len;
             return max(0LL, len) * H + fee;
           };
           CHECK(fast::monotone_dp(n, cost) == monotone_dp(n, cost));
           // 浮点数也能用。
           auto real = [&](int j, int i) { return (long double)cost(j, i); };
           CHECK(fast::monotone_dp(n, real) == monotone_dp(n, real));
         });

  stress("fast_partition_cost",
         [](auto& rng)
         {
           int n = rnd(rng, 0, 9), kind = rnd(rng, 0, 4);
           vector<int> c(1LL << n);
           for (int i = 0; i < ssize(c); ++i)
           {
             int k = popcount((u64)i);
             c[i] = kind == 0   ? value(rng)
                    : kind == 1 ? rnd(rng, 0, 9)
                    : kind == 2 ? k * k
                                : 5;
             // 组越大单价越低，会走全放一组就最优的提前返回。
             if (kind == 4) c[i] = k * (20 - k) + rnd(rng, 0, 3);
             if (!rnd(rng, 0, 3) && kind != 4) c[i] = inf;
           }
           record_case(c);
           CHECK(fast::min_partition_cost(c) == min_partition_cost(c));
         });

  stress("fast_tree",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 50);
           auto g = tree(rng, n);
           auto w = values(rng, n + 1);
           int root = rnd(rng, 1, n), k = rnd(rng, 0, rnd(rng, 0, 1) ? 4 : n + 2);
           record_case(g, w, k, root);
           CHECK(fast::reroot_distances(g) == reroot_distances(g));
           CHECK(fast::reroot_distances(g, w) == reroot_distances(g, w));
           CHECK(fast::tree_knapsack(g, w, k) == tree_knapsack(g, w, k));
           CHECK(fast::tree_knapsack(g, w, k, root) == tree_knapsack(g, w, k, root));
         });

  stress("fast_top_k_penalty",
         [](auto& rng)
         {
           int n = rnd(rng, 1, rnd(rng, 0, 3) ? 20 : 200), same = rnd(rng, 0, 3);
           vector<pair<int, int>> a(n);
           for (auto& [x, y] : a)
           {
             x = rnd(rng, 0, 1) ? value(rng) : rnd(rng, -H, H);
             y = !same ? 3 : rnd(rng, 0, 1) ? value(rng) : rnd(rng, -H, H);
           }
           if (same == 1) ranges::sort(a, greater<>());
           record_case(a);
           check_top(a);
         });
  // 名次每 64 个压成一个整数，件数取在边界两侧。
  for (int n : {62, 63, 64, 65, 127, 128, 129, 191, 192, 193, 3000})
  {
    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; ++i) a[i] = {n - i, i};
    check_top(a);
    for (int i = 0; i < n; ++i) a[i] = {i, i * 2 / 3};
    check_top(a);
    for (auto& [x, y] : a) x = rnd(rng, -H, H), y = rnd(rng, -H, H);
    check_top(a);
  }

  stress("fast_unicyclic",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 40), far = rnd(rng, 0, 1) ? 3 : n;
           vector<vector<int>> g(n + 1);
           // 每个点随机连一条边，每个连通块恰有一个环，含自环和重边。
           for (int i = 1; i <= n; ++i)
           {
             int j = (i + rnd(rng, 0, far)) % n + 1;
             g[i].push_back(j), g[j].push_back(i);
           }
           record_case(g);
           Unicyclic a(g);
           fast::Unicyclic b(g);
           CHECK(a.parent == b.parent && a.component == b.component);
           CHECK(a.order == b.order && a.cycles == b.cycles);
           for (int t = 0; t < 4; ++t)
           {
             auto w = values(rng, n + 1);
             CHECK(a.independent_set(w) == b.independent_set(w));
           }
         });

  // 以下是较大的固定规模，随机小数据碰不到。
  // 树：深链、完全二叉树、随机树，改权值能传很多层。
  for (int kind = 0; kind < 4; ++kind)
  {
    int n = 3000;
    vector<vector<int>> g(n + 1);
    for (int i = 2; i <= n; ++i)
    {
      // 最后一种是根号形状：主链上每个点挂一条短链。
      int p = kind == 0   ? i - 1
              : kind == 1 ? i / 2
              : kind == 2 ? rnd(rng, 1, i - 1)
              : i <= 55   ? i - 1
                          : i - 54;
      g[i].push_back(p), g[p].push_back(i);
    }
    vector<int> w(n + 1);
    for (int& x : w) x = rnd(rng, -H, H);
    DynamicIndependentSet a(g, w);
    fast::DynamicIndependentSet b(g, w);
    CHECK(a.best() == b.best());
    for (int q = 0; q < 1500; ++q)
    {
      // 三种改法：随机点、靠近根的点、改成 0 或原值。
      int u = rnd(rng, 1, q % 3 == 1 ? 9 : n);
      int x = q % 3 == 2 ? (rnd(rng, 0, 1) ? 0 : w[u]) : rnd(rng, -H, H);
      a.set(u, x), b.set(u, x), w[u] = x;
      CHECK(a.best() == b.best());
    }
    // 连着改两次同样的值，再全部改成负数，答案应为 0。
    for (int u = 1; u <= n; ++u) b.set(u, -u), b.set(u, -u);
    CHECK(b.best() == 0);
    CHECK(fast::reroot_distances(g, w) == reroot_distances(g, w));
    for (int k : {0, 1, 2, 3, 57, 300})
      for (int root : {1LL, n / 2, n})
        CHECK(fast::tree_knapsack(g, w, k, root) == tree_knapsack(g, w, k, root));
  }

  // 件数上限在“装得下的件数”两侧，以及 0、1 和十亿。
  for (int c : {0, 1, 7, 12, 60, 61})
    for (int v = 1; v <= c + 2; ++v)
      for (int s : {0LL, 1LL, 2LL, c / v - 1, c / v, c / v + 1, H})
        for (int w : {-H, -1LL, 0LL, H})
        {
          if (s < 0) continue;
          vector<int> a(c + 1);
          for (int& x : a) x = rnd(rng, 0, 2) ? rnd(rng, -3, 3) * H : -inf;
          auto b = a;
          knapsack_bounded(a, v, w, s), fast::knapsack_bounded(b, v, w, s);
          CHECK(a == b);
        }

  // 决策单调性：层数随 n 变，取 2 的幂两侧。cost 次数应为 O(n)。
  for (int n : {0, 1, 2, 3, 4, 5, 255, 256, 257, 1023, 1024, 1025, 3000})
    for (int kind = 0; kind < 3; ++kind)
    {
      vector<int> e(n + 1);
      for (int& x : e) x = rnd(rng, 0, kind ? H : 300);
      int calls = 0;
      auto cost = [&](int j, int i)
      {
        ++calls;
        return kind == 2 ? (i - j) * (i - j) * 1000 + e[j] : (i - j) * (i - j) + e[i];
      };
      auto a = monotone_dp(n, cost);
      calls = 0;
      auto b = fast::monotone_dp(n, cost);
      CHECK(a == b);
      CHECK(calls <= 12 * n + 50);
    }

  // 斜率优化：几千个点都有用，再由一个很低的点把它们全弹掉。
  for (int step : {1, 1000})
  {
    LowerHull a;
    fast::LowerHull b;
    for (int i = 0; i <= 3000; ++i)
    {
      int x = i * step, y = x * x;
      a.add(x, y), b.add(x, y);
      int k = rnd(rng, i * step, 7000 * step);
      CHECK(a.query(k) == b.query(k));
      CHECK(a.query_increasing(i * step) == b.query_increasing(i * step));
    }
    a.add(3001 * step, -H * H), b.add(3001 * step, -H * H);
    for (int k : {3000 * step, 5000 * step, H})
    {
      CHECK(a.query(k) == b.query(k));
      CHECK(a.query_increasing(k) == b.query_increasing(k));
    }
  }

  // 收益和罚分同向，且罚分大量重复：提前停和罚分全同两处都会走到。
  for (int n : {500, 4096, 5000})
    for (int d : {2, 40, 3000})
    {
      vector<pair<int, int>> a(n);
      for (auto& [x, y] : a)
        y = rnd(rng, 1, d), x = y * (H / d) + rnd(rng, 0, 9), y *= H / d;
      check_top(a);
      for (auto& [x, y] : a) x = -H, y = rnd(rng, -d, d);
      check_top(a);
    }

  // 划分：平均费用全相等、只有一个集合更便宜、全是负数。
  for (int n : {1, 2, 5, 12})
  {
    vector<int> c(1LL << n);
    for (int i = 1; i < ssize(c); ++i) c[i] = popcount((u64)i) * -H;
    CHECK(fast::min_partition_cost(c) == min_partition_cost(c));
    for (int i = 1; i < ssize(c); i += ssize(c) / 9 + 1)
    {
      c[i]--;
      CHECK(fast::min_partition_cost(c) == min_partition_cost(c));
      c[i]++;
    }
  }

  // 基环树：一个大环、大环挂长链、两点环和自环。
  for (int len : {1, 2, 3, 1500, 3000})
  {
    int n = 3000;
    vector<vector<int>> g(n + 1);
    auto edge = [&](int a, int b) { g[a].push_back(b), g[b].push_back(a); };
    for (int i = 1; i <= len; ++i) edge(i, i % len + 1);
    for (int i = len + 1; i <= n; ++i) edge(i, len == 3 ? rnd(rng, 1, i - 1) : i - 1);
    Unicyclic a(g);
    fast::Unicyclic b(g);
    CHECK(a.parent == b.parent && a.component == b.component);
    CHECK(a.order == b.order && a.cycles == b.cycles);
    for (int t = 0; t < 5; ++t)
    {
      vector<int> w(n + 1);
      for (int& x : w) x = rnd(rng, t ? -H : -9, t == 1 ? -1 : H);
      CHECK(a.independent_set(w) == b.independent_set(w));
    }
  }
}
