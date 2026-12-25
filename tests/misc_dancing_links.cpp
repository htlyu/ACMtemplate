#include "tests/test.hpp"
#include "algo/misc/dancing_links.hpp"

// 数独：每行是在某格填某数，返回找到的解数，最多数到 limit，s 改成最后一组解。
int solve_sudoku(string& s, int limit)
{
  DancingLinks d(324);
  vector<array<int, 2>> put(1);
  for (int p = 0; p < 81; ++p)
    for (int v = 1; v <= 9; ++v)
    {
      if (s[p] != '.' && s[p] != '0' + v) continue;
      int i = p / 9, j = p % 9, b = i / 3 * 3 + j / 3;
      d.add_row({p + 1, 81 + 9 * i + v, 162 + 9 * j + v, 243 + 9 * b + v});
      put.push_back({p, v});
    }
  int count = 0;
  d.exact(
      [&]
      {
        for (int w : d.ans) s[put[w][0]] = '0' + put[w][1];
        return ++count == limit;
      });
  return count;
}

void test()
{
  {
    string s = "8..........36......7..9.2...5...7.......457.....1...3...1....68..85...1."
               ".9....4..";
    CHECK(solve_sudoku(s, 2) == 1);
    CHECK(s == "81275364994368217567549128315423789636984572128716953452197436843852"
               "6917796318452");
    // 同一行放两个 1，没有解；空盘的解很多。
    string bad = "11" + string(79, '.'), empty(81, '.');
    CHECK(solve_sudoku(bad, 2) == 0);
    CHECK(solve_sudoku(empty, 50) == 50);
  }
  // n 皇后的解数。斜线是可选列。
  const vector<int> queens{1, 1, 0, 0, 2, 10, 4, 40, 92};
  for (int n = 0; n <= 8; ++n)
  {
    DancingLinks d(2 * n, max(4 * n - 2, 0LL));
    for (int i = 1; i <= n; ++i)
      for (int j = 1; j <= n; ++j)
        d.add_row({i, n + j, 2 * n + i + j - 1, 5 * n - 1 + i - j});
    int count = 0;
    CHECK(!d.exact([&] { return ++count, false; }));
    CHECK(count == queens[n]);
  }
  {
    // 超过 64 列，每行只盖一列；再加一行盖住全部。
    DancingLinks d(130);
    CHECK(!d.exact() && d.min_cover() == inf);
    vector<int> all(130);
    for (int c = 1; c <= 130; ++c) d.add_row({all[c - 1] = c});
    CHECK(d.exact() && ssize(d.ans) == 130 && d.min_cover() == 130);
    d.add_row(all);
    CHECK(d.min_cover() == 1 && d.ans == vector<int>{131});
  }
  stress("misc_dancing_links",
         [](mt19937_64& rng)
         {
           int m = rnd(rng, 0, 7), k = rnd(rng, 0, 3), n = rnd(rng, 0, 10);
           int density = rnd(rng, 10, 90);
           DancingLinks d(m, k);
           vector<int> mask(1);
           auto add = [&]
           {
             vector<int> cols;
             int s = 0;
             for (int c = 1; c <= m + k; ++c)
               if (rnd(rng, 1, 100) <= density) cols.push_back(c), s |= 1LL << (c - 1);
             ranges::shuffle(cols, rng);
             record_case(cols);
             mask.push_back(s);
             CHECK(d.add_row(cols) == ssize(mask) - 1);
           };
           record_case(m, k, n);
           for (int i = 0; i < n; ++i) add();
           // 求完再加一行，再求一遍，检查链表有没有恢复。
           for (int round = 0; round < 2; ++round, add())
           {
             int full = (1LL << m) - 1, best = inf, rows = ssize(mask) - 1;
             set<vector<int>> want, got;
             for (int s = 0; s < 1LL << rows; ++s)
             {
               int cover = 0;
               bool once = true;
               vector<int> pick;
               for (int i = 1; i <= rows; ++i)
                 if (s >> (i - 1) & 1)
                 {
                   once &= !(cover & mask[i]);
                   // 只含可选列或空的行，精确覆盖不会去选。
                   once &= (mask[i] & full) != 0;
                   cover |= mask[i];
                   pick.push_back(i);
                 }
               if ((cover & full) != full) continue;
               best = min(best, ssize(pick) + 0LL);
               if (once) want.insert(pick);
             }
             auto sorted = [&]
             {
               auto a = d.ans;
               ranges::sort(a);
               return a;
             };
             CHECK(d.exact() == !want.empty());
             CHECK(want.empty() ? d.ans.empty() : want.contains(sorted()));
             // 每组解只能报告一次。
             CHECK(!d.exact([&] { return !got.insert(sorted()).second; }));
             CHECK(got == want);
             CHECK(d.min_cover() == best);
             int cover = 0;
             for (int w : d.ans) cover |= mask[w];
             CHECK(best == inf ? d.ans.empty()
                               : (cover & full) == full && ssize(d.ans) == best);
           }
         });
  stress("misc_dancing_links_cover",
         [](mt19937_64& rng)
         {
           // 列数超过 64，bitset 要用好几个整数。枚举行的子集来对拍。
           int m = rnd(rng, 60, 140), n = rnd(rng, 1, 10), density = rnd(rng, 30, 95);
           DancingLinks d(m);
           vector<bitset<140>> a(n);
           bitset<140> full;
           for (int i = 0; i < m; ++i) full[i] = 1;
           for (auto& row : a)
           {
             vector<int> cols;
             for (int c = 1; c <= m; ++c)
               if (rnd(rng, 1, 100) <= density) cols.push_back(c), row[c - 1] = 1;
             d.add_row(cols);
           }
           int best = inf;
           for (int s = 0; s < 1LL << n; ++s)
           {
             bitset<140> cover;
             for (int i = 0; i < n; ++i)
               if (s >> i & 1) cover |= a[i];
             if (cover == full) best = min(best, (int)popcount((u64)s));
           }
           CHECK(d.min_cover() == best);
         });
  stress("misc_dancing_links_dp",
         [](mt19937_64& rng)
         {
           // 行多、每行盖得少，搜索更深。按列集合做动态规划来对拍。
           int m = rnd(rng, 1, 9), k = rnd(rng, 0, 2), n = rnd(rng, 0, 24);
           int density = rnd(rng, 8, 45), full = (1LL << m) - 1, size = 1LL << (m + k);
           record_case(m, k, n);
           DancingLinks d(m, k);
           vector<int> mask, best(full + 1, inf), ways(size);
           for (int i = 0; i < n; ++i)
           {
             int s = 0;
             vector<int> cols;
             for (int c = 0; c < m + k; ++c)
               if (rnd(rng, 1, 100) <= density) s |= 1LL << c;
             // 多放一些完全相同的行。
             if (i && rnd(rng, 1, 5) == 1) s = mask[rnd(rng, 0, i - 1)];
             for (int c = 0; c < m + k; ++c)
               if (s >> c & 1) cols.push_back(c + 1);
             record_case(cols);
             d.add_row(cols);
             mask.push_back(s);
           }
           best[0] = 0, ways[0] = 1;
           for (int s = 0; s <= full; ++s)
             for (int x : mask)
               if (best[s] < inf)
                 best[s | (x & full)] = min(best[s | (x & full)], best[s] + 1);
           // ways[s] 是恰好盖住集合 s 的选法数，每行最多用一次。
           for (int x : mask)
             for (int s = size; (x & full) && s--;)
               if (!(s & x)) ways[s | x] += ways[s];
           int want = 0, got = 0;
           for (int s = 0; s < size; ++s)
             if ((s & full) == full) want += ways[s];
           d.exact([&] { return ++got, false; });
           CHECK(got == want);
           CHECK(d.min_cover() == best[full]);
           int cover = 0;
           for (int w : d.ans) cover |= mask[w - 1];
           if (best[full] < inf)
             CHECK((cover & full) == full && ssize(d.ans) == best[full]);
         });
}
