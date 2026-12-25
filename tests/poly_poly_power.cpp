#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"
#include "algo/poly/poly_inverse.hpp"
#include "algo/poly/poly_log.hpp"
#include "algo/poly/poly_exp.hpp"
#include "algo/poly/poly_power.hpp"

// 两重循环相乘，只留前 n 项
Poly slow_power_mul(const Poly& a, const Poly& b)
{
  int n = a.size();
  Poly c(n);
  for (int i = 0; i < n; ++i)
    for (int j = 0; i + j < n; ++j) c[i + j] = (c[i + j] + (int)a[i] * b[j]) % mod;
  return c;
}

// 按十进制从高位到低位算：每读一位，结果先求 10 次方，再乘 f 的这一位次方
// 不对指数取模，也不用 ln 和 exp
Poly slow_poly_power(const Poly& f, const string& k)
{
  Poly r(f.size());
  if (r.empty()) return r;
  r[0] = 1;
  for (char c : k)
  {
    Poly a = slow_power_mul(r, r), b = slow_power_mul(a, a);
    r = slow_power_mul(slow_power_mul(b, b), a);
    for (int i = '0'; i < c; ++i) r = slow_power_mul(r, f);
  }
  return r;
}

// 说明里的写法：把字符串指数缩小到 long long 内
int reduce_power_exponent(const string& s)
{
  const int P = mod * (mod - 1);
  u64 k = 0;
  for (char c : s) k = (k * 10 + c - '0') % P;
  if (s.size() > 17) k += P;
  return k;
}

void test()
{
  const int P = mod * (mod - 1), big = 9e18;
  CHECK(poly_power({}, 0).empty() && poly_power({}, 5).empty());
  CHECK(poly_power({0}, 0) == Poly{1} && poly_power({0}, big) == Poly{0});
  CHECK(poly_power({3}, 4) == Poly{81} && poly_power({3}, mod - 1) == Poly{1});
  CHECK(poly_power(Poly(20), 1) == Poly(20) && poly_power({0, 0, 0}, 0) == Poly{1, 0, 0});
  CHECK(poly_power({0, 1, 1, 0, 0}, 2) == Poly{0, 0, 1, 2, 1});
  CHECK(poly_power({0, 2, 2, 0, 0}, 3) == Poly{0, 0, 0, 8, 24});
  // z · k 恰好是 n - 1、n，以及乘起来会溢出
  CHECK(poly_power({0, 5, 7, 1}, 3) == Poly{0, 0, 0, 125});
  CHECK(poly_power({0, 5, 7, 1}, 4) == Poly(4) &&
        poly_power({0, 0, 1, 1}, big) == Poly(4));
  // k 是 mod 的倍数时，前 mod 项里只剩常数项
  CHECK(poly_power({2, 3, 4}, mod) == Poly{2, 0, 0});
  CHECK(poly_power({2, 3, 4}, P) == Poly{1, 0, 0});
  // 指数恰好是 P：常数项是 0 时答案全是 0，不能当成 0 次方
  CHECK(reduce_power_exponent(to_string(P)) == P);
  CHECK(poly_power({0, 1, 1}, reduce_power_exponent(to_string(P))) == Poly(3));

  // 每个小长度配每种低位零个数
  for (int n = 1; n <= 20; ++n)
    for (int z = 0; z <= n; ++z)
      for (int k = 0; k <= n + 1; ++k)
      {
        Poly f(n);
        for (int i = z; i < n; ++i) f[i] = mod - 1 - i;
        CHECK(poly_power(f, k) == slow_poly_power(f, to_string(k)));
      }
  // 中等长度，在 2 的幂附近，块长大于 1，系数随机，直接和暴力比
  {
    mt19937_64 rng(11);
    for (int n : {127, 128, 129, 255, 256, 257, 1023, 1024, 1025})
      for (int z : {0, 3})
      {
        Poly f(n);
        for (int i = z; i < n; ++i) f[i] = rng() % mod;
        for (int k : {(int)7, mod + 3})
          if (n < 300 || k == 7)
            CHECK(poly_power(f, k) == slow_poly_power(f, to_string(k)));
      }
    // 指数取到 long long 上限
    const int top = 9223372036854775807;
    for (int z : {0, 1, 2})
    {
      Poly f(40);
      for (int i = z; i < 40; ++i) f[i] = rng() % mod;
      CHECK(poly_power(f, top) == slow_poly_power(f, to_string(top)));
    }
  }
  // 大长度：1 + x 的 k 次方是组合数
  for (int n : {1 << 17, (1 << 17) + 1, 500000})
    for (int k : {(int)1000, mod - 1, mod + 12345, big})
    {
      Poly f(n), inv(n, 1);
      f[0] = f[1] = 1;
      for (int i = 2; i < n; ++i) inv[i] = (mod - mod / i) * inv[mod % i] % mod;
      Poly h = poly_power(f, k);
      CHECK((int)h.size() == n);
      for (int i = 0, c = 1; i < n; ++i)
      {
        CHECK(h[i] == c);
        if (i + 1 < n) c = c * ((k % mod + mod - i) % mod) % mod * inv[i + 1] % mod;
      }
    }
  // 大长度，前面带连续零：指数相加等于结果相乘
  {
    mt19937_64 rng(7);
    int n = 200000;
    Poly f(n);
    for (int i = 1000; i < n; ++i) f[i] = rng() % mod;
    Poly h = convolve(poly_power(f, 30), poly_power(f, 47));
    h.resize(n);
    CHECK(poly_power(f, 77) == h);
    CHECK(poly_power(f, 1) == f && poly_power(f, 200) == Poly(n));
    Poly g = convolve(f, f);
    g.resize(n);
    CHECK(poly_power(f, 2) == g);
  }

  stress("poly_poly_power",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, rnd(rng, 0, 1) ? 10 : 60), t = rnd(rng, 0, 3);
           Poly f(n);
           for (u32& x : f) x = t == 0 ? mod - 1 : t == 1 ? 1 : rng() % mod;
           // 大部分系数是 0
           if (t == 2)
             for (u32& x : f)
               if (rng() % 8) x = 0;
           // 低位放一段连续零，多数时候很短
           int z = rnd(rng, 0, 1) ? 0 : rnd(rng, 0, rnd(rng, 0, 3) ? min<int>(n, 3) : n);
           fill(f.begin(), f.begin() + z, 0);
           // 指数有四种：很小、long long 内、字符串、特殊值附近
           int type = rnd(rng, 0, 3);
           string k;
           if (type == 0) k = to_string(rnd(rng, 0, 12));
           if (type == 1) k = to_string(rnd(rng, 0, (int)9e18));
           if (type == 2)
           {
             k = to_string(rnd(rng, 1, 9));
             for (int i = rnd(rng, 10, 40); i; --i) k += char('0' + rnd(rng, 0, 9));
           }
           if (type == 3)
           {
             int a[] = {mod, mod - 1, mod * (mod - 1), 2 * mod * (mod - 1)};
             k = to_string(a[rnd(rng, 0, 3)] + rnd(rng, -2, 2));
           }
           record_case(f, k);
           Poly want = slow_poly_power(f, k);
           CHECK(poly_power(f, reduce_power_exponent(k)) == want);
           if (type != 2) CHECK(poly_power(f, stoll(k)) == want);
         });
}
