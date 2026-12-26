#include "tests/test.hpp"
#include "algo/dp/tree_knapsack.hpp"
#include "algo/dp/reroot_distances.hpp"
#include "algo/dp/unicyclic.hpp"
#include "algo/dp/dynamic_independent_set.hpp"

int brute_independent(const vector<vector<int>>& g, const vector<int>& w)
{
  int best = 0, n = ssize(g) - 1;
  for (int s = 0; s < (1LL << n); ++s)
  {
    bool ok = true;
    int score = 0;
    for (int u = 1; ok && u <= n; ++u)
    {
      if (!(s >> (u - 1) & 1)) continue;
      score += w[u];
      for (int v : g[u])
        if (s >> (v - 1) & 1) ok = false;
    }
    if (ok) best = max(best, score);
  }
  return best;
}

void test()
{
  vector<vector<int>> path{{}, {2}, {1, 3}, {2, 4}, {3}};
  DynamicIndependentSet negative(path, vector<int>(5, -1000000000));
  CHECK(negative.best() == 0);
  negative.set(2, 1000000000);
  CHECK(negative.best() == 1000000000);
  negative.set(2, -1000000000);
  CHECK(negative.best() == 0);
  CHECK(tree_knapsack({{}}, {0}, 5) == vector<int>({0}));
  CHECK(tree_knapsack(path, {0, 8, -4, 0, 5}, 4, 2) == vector<int>({0, -4, 4, 4, 9}));
  CHECK(reroot_distances({{}}) == vector<int>({0}));
  CHECK(DynamicIndependentSet({{}}, {0}).best() == 0);
  CHECK(Unicyclic({{}, {1, 1}}).independent_set({0, 40}) == 0);
  CHECK(Unicyclic({{}, {2, 2}, {1, 1}}).independent_set({0, 3, 5}) == 5);
  constexpr int H = 1000000000, L = -1000000000;
  vector<vector<int>> star{{}, {2, 3}, {1}, {1}};
  auto D = reroot_distances(star, {0, L, H, H});
  CHECK(D == vector<int>({0, H * 2, H * 2 + L, H * 2 + L}));
  CHECK(tree_knapsack(star, {0, H, 0, 0}, 3) == vector<int>({0, H, H, H}));
  CHECK(tree_knapsack(star, {0, L, 0, 0}, 3) == vector<int>({0, L, L, L}));
  CHECK(tree_knapsack(star, {0, H, H, H}, 1) == vector<int>({0, H}));
  constexpr int W = 1000000000;
  DynamicIndependentSet light(star, {0, W, 0, 0});
  for (int i = 2; i <= 3; i++)
  {
    light.set(i, W);
    CHECK(light.best() == W);
    light.set(1, -W);
    CHECK(light.best() == W);
    light.set(1, W);
    light.set(i, -W);
    CHECK(light.best() == W);
  }
  CHECK(Unicyclic({{}, {1, 1, 2}, {1, 3}, {2}}).independent_set({0, H, L, H}) == H);
  CHECK(Unicyclic({{}, {2, 2}, {1, 1}}).independent_set({0, H, H}) == H);
  stress("tree_knapsack_and_distances",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 11), k = rnd(rng, 0, n + 1);
           vector<int> w(n + 1);
           vector<vector<int>> g(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             w[i] = rnd(rng, -8, 8);
             if (i != 1)
             {
               int j = rnd(rng, 1, i - 1);
               g[i].push_back(j);
               g[j].push_back(i);
             }
           }
           auto dist = reroot_distances(g, w), plain = reroot_distances(g);
           vector<int> parent(n + 1);
           for (int r = 1; r <= n; ++r)
           {
             vector<int> q{r}, d(n + 1);
             int a = 0, b = 0;
             parent[r] = 0;
             for (int i = 0; i < n; ++i)
             {
               int x = q[i];
               a += d[x] * w[x];
               b += d[x];
               for (int y : g[x])
                 if (y != parent[x])
                 {
                   q.push_back(y);
                   parent[y] = x;
                   d[y] = d[x] + 1;
                 }
             }
             CHECK(dist[r] == a && plain[r] == b);
           }
           vector<int> best(min(k, n) + 1, LLONG_MIN);
           for (u64 s = 0; s < (1ULL << n); ++s)
           {
             int cnt = popcount(s), value = 0;
             if (cnt > k) continue;
             bool valid = true;
             for (int i = 1; i <= n; ++i)
               if (s >> (i - 1) & 1)
               {
                 value += w[i];
                 if (parent[i] && !(s >> (parent[i] - 1) & 1)) valid = false;
               }
             if (valid) best[cnt] = max(best[cnt], value);
           }
           CHECK(tree_knapsack(g, w, k, n) == best);
         });

  stress("unicyclic",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 12);
           vector<int> w(n + 1);
           vector<vector<int>> g(n + 1);
           // 随机函数图忽略方向后每个连通块恒有且仅有一个环。
           for (int i = 1; i <= n; ++i)
           {
             w[i] = rnd(rng, -8, 8);
             int j = rnd(rng, 1, n);
             g[i].push_back(j);
             g[j].push_back(i);
           }
           Unicyclic tree(g);
           CHECK(tree.independent_set(w) == brute_independent(g, w));
           int cnt = tree.order.size();
           for (int i = 1; i < ssize(tree.cycles); ++i)
           {
             const auto& cycle = tree.cycles[i];
             cnt += cycle.size();
             for (int j = 0; j < ssize(cycle); ++j)
             {
               int x = cycle[j], y = cycle[(j + 1) % cycle.size()];
               CHECK(tree.component[x] == i && !tree.parent[x] && ranges::count(g[x], y));
             }
           }
           CHECK(cnt == n);
           for (int u = 1; u <= n; ++u)
             for (int v : g[u]) CHECK(tree.component[u] == tree.component[v]);
         });

  stress("dynamic_independent_set",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 10);
           vector<int> w(n + 1);
           vector<vector<int>> g(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             w[i] = rnd(rng, -10, 10);
             if (i == 1) continue;
             int j = rnd(rng, 1, i - 1);
             g[i].push_back(j);
             g[j].push_back(i);
           }
           DynamicIndependentSet tree(g, w);
           CHECK(tree.best() == brute_independent(g, w));
           for (int i = 0; i < 12; ++i)
           {
             int u = rnd(rng, 1, n);
             w[u] = rnd(rng, -10000000000LL, 10000000000LL);
             tree.set(u, w[u]);
             CHECK(tree.best() == brute_independent(g, w));
           }
         });
  {
    // 三条长链。先加远处的正权再加近处的负权，根的中间和会超过 64 位。
    int len = 140000, n = 3 * len + 1;
    vector<vector<int>> g(n + 1);
    vector<int> w(n + 1);
    for (int u = 2; u <= n; ++u)
    {
      int d = (u - 2) % len + 1, p = d == 1 ? 1 : u - 1;
      g[u].push_back(p);
      g[p].push_back(u);
      w[u] = d <= 84000 ? -1000000000 : 1000000000;
    }
    auto f = reroot_distances(g, w);
    CHECK(f[1] == 8231958000000000000LL && f[n] == -9016014000000000000LL);
  }
  const int n = 100000;
  vector<vector<int>> chain(n + 1);
  vector<int> weight(n + 1, 1);
  for (int i = 1; i < n; ++i)
  {
    chain[i].push_back(i + 1);
    chain[i + 1].push_back(i);
  }
  CHECK(tree_knapsack(chain, weight, 2).back() == 2);
  CHECK(reroot_distances(chain)[n] == n * (n - 1) / 2);
  DynamicIndependentSet tree(chain, weight);
  CHECK(tree.best() == n / 2);
  tree.set(n, 100);
  CHECK(tree.best() == n / 2 + 99);
}
