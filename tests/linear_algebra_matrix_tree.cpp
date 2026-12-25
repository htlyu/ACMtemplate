#include "tests/test.hpp"
#include "algo/linear_algebra/determinant.hpp"
#include "algo/linear_algebra/matrix_tree.hpp"

void test()
{
  const int mod = 998244353;
  CHECK(spanning_trees(1, {}, 7) == 1);
  CHECK(spanning_trees(1, {{1, 1, 5}}, 7, 1) == 1);
  CHECK(spanning_trees(2, {}, 7) == 0);
  CHECK(spanning_trees(2, {{1, 2, 3}, {2, 1, 4}}, 100) == 7);
  CHECK(spanning_trees(2, {{1, 2, 3}, {2, 1, 4}}, 100, 1) == 3);
  CHECK(spanning_trees(2, {{1, 2, 3}, {2, 1, 4}}, 100, 2) == 4);
  // 完全图有 n 的 n-2 次方棵生成树。
  for (int n = 2; n <= 40; ++n)
  {
    vector<array<int, 3>> e;
    for (int u = 1; u <= n; ++u)
      for (int v = u + 1; v <= n; ++v) e.push_back({u, v, 1});
    int want = 1;
    for (int i = 0; i < n - 2; ++i) want = want * n % mod;
    CHECK(spanning_trees(n, e, mod) == want);
  }
  stress("linear_algebra_matrix_tree",
         [](mt19937_64& rng)
         {
           // 枚举选哪 n-1 条边，从根出发能走遍所有点就是一棵树。
           int n = rnd(rng, 1, 5), m = rnd(rng, 0, 8), root = rnd(rng, 0, n);
           int mod = rnd(rng, 0, 1) ? 998244353 : rnd(rng, 1, 30);
           int big = rnd(rng, 0, 1) ? 1 : 1000000000;
           vector<array<int, 3>> e(m);
           for (auto& [u, v, w] : e)
             u = rnd(rng, 1, n), v = rnd(rng, 1, n),
             w = big == 1 ? 1 : rnd(rng, -big, big);
           record_case(n, root, mod, e);
           int want = 0;
           for (int s = 0; s < 1 << m; ++s)
           {
             if (popcount((u64)s) != n - 1) continue;
             int seen = 1 << max(root, 1LL), prod = 1;
             for (int k = 0; k < n; ++k)
               for (int i = 0; i < m; ++i)
                 if (s >> i & 1)
                 {
                   auto [u, v, w] = e[i];
                   if (seen >> u & 1) seen |= 1 << v;
                   if (!root && seen >> v & 1) seen |= 1 << u;
                 }
             if (popcount((u64)seen) != n) continue;
             for (int i = 0; i < m; ++i)
               if (s >> i & 1) prod = prod * (e[i][2] % mod) % mod;
             want = (want + prod) % mod;
           }
           CHECK(spanning_trees(n, e, mod, root) == (want + mod) % mod);
         });
  stress("linear_algebra_matrix_tree_reverse",
         [](mt19937_64& rng)
         {
           // 无向图等于每条边拆成两个方向，而且与选哪个根无关。
           int n = rnd(rng, 1, 12), m = rnd(rng, 0, 40), mod = rnd(rng, 1, 2000000000);
           vector<array<int, 3>> e(m), both;
           for (auto& [u, v, w] : e)
           {
             u = rnd(rng, 1, n), v = rnd(rng, 1, n), w = rnd(rng, 0, 1000000000);
             both.push_back({u, v, w}), both.push_back({v, u, w});
           }
           record_case(n, mod, e);
           int want = spanning_trees(n, e, mod);
           for (int r = 1; r <= n; ++r) CHECK(spanning_trees(n, both, mod, r) == want);
         });
  stress("linear_algebra_matrix_tree_euler",
         [](mt19937_64& rng)
         {
           // 欧拉回路条数（循环移位算同一条）= 树的个数乘 (出度-1)! 之积。
           int n = rnd(rng, 1, 4), m = rnd(rng, n, 8);
           vector<array<int, 3>> e;
           vector<int> out(n + 1);
           for (int u = rnd(rng, 1, n), s = u, i = 1; i <= m; ++i)
           {
             int v = i == m ? s : rnd(rng, 1, n);
             e.push_back({u, v, 1}), ++out[u], u = v;
           }
           for (int v = 1; v <= n; ++v)
             if (!out[v]) return;
           record_case(n, e);
           // 固定第一条边，数剩下的走法。
           auto dfs = [&](auto&& self, int u, int used) -> int
           {
             if (used == (1 << m) - 1) return u == e[0][0];
             int s = 0;
             for (int i = 0; i < m; ++i)
               if (!(used >> i & 1) && e[i][0] == u)
                 s += self(self, e[i][1], used | 1 << i);
             return s;
           };
           int want = spanning_trees(n, e, 1000000007, rnd(rng, 1, n));
           for (int v = 1; v <= n; ++v)
             for (int k = 2; k < out[v]; ++k) want *= k;
           CHECK(dfs(dfs, e[0][1], 1) == want);
         });
}
