#include "tests/test.hpp"
#include "algo/dp/digit_dp.hpp"

bool digit_ok(int x)
{
  string s = to_string(x);
  for (int i = 1; i < ssize(s); ++i)
    if (abs(s[i] - s[i - 1]) < 2) return false;
  return true;
}

// 大数对拍：从 1 位数开始往前接数字，按长度和首位数个数，再逐位和上界比。
// cnt[len][x] 是长 len、首位为 x 的合格串数，首位可以是 0。
int digit_naive(int n)
{
  if (n < 0) return 0;
  string s = to_string(n);
  int m = s.size();
  vector cnt(m + 1, vector<int>(10));
  for (int x = 0; x < 10; ++x) cnt[1][x] = 1;
  for (int len = 2; len <= m; ++len)
    for (int x = 0; x < 10; ++x)
      for (int y = 0; y < 10; ++y)
        if (abs(x - y) >= 2) cnt[len][x] += cnt[len - 1][y];
  // 0 自己，加上位数比 n 少的正数。
  int res = 1;
  for (int len = 1; len < m; ++len)
    for (int x = 1; x < 10; ++x) res += cnt[len][x];
  // 位数和 n 一样，前 i 位与 n 相同，第 i 位更小。
  for (int i = 0; i < m; ++i)
  {
    for (int x = i == 0; x < s[i] - '0'; ++x)
      if (i == 0 || abs(x - (s[i - 1] - '0')) >= 2) res += cnt[m - i][x];
    if (i && abs(s[i] - s[i - 1]) < 2) return res;
  }
  return n ? res + 1 : res;
}

void test()
{
  static DigitDp t;
  CHECK(t.count(0, 0) == 1);
  CHECK(t.count(1, 10) == 9);
  CHECK(t.count(25, 50) == 20);
  CHECK(t.count(11, 11) == 0 && t.count(13, 13) == 1);
  CHECK(t.below(0) == 0 && t.below(1) == 1);

  // 从 0 数到 20 万，每个前缀都和逐个判断的结果一样。
  int sum = 0;
  for (int i = 0; i <= 200000; ++i)
  {
    CHECK(t.below(i) == sum && t.count(i, i) == digit_ok(i));
    sum += digit_ok(i);
    CHECK(digit_naive(i) == sum);
  }
  // 每个 10 的幂附近，位数刚好变化。
  for (int p = (int)1e18; p; p /= 10)
    for (int x : {p - 1, p, p + 1}) CHECK(t.count(0, x) == digit_naive(x));

  stress("dp_digit_dp",
         [](mt19937_64& rng)
         {
           int top = 1;
           for (int k = rnd(rng, 0, 18); k; --k) top *= 10;
           int l = rnd(rng, 0, top), r = rnd(rng, l, top);
           record_case(l, r);
           CHECK(t.count(l, r) == digit_naive(r) - digit_naive(l - 1));
           CHECK(t.count(l, l) == digit_ok(l));
           int e = min(r, l + 50), c = 0;
           for (int x = l; x <= e; ++x) c += digit_ok(x);
           CHECK(t.count(l, e) == c);
         });
}
