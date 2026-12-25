#include "tests/test.hpp"
#include "algo/data_structure/hash_table.hpp"
#include "algo/dp/profile_dp.hpp"

// 找到第一个空格，枚举盖住它的骨牌。
int brute_dominoes(vector<string>& a)
{
  int n = a.size(), m = a[0].size();
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < m; ++j)
    {
      if (a[i][j] == '#') continue;
      int s = 0;
      a[i][j] = '#';
      for (auto [x, y] : {pair{i + 1, j}, pair{i, j + 1}})
      {
        if (x == n || y == m || a[x][y] == '#') continue;
        a[x][y] = '#';
        s += brute_dominoes(a);
        a[x][y] = '.';
      }
      a[i][j] = '.';
      return s;
    }
  return 1;
}

// 从编号最小的格子出发走一圈回来，每个圈按两个方向各数一次。
int brute_loops(const vector<string>& a)
{
  int n = a.size(), m = a[0].size(), must = 0, s = 0;
  for (int i = 0; i < n * m; ++i)
    if (a[i / m][i % m] == '.') must |= 1LL << i;
  for (int start = 0; start < n * m; ++start)
  {
    if (a[start / m][start % m] == '#') continue;
    auto dfs = [&](auto& self, int u, int used) -> void
    {
      for (auto [dx, dy] : {pair{0, 1}, pair{1, 0}, pair{0, -1}, pair{-1, 0}})
      {
        int x = u / m + dx, y = u % m + dy, v = x * m + y;
        if (x < 0 || x >= n || y < 0 || y >= m || v < start || a[x][y] == '#') continue;
        if (v == start) s += popcount(u64(used)) > 2 && (used & must) == must;
        else if (!(used >> v & 1)) self(self, v, used | 1LL << v);
      }
    };
    dfs(dfs, start, 1LL << start);
  }
  return s / 2;
}

void test()
{
  auto grid = [](int n, int m, char c) { return vector<string>(n, string(m, c)); };
  CHECK(domino_tilings({"."}) == 0 && domino_tilings({"#"}) == 1);
  CHECK(domino_tilings({".."}) == 1 && domino_tilings({".", "."}) == 1);
  CHECK(domino_tilings(grid(3, 3, '.')) == 0);
  CHECK(domino_tilings(grid(3, 4, '#')) == 1);
  CHECK(domino_tilings(grid(8, 8, '.')) == 12988816);
  CHECK(domino_tilings(grid(12, 12, '.')) == 53060477521960000);
  CHECK(domino_tilings(grid(12, 12, '.'), 998244353) == 53060477521960000 % 998244353);

  for (char c : {'.', '*', '#'})
  {
    CHECK(single_loops(grid(1, 1, c)) == 0);
    CHECK(single_loops(grid(1, 6, c)) == 0 && single_loops(grid(6, 1, c)) == 0);
    CHECK(single_loops(grid(2, 2, c)) == (c != '#'));
  }
  // 外圈和里圈是两个分开的圈，不能算一条。
  CHECK(single_loops({".....", ".###.", ".#.#.", ".###.", "....."}) == 0);
  CHECK(single_loops({"..#..", "..#.."}) == 0 && single_loops({"**#**", "**#**"}) == 2);
  CHECK(single_loops(grid(5, 5, '.')) == 0 && single_loops(grid(8, 8, '.')) == 4638576);
  // 6×6 个点的网格图里共有这么多个圈。
  CHECK(single_loops(grid(6, 6, '*')) == 1222363);
  static const int big = single_loops(grid(12, 12, '.'));
  CHECK(big == 1076226888605605706);
  CHECK(single_loops(grid(12, 12, '.'), 998244353) == big % 998244353);

  // 比暴力能跑的更宽的网格：转置和左右翻转都不改变答案。
  stress("dp_profile_dp_flip",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 8), m = rnd(rng, 1, 8), p = rnd(rng, 0, 2);
           vector<string> a(n, string(m, '.')), b(m, string(n, '.'));
           for (auto& row : a)
             for (auto& c : row)
             {
               if (rnd(rng, 0, 9) < p) c = '#';
               else if (rnd(rng, 0, 1)) c = '*';
             }
           for (int i = 0; i < n; ++i)
             for (int j = 0; j < m; ++j) b[j][i] = a[i][j];
           record_case(n, m, a);
           int loops = single_loops(a), tiles = domino_tilings(a);
           CHECK(single_loops(b) == loops && domino_tilings(b) == tiles);
           for (auto& row : a) ranges::reverse(row);
           CHECK(single_loops(a) == loops && domino_tilings(a) == tiles);
         });
  stress("dp_profile_dp_domino",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 5), m = rnd(rng, 1, 5), p = rnd(rng, 0, 4);
           vector<string> a(n, string(m, '.'));
           for (auto& row : a)
             for (auto& c : row)
               if (rnd(rng, 0, 9) < p) c = '#';
           record_case(n, m, a);
           int want = brute_dominoes(a), mod = rnd(rng, 2, 20);
           CHECK(domino_tilings(a) == want);
           CHECK(domino_tilings(a, mod) == want % mod);
         });
  stress("dp_profile_dp_loop",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 5), m = rnd(rng, 1, 5);
           int p = rnd(rng, 0, 2), q = rnd(rng, 0, 10);
           vector<string> a(n, string(m, '.'));
           for (auto& row : a)
             for (auto& c : row)
             {
               if (rnd(rng, 0, 9) < p) c = '#';
               else if (rnd(rng, 0, 9) < q) c = '*';
             }
           record_case(n, m, a);
           int want = brute_loops(a), mod = rnd(rng, 2, 20);
           CHECK(single_loops(a) == want);
           CHECK(single_loops(a, mod) == want % mod);
         });
}
