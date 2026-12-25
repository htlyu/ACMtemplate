#include "tests/test.hpp"
#include "algo/data_structure/leftist_heap.hpp"

void test()
{
  // 空表、单点。
  LeftistHeap none({0});
  CHECK(none.find(0) == 0);
  LeftistHeap one({0, -7});
  CHECK(one.merge(1, 1) == 1 && one.top(1) == -7);
  one.add(1, 3);
  CHECK(one.replace_top(1, 9) == 1 && one.top(1) == 9);
  CHECK(one.pop(1) == 0 && one.find(1) == 0);

  // 值全相同时按编号弹出。
  LeftistHeap same(vector<int>(6, 4));
  for (int i = 5; i > 1; --i) same.merge(i, i - 1);
  for (int i = 1; i <= 5; ++i)
  {
    CHECK(same.find(3) == i && same.top(3) == 4);
    same.pop(3);
  }

  // 单调的长链，合并和弹出都不能递归过深。
  const int len = 100000;
  for (int sign : {1, -1})
  {
    vector<int> a(len + 1);
    for (int i = 1; i <= len; ++i) a[i] = i * sign;
    LeftistHeap h(a);
    for (int i = 2; i <= len; ++i) h.merge(i - 1, i);
    h.add(1, 1000000000);
    sort(a.begin() + 1, a.end());
    for (int i = 1; i <= len; ++i)
    {
      CHECK(h.top(1) == a[i] + 1000000000);
      h.pop(1);
    }
    CHECK(h.find(len) == 0);
  }

  // 加数累计到 10¹⁵，中间有别的堆并进来；弹空一堆不影响别的堆。
  LeftistHeap big({0, 1000000000, -1000000000, 5, 6});
  big.merge(1, 2);
  for (int i = 0; i < 1000000; ++i) big.add(1, 1000000000);
  CHECK(big.top(1) == 999999000000000);
  CHECK(big.pop(3) == 0 && big.merge(4, 2) == 4);
  CHECK(big.pop(1) == 2 && big.pop(1) == 1 && big.top(4) == 1000001000000000);
  CHECK(big.pop(2) == 0 && big.find(4) == 0 && big.find(3) == 0);

  stress("data_structure_leftist_heap",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 30), lim = rnd(rng, 0, 1) ? 3 : 1000000000;
           vector<int> a(n + 1), id(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -lim, lim);
           record_case(a);
           LeftistHeap h(a);
           // 暴力：每堆一个集合，存 值和编号。id 记每个点属于哪堆，堆空了记 0。
           vector<set<pair<int, int>>> s(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             id[i] = i;
             s[i].insert({a[i], i});
           }
           auto head = [&](int g) { return s[g].empty() ? 0 : s[g].begin()->second; };
           for (int q = 0; q < 120; ++q)
           {
             int op = rnd(rng, 0, 4), x = rnd(rng, 1, n), y = rnd(rng, 1, n);
             int v = rnd(rng, -lim, lim), g = id[x];
             record_case(op, x, y, v);
             if (op <= 1 && g && id[y])
             {
               int b = id[y];
               if (g != b)
               {
                 s[g].insert(s[b].begin(), s[b].end());
                 s[b].clear();
                 replace(id.begin() + 1, id.end(), b, g);
               }
               CHECK(h.merge(x, y) == head(g));
             }
             else if (op == 2 && g)
             {
               s[g].erase(s[g].begin());
               CHECK(h.pop(x) == head(g));
               if (s[g].empty()) replace(id.begin() + 1, id.end(), g, 0LL);
             }
             else if (op == 3 && g)
             {
               set<pair<int, int>> now;
               for (auto [w, i] : s[g]) now.insert({w + v, i});
               s[g] = now;
               h.add(x, v);
             }
             else if (op == 4 && g)
             {
               int i = head(g);
               s[g].erase(s[g].begin());
               s[g].insert({v, i});
               CHECK(h.replace_top(x, v) == head(g));
             }
             for (int i = 1; i <= n; ++i)
             {
               CHECK(h.find(i) == head(id[i]));
               if (id[i]) CHECK(h.top(i) == s[id[i]].begin()->first);
               // 右边必须是短的一边，否则结果对但会变慢。
               auto& p = h.t[i];
               CHECK(h.t[p.ls].dis >= h.t[p.rs].dis && p.dis == h.t[p.rs].dis + 1);
             }
           }
         });
}
