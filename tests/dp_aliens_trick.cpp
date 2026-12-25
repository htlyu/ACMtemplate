#include "tests/test.hpp"
#include "algo/dp/aliens_trick.hpp"
#include "algo/dp/monotone_dp.hpp"

// 不相邻选数，个数不限，每选一个多付 x。keep_more 决定并列时取多还是取少。
pair<int, int> pick_apart(const vector<int>& a, int x, bool keep_more)
{
  int sign = keep_more ? -1 : 1;
  pair<int, int> no{0, 0}, yes{inf, 0};
  for (int i = 1; i < ssize(a); ++i)
  {
    pair<int, int> now{no.first + a[i] + x, no.second + sign};
    no = min(no, yes);
    yes = now;
  }
  auto [sum, cnt] = min(no, yes);
  return {sum, cnt * sign};
}

// 把 1 到 n 分段，一段花费是段和的平方加 x。
pair<int, int> split_square(const vector<int>& s, int x)
{
  int n = ssize(s) - 1, cnt = 0;
  auto cost = [&](int j, int i) { return (s[i] - s[j]) * (s[i] - s[j]) + x; };
  auto [f, p] = monotone_dp(n, cost);
  for (int i = n; i; i = p[i]) ++cnt;
  return {f[n], cnt};
}

void test()
{
  // 空的，只能选 0 个。
  CHECK(aliens_trick(0, -5, 5, [](int) { return pair<int, int>{0, 0}; }) == 0);
  // 一个数，选 0 个或 1 个。
  for (int k : {0, 1})
    CHECK(aliens_trick(k, -10, 10, [](int x) { return pick_apart({0, 7}, x, false); }) ==
          7 * k);
  // 增量 18 比最大的数 9 还大，范围要开够。
  CHECK(aliens_trick(2, -20, 20,
                     [](int x) { return pick_apart({0, 9, 0, 9}, x, false); }) == 18);
  // 全相同：所有个数共线，x 只有一个有用的值。
  for (bool more : {false, true})
  {
    vector<int> a(2001, 5);
    for (int k = 0; k <= 1000; k += 50)
      CHECK(aliens_trick(k, -100, 100, [&](int x) { return pick_apart(a, x, more); }) ==
            5 * k);
  }
  // 附加费到 1e18，x * k 超过 long long。每段 10 个，段和 10000。
  {
    int n = 20000, k = 2000, calls = 0;
    vector<int> s(n + 1);
    for (int i = 1; i <= n; ++i) s[i] = s[i - 1] + 1000;
    auto solve = [&](int x)
    {
      ++calls;
      return split_square(s, x);
    };
    CHECK(aliens_trick(k, 0, 1000000000000000000, solve) == k * 100000000);
    CHECK(calls <= 40);
  }

  // 随机下凸函数，并列时随便返回一个，范围刚好够用。
  stress("dp_aliens_trick",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 60), kind = rnd(rng, 0, 3);
           int m = kind == 0 ? 0 : kind == 1 ? 3 : kind == 2 ? 100 : 1000000000;
           vector<int> d(n + 1), g(n + 1);
           for (int i = 1; i <= n; ++i) d[i] = rnd(rng, -m, m);
           sort(d.begin() + 1, d.end());
           g[0] = rnd(rng, -m, m);
           for (int i = 1; i <= n; ++i) g[i] = g[i - 1] + d[i];
           int first = rnd(rng, 0, n), wide = rnd(rng, 0, 1) * 1000;
           record_case(g, first);
           int calls = 0;
           auto solve = [&](int x)
           {
             ++calls;
             vector<int> best;
             int sum = inf;
             for (int c = 0; c <= n; ++c)
             {
               int now = g[c] + x * c;
               if (now < sum) sum = now, best.clear();
               if (now == sum) best.push_back(c);
             }
             return pair{sum, best[rnd(rng, 0, ssize(best) - 1)]};
           };
           for (int k : {0LL, first, n})
           {
             calls = 0;
             CHECK(aliens_trick(k, -d[n] - wide, -d[1] + wide, solve) == g[k]);
             CHECK(calls <= 40);
           }
           // 范围只剩一个有用的 x，左右两侧的增量各试一次。
           if (first > 0)
             CHECK(aliens_trick(first, -d[first], -d[first], solve) == g[first]);
           if (first < n)
             CHECK(aliens_trick(first, -d[first + 1], -d[first + 1], solve) == g[first]);
           // 最多选 first 个：不收附加费就没超过时，直接用那次的花费。
           auto [sum, cnt] = solve(0);
           if (cnt > first) sum = aliens_trick(first, -d[n], -d[1], solve);
           CHECK(sum == *min_element(g.begin(), g.begin() + first + 1));
         });

  // 恰好选 k 个不相邻的数，与多开一维的 dp 对拍，最小最大都测。
  stress("dp_aliens_trick_apart",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 25), m = rnd(rng, 0, 1) ? 3 : 1000000000;
           vector<int> a(n + 1), b(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -m, m), b[i] = -a[i];
           int most = (n + 1) / 2, k = rnd(rng, 0, most);
           bool more = rnd(rng, 0, 1);
           record_case(a, k, more);
           auto naive = [&](const vector<int>& v)
           {
             vector no(k + 1, inf), yes(k + 1, inf);
             no[0] = 0;
             for (int i = 1; i <= n; ++i)
             {
               vector now(k + 1, inf);
               for (int c = 1; c <= k; ++c)
                 if (no[c - 1] < inf / 2) now[c] = no[c - 1] + v[i];
               for (int c = 0; c <= k; ++c) no[c] = min(no[c], yes[c]);
               yes = now;
             }
             return min(no[k], yes[k]);
           };
           int lim = 1000000000000;
           auto low = [&](int x) { return pick_apart(a, x, more); };
           CHECK(aliens_trick(k, -lim, lim, low) == naive(a));
           // 求最大：每选一个扣 x，花费取负。
           auto high = [&](int x)
           {
             pair<int, int> no{0, 0}, yes{-inf, 0};
             for (int i = 1; i <= n; ++i)
             {
               pair<int, int> now{no.first + a[i] - x, no.second + 1};
               no = max(no, yes);
               yes = now;
             }
             auto [sum, cnt] = max(no, yes);
             return pair{-sum, cnt};
           };
           CHECK(-aliens_trick(k, -lim, lim, high) == -naive(b));
         });

  // 恰好分 k 段，段和平方之和最小。
  stress("dp_aliens_trick_split",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 25), k = rnd(rng, 1, n), m = rnd(rng, 0, 20);
           vector<int> s(n + 1), f(n + 1, inf);
           for (int i = 1; i <= n; ++i) s[i] = s[i - 1] + rnd(rng, 0, m);
           record_case(s, k);
           f[0] = 0;
           for (int c = 1; c <= k; ++c)
           {
             vector<int> g(n + 1, inf);
             for (int i = c; i <= n; ++i)
               for (int j = c - 1; j < i; ++j)
                 g[i] = min(g[i], f[j] + (s[i] - s[j]) * (s[i] - s[j]));
             f = g;
           }
           auto solve = [&](int x) { return split_square(s, x); };
           CHECK(aliens_trick(k, 0, s[n] * s[n], solve) == f[n]);
         });
}
