#include "tests/test.hpp"
#include "algo/tree/kruskal.hpp"
#include "algo/tree/kruskal_tree.hpp"

using KruskalEdges = vector<array<int, 3>>;

// 选中的边是否连成一棵树：每轮给所有边的两端统一标记，不用并查集。
static bool spans(int n, const KruskalEdges& e, const vector<int>& id)
{
  if (ssize(id) != n - 1) return false;
  vector<int> mark(n + 1);
  iota(mark.begin(), mark.end(), 0LL);
  for (int k = 0; k < n; ++k)
    for (int i : id)
    {
      auto [u, v, w] = e[i - 1];
      mark[u] = mark[v] = min(mark[u], mark[v]);
    }
  return count(mark.begin() + 1, mark.end(), 1) == n;
}

void test()
{
  // 没有点、只有一个点都算连通，自环不选。
  CHECK(kruskal(0, {}) == optional(pair(0LL, vector<int>{})));
  CHECK(kruskal(1, {{1, 1, -5}}) == optional(pair(0LL, vector<int>{})));
  CHECK(!kruskal(2, {}));
  CHECK(!kruskal(3, {{1, 2, 1}, {2, 1, 1}, {3, 3, 0}}));
  // 重边选轻的，返回的是输入里的边号，按边权从小到大排。
  CHECK(kruskal(3, {{1, 2, 9}, {2, 1, 4}, {3, 2, -1}}) ==
        optional(pair(3LL, vector<int>{3, 2})));
  // 边权 10 的 9 次方的长链，总权超过 32 位整数。
  KruskalEdges chain;
  for (int i = 1; i < 100000; ++i) chain.push_back({i, i + 1, 1000000000});
  CHECK(kruskal(100000, chain)->first == 99999000000000);

  stress("tree_kruskal",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 6), m = rnd(rng, 0, 10), top = rnd(rng, 0, 9);
           KruskalEdges e;
           for (int i = 0; i < m; ++i)
             e.push_back({rnd(rng, 1, n), rnd(rng, 1, n), rnd(rng, -top, top)});
           record_case(n, e);
           // 枚举选哪些边。total 收集每棵生成树的总权。
           vector<int> total, limit;
           for (int s = 0; s < 1LL << m; ++s)
           {
             if (popcount((u64)s) != n - 1) continue;
             vector<int> id;
             int sum = 0, big = -inf;
             for (int i = 0; i < m; ++i)
               if (s >> i & 1)
               {
                 id.push_back(i + 1);
                 sum += e[i][2];
                 big = max(big, e[i][2]);
               }
             if (spans(n, e, id)) total.push_back(sum), limit.push_back(big);
           }
           ranges::sort(total);
           auto ans = kruskal(n, e);
           CHECK(ans.has_value() == !total.empty());
           if (!ans) return;
           auto [sum, id] = *ans;
           CHECK(sum == total[0]);
           CHECK(spans(n, e, id));
           int real = 0;
           for (int i : id) real += e[i - 1][2];
           CHECK(real == sum);
           CHECK(ranges::is_sorted(id, {}, [&](int i) { return pair(e[i - 1][2], i); }));
           // 说明里的结论：最后选中的边权，就是最大边权的最小可能值。
           if (n > 1) CHECK(e[id.back() - 1][2] == ranges::min(limit));
           // 说明里的做法：换掉一条边得到次小生成树。
           KruskalTree t(n, e);
           int extra = inf;
           for (int i = 1; i <= m; ++i)
           {
             auto [u, v, w] = e[i - 1];
             if (u != v && !ranges::count(id, i))
               extra = min(extra, w - t.weight[t.lca(u, v)]);
           }
           CHECK((extra == inf) == (total.size() == 1));
           if (extra < inf) CHECK(sum + extra == total[1]);
         });
}
