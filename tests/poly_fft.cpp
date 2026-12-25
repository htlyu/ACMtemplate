#include "tests/test.hpp"
#include "algo/poly/fft.hpp"

void test()
{
  // 平方暴力，数都是整数，结果没有误差。
  auto slow = [](const vector<double>& a, const vector<double>& b)
  {
    vector<int> c(a.empty() || b.empty() ? 0 : a.size() + b.size() - 1);
    for (int i = 0; i < ssize(a); ++i)
      for (int j = 0; j < ssize(b); ++j) c[i + j] += (int)a[i] * (int)b[j];
    return c;
  };
  CHECK(fft_convolve({}, {1, 2}).empty() && fft_convolve({1}, {}).empty());
  CHECK(fft_convolve({3}, {4}) == vector<double>{12});
  {
    auto c = fft_convolve({0.5, 1.5}, {2, 4});
    CHECK(c.size() == 3 && abs(c[0] - 1) < 1e-12 && abs(c[1] - 5) < 1e-12 &&
          abs(c[2] - 6) < 1e-12);
  }
  // 安全范围的边界：长边项数乘两边最大值不超过 1e14，每个数都取正负最大。
  // 符号每 4 个一循环，所以期望值能按整周期数个数，用整数准确算出。
  for (auto [n, m] : vector<pair<int, int>>{{1, 1},
                                            {2, 2},
                                            {3, 2},
                                            {1000, 1000},
                                            {65537, 65536},
                                            {200000, 70000},
                                            {524288, 524288},
                                            {1000000, 1},
                                            {3, 1000000},
                                            {1000000, 1000000}})
    for (int t = 0; t < 3; ++t)
    {
      const int sign[3][4] = {{1, 1, 1, 1}, {1, -1, 1, -1}, {1, 1, -1, -1}};
      auto& s = sign[t];
      int A = sqrt(1e14 / max(n, m)), B = 1e14 / max(n, m) / A;
      vector<double> a(n), b(m);
      for (int i = 0; i < n; ++i) a[i] = A * s[i % 4];
      for (int i = 0; i < m; ++i) b[i] = B * s[i % 4];
      auto c = fft_convolve(a, b);
      CHECK(ssize(c) == n + m - 1);
      double worst = 0;
      for (int k = 0; k < ssize(c); ++k)
      {
        int l = max((int)0, k - m + 1), r = min(k, n - 1), sum = 0;
        for (int i = l; i < l + 4; ++i)
          // 与 i 除以 4 余数相同、且在 [l, r] 里的有几个
          sum += (r - i + 4) / 4 * s[i % 4] * s[(k - i % 4 + 4) % 4];
        worst = max(worst, abs(c[k] - sum * A * B));
      }
      CHECK(worst < 0.25);
    }
  {
    // 一长一短的小数，直接用 long double 两重循环比较。
    mt19937_64 rng(1);
    vector<double> a(300000), b(9);
    for (double& x : a) x = (rng() >> 11) * 0x1p-53;
    for (double& x : b) x = (rng() >> 11) * 0x1p-53;
    auto c = fft_convolve(a, b), d = fft_convolve(b, a);
    for (int k = 0; k < ssize(c); ++k)
    {
      long double x = 0;
      for (int j = 0; j < 9; ++j)
        if (k >= j && k - j < ssize(a)) x += (long double)a[k - j] * b[j];
      CHECK(abs(c[k] - x) < 1e-12 && abs(d[k] - x) < 1e-12);
    }
  }

  stress("poly_fft",
         [&](mt19937_64& rng)
         {
           // 有时全相同，有时只取正负最大，有时大部分是 0。
           auto make = [&](int n)
           {
             vector<double> a(n);
             int t = rnd(rng, 0, 3), lim = rnd(rng, 0, 1) ? 1000000 : 5;
             int v = rnd(rng, -lim, lim);
             for (double& x : a)
             {
               x = t == 0 ? v : (int)(rng() % (2 * lim + 1)) - lim;
               if (t == 1) x = rng() % 2 ? lim : -lim;
               if (t == 2 && rng() % 4) x = 0;
             }
             return a;
           };
           int lim = rnd(rng, 0, 1) ? 8 : 80;
           auto a = make(rnd(rng, 0, lim)), b = make(rnd(rng, 0, lim));
           record_case(a, b);
           auto c = fft_convolve(a, b);
           auto d = slow(a, b);
           CHECK(c.size() == d.size());
           for (int i = 0; i < ssize(c); ++i) CHECK(abs(c[i] - d[i]) < 0.1);

           // 复数多项式：正逆往返不变，点值相乘后还原，超出的项乘 i 加回来。
           int n = 1 << rnd(rng, 0, 6);
           auto ax = make(n), ay = make(n), bx = make(n), by = make(n);
           vector<FftNum> f(n), g(n);
           for (int i = 0; i < n; ++i) f[i] = {ax[i], ay[i]}, g[i] = {bx[i], by[i]};
           auto h = f;
           fft(f);
           auto k = f;
           ifft(k);
           for (int i = 0; i < n; ++i)
             CHECK(abs(k[i].x - ax[i]) < 1e-6 && abs(k[i].y - ay[i]) < 1e-6);
           fft(g);
           for (int i = 0; i < n; ++i) f[i] = f[i] * g[i];
           ifft(f);
           auto xx = slow(ax, bx), yy = slow(ay, by), xy = slow(ax, by),
                yx = slow(ay, bx);
           for (int i = 0; i < n; ++i)
           {
             int x = xx[i] - yy[i], y = xy[i] + yx[i];
             if (i + n < ssize(xx))
               x -= xy[i + n] + yx[i + n], y += xx[i + n] - yy[i + n];
             CHECK(abs(f[i].x - x) < 0.1 && abs(f[i].y - y) < 0.1);
           }
         });
}
