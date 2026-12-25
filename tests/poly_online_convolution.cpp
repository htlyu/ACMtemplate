#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"
#include "algo/poly/online_convolution.hpp"

void test()
{
  auto plain = [](int i, int s) { return i ? s : 1; };
  // 长度 0、1，g 为空、g 比 n 长
  CHECK(online_convolution(0, {}, plain).empty());
  CHECK(online_convolution(1, {}, plain) == Poly{1});
  CHECK(online_convolution(3, {}, plain) == Poly{1, 0, 0});
  CHECK(online_convolution(5, {0, 1, 1}, plain) == Poly{1, 1, 2, 3, 5});
  CHECK(online_convolution(2, {9, 1, 1, 5, 5, 5, 5}, plain) == Poly{1, 1});
  // g 全是 1：f[i] 是 2 的 i-1 次方。长度跨过块长 65536
  {
    int n = 200000;
    Poly f = online_convolution(n, Poly(n, 1), plain);
    for (int i = 0, w = 1; i < n; ++i)
    {
      CHECK(f[i] == w);
      if (i) w = w * 2 % mod;
    }
  }
  // 系数取到最大，检查累加不溢出。g 每项是 -1，所以 f 是 1, -1, 0, 0, ...
  // 另让转移恒返回 mod-1，和就是 i 个 1 相加
  {
    int n = 70000;
    Poly g(n, mod - 1), f = online_convolution(n, g, plain);
    for (int i = 0; i < n; ++i) CHECK(f[i] == (i == 0 ? 1 : i == 1 ? mod - 1 : 0));
    online_convolution(n, g,
                       [&](int i, int s)
                       {
                         CHECK(s == i);
                         return mod - 1;
                       });
  }
  // 块长 16、256、4096 的边界前后，与两重循环比较
  for (int n :
       {15, 16, 17, 32, 240, 255, 256, 257, 272, 3840, 4095, 4096, 4097, 4112, 4353})
  {
    Poly g(n), want(n);
    for (int i = 0; i < n; ++i) g[i] = mod - 1 - i;
    auto step = [](int i, int s) { return (s * (i + 3) + 7) % mod; };
    for (int i = 0; i < n; ++i)
    {
      int s = 0;
      for (int j = 0; j < i; ++j) s = (s + (int)want[j] * g[i - j]) % mod;
      want[i] = step(i, s);
    }
    CHECK(online_convolution(n, g, step) == want);
  }
  // 大随机：f 应等于 1 加 f 乘 g。长度超过 2 的 20 次方，用到最高一层
  {
    int n = 1048600;
    mt19937_64 rng(7);
    Poly g(n);
    for (int i = 1; i < n; ++i) g[i] = rng() % mod;
    Poly f = online_convolution(n, g, plain), h = convolve(f, g);
    for (int i = 0; i < n; ++i) CHECK((h[i] + !i) % mod == f[i]);
  }
  stress("poly_online_convolution",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, rnd(rng, 0, 9) ? 40 : 600);
           if (rnd(rng, 0, 199) == 0) n = rnd(rng, 4000, 5000);
           int m = rnd(rng, 0, n + 5), hi = rnd(rng, 0, 1) ? mod - 1 : rnd(rng, 0, 2);
           mt19937_64 r(rnd(rng, 0, mod));
           Poly g(m), a(n), b(n), want(n);
           for (u32& x : g) x = r() % (hi + 1);
           for (u32& x : a) x = r() % (hi + 1);
           for (u32& x : b) x = r() % (hi + 1);
           record_case(n, m, hi);
           // 转移同时用到 i、卷积和、上一项
           int last = 0, cnt = 0;
           auto step = [&](int i, int s) { return (a[i] * s + b[i] + last) % mod; };
           for (int i = 0; i < n; ++i)
           {
             int s = 0;
             for (int j = max(0LL, i - m + 1); j < i; ++j)
               s = (s + (int)want[j] * g[i - j]) % mod;
             want[i] = last = step(i, s);
           }
           last = 0;
           Poly f = online_convolution(n, g,
                                       [&](int i, int s)
                                       {
                                         CHECK(i == cnt++);
                                         return last = step(i, s);
                                       });
           CHECK(f == want && cnt == n);
         });
  // 指数函数：i · f[i] 等于 (i-j) · a[i-j] · f[j] 之和。a = cx 时 f[i] = c^i / i!
  stress("poly_online_convolution_exp",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 300), c = rnd(rng, 0, mod - 1);
           vector<int> inv(n + 1, 1);
           for (int i = 2; i <= n; ++i) inv[i] = (mod - mod / i) * inv[mod % i] % mod;
           Poly f = online_convolution(n, {0, (u32)c}, [&](int i, int s)
                                       { return i ? s * inv[i] % mod : 1; });
           for (int i = 0, w = 1; i < n; ++i)
           {
             CHECK(f[i] == w);
             w = w * c % mod * inv[i + 1] % mod;
           }
         });
}
