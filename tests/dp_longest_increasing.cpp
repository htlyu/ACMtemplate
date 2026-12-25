#include "tests/test.hpp"
#include "algo/dp/longest_increasing.hpp"

// 平方暴力：best[i] 是以 a[i] 结尾的最长长度。
int naive_increasing(const vector<int>& a, bool equal)
{
  int n = a.size() - 1, res = 0;
  vector<int> best(n + 1, 1);
  for (int i = 1; i <= n; ++i)
  {
    for (int j = 1; j < i; ++j)
      if (a[j] < a[i] || (equal && a[j] == a[i])) best[i] = max(best[i], best[j] + 1);
    res = max(res, best[i]);
  }
  return res;
}

void check_increasing(const vector<int>& a, bool equal, int want)
{
  auto p = longest_increasing(a, equal);
  CHECK(ssize(p) == want);
  for (int i = 0; i < want; ++i)
  {
    CHECK(1 <= p[i] && p[i] < ssize(a));
    if (!i) continue;
    CHECK(p[i - 1] < p[i]);
    CHECK(equal ? a[p[i - 1]] <= a[p[i]] : a[p[i - 1]] < a[p[i]]);
  }
}

// 枚举选哪些数，只用于很短的数组。
int subset_increasing(const vector<int>& a, bool equal)
{
  int n = a.size() - 1, res = 0;
  for (int mask = 0; mask < 1 << n; ++mask)
  {
    int last = -inf, c = 0;
    bool ok = true;
    for (int i = 1; i <= n; ++i)
    {
      if (!(mask >> (i - 1) & 1)) continue;
      ok &= equal ? last <= a[i] : last < a[i];
      last = a[i];
      ++c;
    }
    if (ok) res = max(res, c);
  }
  return res;
}

void test()
{
  CHECK(longest_increasing({0}).empty() && longest_increasing({0}, true).empty());
  CHECK(longest_increasing({0, -7}) == vector<int>{1});
  CHECK(longest_increasing({0, 3, 1, 2, 2, 5}) == vector<int>{2, 4, 5});
  CHECK(longest_increasing({0, 3, 1, 2, 2, 5}, true) == vector<int>{2, 3, 4, 5});

  // 数值到 10 的 18 次方，两端都有重复。
  int big = 1e18;
  check_increasing({0, big, -big, -big, 0, big, big}, false, 3);
  check_increasing({0, big, -big, -big, 0, big, big}, true, 5);

  // 长度不超过 6、数值 0 到 3 的数组全部试一遍。
  for (int n = 0; n <= 6; ++n)
    for (int code = 0; code < 1 << (2 * n); ++code)
    {
      vector<int> a(n + 1);
      for (int i = 1; i <= n; ++i) a[i] = code >> (2 * (i - 1)) & 3;
      for (bool equal : {false, true})
        check_increasing(a, equal, subset_increasing(a, equal));
    }

  // 递增、递减、全相同的大数组。
  int n = 200000;
  vector<int> up(n + 1), down(n + 1), same(n + 1, -5);
  for (int i = 1; i <= n; ++i) up[i] = i, down[i] = -i;
  for (bool equal : {false, true})
  {
    check_increasing(up, equal, n);
    check_increasing(down, equal, 1);
    check_increasing(same, equal, equal ? n : 1);
  }

  stress("dp_longest_increasing",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 60), m = rnd(rng, 0, 2);
           m = m == 0 ? 3 : m == 1 ? 30 : 1000000000;
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -m, m);
           record_case(a);
           for (bool equal : {false, true})
             check_increasing(a, equal, naive_increasing(a, equal));
         });
}
