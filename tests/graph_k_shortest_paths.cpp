#include "tests/test.hpp"
#include "algo/graph/k_shortest_paths.hpp"

namespace
{
using Edges = vector<array<int, 3>>;

// 每个点最多出堆 k 次的 Dijkstra，t 第 i 次出堆就是第 i 短。
vector<int> brute(int n, const Edges& e, int s, int t, int k)
{
  vector<int> times(n + 1), res;
  vector<vector<pair<int, int>>> g(n + 1);
  for (auto [a, b, w] : e) g[a].push_back({b, w});
  priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> q;
  q.push({0, s});
  while (!q.empty())
  {
    auto [x, u] = q.top();
    q.pop();
    if (times[u]++ >= k) continue;
    if (u == t) res.push_back(x);
    for (auto [v, w] : g[u]) q.push({x + w, v});
  }
  return res;
}

// 无环图直接枚举所有路线。
void enumerate(const Edges& e, int u, int t, int sum, vector<int>& res)
{
  if (u == t) res.push_back(sum);
  for (auto [a, b, w] : e)
    if (a == u) enumerate(e, b, t, sum + w, res);
}
} // namespace

void test()
{
  using V = vector<int>;
  CHECK(k_shortest_paths(1, {}, 1, 1, 3) == V{0});
  CHECK(k_shortest_paths(2, {}, 1, 2, 3).empty());
  CHECK(k_shortest_paths(2, {{2, 1, 5}}, 1, 2, 3).empty());
  CHECK(k_shortest_paths(1, {{1, 1, 4}}, 1, 1, 3) == V{0, 4, 8});
  CHECK(k_shortest_paths(1, {{1, 1, 0}}, 1, 1, 3) == V{0, 0, 0});
  CHECK(k_shortest_paths(2, {{1, 2, 3}, {1, 2, 3}, {1, 2, 5}}, 1, 2, 9) == V{3, 3, 5});
  // 走到 t 后还能绕一圈回来。
  CHECK(k_shortest_paths(2, {{1, 2, 1}, {2, 1, 2}}, 1, 2, 3) == V{1, 4, 7});
  {
    // 长链，每一步有长 1 和长 2 两种走法。
    int n = 100000;
    Edges e;
    for (int i = 1; i < n; ++i)
    {
      e.push_back({i, i + 1, 2});
      e.push_back({i, i + 1, 1});
    }
    auto a = k_shortest_paths(n, e, 1, n, n + 1);
    CHECK(a[0] == n - 1 && a[1] == n && a[n - 1] == n && a[n] == n + 1);
  }
  stress("graph_k_shortest_paths",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 8), m = rnd(rng, 0, 20), k = rnd(rng, 1, 40);
           int hi = array{0, 1, 3, 20, 1000000000}[rnd(rng, 0, 4)];
           Edges e;
           for (int i = 0; i < m; ++i)
             e.push_back({rnd(rng, 1, n), rnd(rng, 1, n), rnd(rng, 0, hi)});
           int s = rnd(rng, 1, n), t = rnd(rng, 1, n);
           record_case(n, s, t, k, e);
           CHECK(k_shortest_paths(n, e, s, t, k) == brute(n, e, s, t, k));
         });
  // 点和边多一些，堆更深，同一个堆会被很多点共用。
  stress("graph_k_shortest_paths_medium",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 2, 30), k = rnd(rng, 1, 60);
           int hi = array{0, 2, 100, 1000000000}[rnd(rng, 0, 3)];
           Edges e;
           // 一半情况先连一条长链，让树很深。
           if (rnd(rng, 0, 1))
             for (int i = 1; i < n; ++i) e.push_back({i, i + 1, rnd(rng, 0, hi)});
           for (int m = rnd(rng, 0, 120); m; --m)
             e.push_back({rnd(rng, 1, n), rnd(rng, 1, n), rnd(rng, 0, hi)});
           shuffle(e.begin(), e.end(), rng);
           record_case(n, k, e);
           CHECK(k_shortest_paths(n, e, 1, n, k) == brute(n, e, 1, n, k));
         });
  stress("graph_k_shortest_paths_dag",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 2, 10), m = rnd(rng, 0, 25);
           int hi = array{0, 3, 1000000000}[rnd(rng, 0, 2)];
           Edges e;
           for (int i = 0; i < m; ++i)
           {
             int u = rnd(rng, 1, n - 1);
             e.push_back({u, rnd(rng, u + 1, n), rnd(rng, 0, hi)});
           }
           record_case(n, e);
           vector<int> all;
           enumerate(e, 1, n, 0, all);
           sort(all.begin(), all.end());
           // 要的条数比总数多，应当恰好返回全部路线。
           CHECK(k_shortest_paths(n, e, 1, n, ssize(all) + 5) == all);
           int k = rnd(rng, 1, 5);
           all.resize(min<int>(k, ssize(all)));
           CHECK(k_shortest_paths(n, e, 1, n, k) == all);
         });
}
