#include "tests/test.hpp"
#include "algo/math/floor_sum.hpp"

// 逐项相加，返回精确的和，以及三种取模后的和
array<int, 4> slow_floor_sum(int n, int a, int b, int m)
{
  const int P = 998244353;
  array<int, 4> s{};
  for (int i = 0; i <= n; ++i)
  {
    int v = (a * i + b) / m;
    s[0] += v;
    s[1] = (s[1] + v) % P;
    s[2] = (s[2] + v % P * (v % P)) % P;
    s[3] = (s[3] + v % P * i) % P;
  }
  return s;
}

void compare(int n, int a, int b, int m)
{
  auto s = slow_floor_sum(n, a, b, m);
  CHECK(floor_sum(n, a, b, m) == s[0]);
  auto [x, y, z] = floor_sums(n, a, b, m);
  CHECK(x == s[1] && y == s[2] && z == s[3]);
}

void test()
{
  // 小范围全部核对，含 n = 0、a = 0、b = 0、m = 1、a 与 m 相等
  for (int n = 0; n <= 7; ++n)
    for (int a = 0; a <= 9; ++a)
      for (int b = 0; b <= 9; ++b)
        for (int m = 1; m <= 9; ++m) compare(n, a, b, m);
  const int B = 1000000000, P = 998244353;
  // 全部取到 10^9。a = b = m 时第 i 项是 i + 1
  CHECK(floor_sum(B, B, B, B) == (B + 1) * (B + 2) / 2);
  CHECK(floor_sum(B, 0, B - 1, B) == 0);
  CHECK(floor_sums(B, B, B, B).sum == (B + 1) * (B + 2) / 2 % P);
  // m = 1，第 i 项是 B * (i + 1)，用 i128 直接算公式
  {
    i128 n = B, s1 = n * (n + 1) / 2, s2 = n * (n + 1) * (2 * n + 1) / 6;
    auto [x, y, z] = floor_sums(B, B, B, 1);
    CHECK(x == ((s1 + n + 1) % P * B % P));
    CHECK(y == ((s2 + 2 * s1 + n + 1) % P * B % P * B % P));
    CHECK(z == ((s2 + s1) % P * B % P));
  }
  // 相邻斐波那契数，轮数最多
  compare(200000, 433494437, 701408733 - 1, 701408733);
  compare(200000, B, B, B - 1);
  // n 大，a / m 和 b / m 也大，整数部分和余下部分都要取模
  compare(200000, B, B, 7);
  compare(200000, B - 1, B - 7, 12345);
  stress("math_floor_sum",
         [](mt19937_64& rng)
         {
           int w = 1LL << rnd(rng, 0, 29);
           int n = rnd(rng, 0, 300), a = rnd(rng, 0, w), b = rnd(rng, 0, w);
           int m = rnd(rng, 1, rnd(rng, 0, 1) ? w : 20);
           record_case(n, a, b, m);
           compare(n, a, b, m);
           // n 很大时从中间断开，两段分别求再拼起来，结果应当一样
           n = rnd(rng, 1, 1000000000), m = rnd(rng, 1, 1000000000);
           a = rnd(rng, 0, min(m, 1000000000 / m)), b = rnd(rng, 0, m - 1);
           int k = rnd(rng, 0, min(n - 1, 1000000000 / max(a, 1LL) - 1));
           record_case(n, a, b, m, k);
           int c = a * (k + 1) + b, r = n - k - 1;
           CHECK(floor_sum(n, a, b, m) == floor_sum(k, a, b, m) + floor_sum(r, a, c, m));
           auto s = floor_sums(n, a, b, m), x = floor_sums(k, a, b, m);
           auto y = floor_sums(r, a, c, m);
           const int P = 998244353;
           CHECK(s.sum == floor_sum(n, a, b, m) % P);
           CHECK(s.square == (x.square + y.square) % P);
           CHECK(s.weighted == (x.weighted + y.weighted + (k + 1) % P * y.sum) % P);
         });
}
