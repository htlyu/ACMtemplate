#include "tests/test.hpp"
#include "algo/tree/prufer.hpp"

using PruferEdges = vector<array<int, 2>>;

PruferEdges normalized(PruferEdges edges)
{
  for (auto& [u, v] : edges)
    if (u > v) swap(u, v);
  sort(edges.begin(), edges.end());
  return edges;
}

// 暴力：按定义每次扫一遍所有点，找编号最小的叶子剪掉。
vector<int> naive_code(int n, const PruferEdges& edges)
{
  vector<set<int>> g(n + 1);
  for (auto [u, v] : edges)
  {
    g[u].insert(v);
    g[v].insert(u);
  }
  vector<int> code{0};
  for (int k = 1; k <= n - 2; ++k)
  {
    int u = 1;
    while (ssize(g[u]) != 1) ++u;
    int p = *g[u].begin();
    code.push_back(p);
    g[u].clear();
    g[p].erase(u);
  }
  return code;
}

void check_prufer(int n, const PruferEdges& edges)
{
  auto code = prufer_encode(n, edges);
  CHECK(code == naive_code(n, edges));
  auto back = prufer_decode(n, code);
  CHECK(normalized(back) == normalized(edges));
  // 以 n 为根时，每条边的第二个点是第一个点的父亲。
  vector<int> parent(n + 1);
  for (auto [u, p] : back)
  {
    CHECK(u != n && parent[u] == 0);
    parent[u] = p;
  }
  for (int u = 1; u <= n; ++u)
  {
    int x = u, steps = 0;
    while (x != n && steps < n) x = parent[x], ++steps;
    CHECK(x == n);
  }
}

void test()
{
  CHECK(prufer_encode(1, {}) == vector<int>{0});
  CHECK(prufer_decode(1, {0}).empty());
  // 第 0 项只占位，不能把它算进叶子的出现次数。
  CHECK(prufer_decode(3, {1, 2}) == PruferEdges({{1, 2}, {2, 3}}));
  check_prufer(1, {});
  check_prufer(2, {{2, 1}});
  CHECK(prufer_encode(4, {{1, 3}, {2, 3}, {3, 4}}) == vector<int>{0, 3, 3});
  CHECK(prufer_encode(6, {{1, 4}, {2, 4}, {3, 4}, {4, 5}, {5, 6}}) ==
        vector<int>{0, 4, 4, 4, 5});

  // 枚举 n 不超过 6 的所有序列，得到的树两两不同，共 n 的 n-2 次方棵。
  for (int n = 3; n <= 6; ++n)
  {
    int total = 1;
    for (int i = 0; i < n - 2; ++i) total *= n;
    set<PruferEdges> seen;
    for (int s = 0; s < total; ++s)
    {
      vector<int> code(n - 1);
      for (int i = 1, x = s; i <= n - 2; ++i, x /= n) code[i] = x % n + 1;
      auto edges = prufer_decode(n, code);
      CHECK(ssize(edges) == n - 1 && prufer_encode(n, edges) == code);
      seen.insert(normalized(edges));
    }
    CHECK(ssize(seen) == total);
  }

  // 编号倒着的长链，每剪一个都要等扫描走到下一个点。
  int n = 200000;
  PruferEdges chain;
  for (int i = 2; i <= n; ++i) chain.push_back({i, i - 1});
  auto code = prufer_encode(n, chain);
  for (int i = 1; i <= n - 2; ++i) CHECK(code[i] == i + 1);
  CHECK(normalized(prufer_decode(n, code)) == normalized(chain));

  // 中心编号最小、居中、最大的大菊花，序列全是中心。
  for (int center : {1LL, n / 2, n})
  {
    PruferEdges star;
    for (int i = 1; i <= n; ++i)
      if (i != center) star.push_back({center, i});
    auto s = prufer_encode(n, star);
    CHECK(ssize(s) == n - 1 && count(s.begin() + 1, s.end(), center) == n - 2);
    CHECK(normalized(prufer_decode(n, s)) == normalized(star));
  }

  stress("tree_prufer",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 40), kind = rnd(rng, 0, 4);
           vector<int> id(n + 1);
           iota(id.begin(), id.end(), 0);
           shuffle(id.begin() + 1, id.end(), rng);
           PruferEdges edges;
           for (int i = 2; i <= n; ++i)
           {
             int p = rnd(rng, 1, i - 1);
             if (kind == 1) p = i - 1;
             if (kind == 2) p = 1;
             if (kind == 3) p = max(1LL, i - rnd(rng, 1, 3));
             int u = id[p], v = id[i];
             if (rnd(rng, 0, 1)) swap(u, v);
             edges.push_back({u, v});
           }
           shuffle(edges.begin(), edges.end(), rng);
           record_case(n, edges);
           check_prufer(n, edges);
           // 任意序列还原后再编码，要回到自己。
           vector<int> code(max(1LL, n - 1));
           for (int i = 1; i <= n - 2; ++i) code[i] = rnd(rng, 1, n);
           CHECK(prufer_encode(n, prufer_decode(n, code)) == code);
         });
}
