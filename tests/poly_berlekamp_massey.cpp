#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"
#include "algo/poly/poly_inverse.hpp"
#include "algo/poly/linear_recurrence.hpp"
#include "algo/poly/berlekamp_massey.hpp"

// 递推式 c 对 a 的每一项都成立
bool fits(const Poly& a, const Poly& c)
{
  int d = c.size() - 1;
  for (int i = d; i < ssize(a); ++i)
  {
    int s = 0;
    for (int j = 1; j <= d; ++j) s = (s + (int)c[j] * a[i - j]) % mod;
    if (s != a[i]) return false;
  }
  return true;
}
// 从小到大枚举长度 d，用高斯消元判断有没有长 d 的递推式，返回最小的 d
int shortest_length(const Poly& a)
{
  int n = a.size();
  for (int d = 0; d < n; ++d)
  {
    vector<vector<int>> e;
    for (int i = d; i < n; ++i)
    {
      e.push_back({});
      for (int j = 1; j <= d; ++j) e.back().push_back(a[i - j]);
      e.back().push_back(a[i]);
    }
    int r = 0;
    for (int j = 0; j < d; ++j)
    {
      int p = r;
      while (p < ssize(e) && !e[p][j]) ++p;
      if (p == ssize(e)) continue;
      swap(e[r], e[p]);
      int g = qpow(e[r][j]);
      for (int i = r + 1; i < ssize(e); ++i)
      {
        int w = e[i][j] * g % mod;
        for (int t = j; t <= d; ++t) e[i][t] = (e[i][t] + (mod - w) * e[r][t]) % mod;
      }
      ++r;
    }
    // 消元后左边全 0 的行，右边也要是 0
    bool ok = true;
    for (int i = r; i < ssize(e); ++i) ok &= !e[i][d];
    if (ok) return d;
  }
  return n;
}

void test()
{
  CHECK(berlekamp_massey({}) == Poly{0});
  CHECK(berlekamp_massey({0}) == Poly{0});
  CHECK(berlekamp_massey({0, 0, 0}) == Poly{0});
  CHECK(berlekamp_massey({4}).size() == 2);
  // 全相同
  CHECK(berlekamp_massey({4, 4, 4, 4}) == Poly{0, 1});
  // 前面是 0，最后才出现非 0，长度只能是 n
  CHECK(berlekamp_massey({0, 0, 9}).size() == 4);
  // 第一项之后全是 0
  CHECK(berlekamp_massey({9, 0, 0}) == Poly{0, 0});
  CHECK(berlekamp_massey({0, 1, 1, 2, 3, 5}) == Poly{0, 1, 1});
  // 连用：由前几项找递推式，再求第 k 项
  Poly a{1, 3, 7, 15};
  Poly c = berlekamp_massey(a);
  CHECK(c == Poly{0, 3, mod - 2});
  CHECK(linear_recurrence(a, c, 10) == 2047);
  int k = 1000000000000000000;
  CHECK(linear_recurrence(a, c, k) == (qpow(2, k + 1) + mod - 1) % mod);
  // 长度不超过 9 的 01 数列全部试一遍
  for (int n = 0; n <= 9; ++n)
    for (int s = 0; s < 1 << n; ++s)
    {
      Poly b(n);
      for (int i = 0; i < n; ++i) b[i] = s >> i & 1;
      Poly r = berlekamp_massey(b);
      CHECK(!r[0] && fits(b, r) && ssize(r) - 1 == shortest_length(b));
    }
  // 数值都取最大
  {
    int n = 3000;
    Poly big(n, mod - 1), want{0, 1};
    CHECK(berlekamp_massey(big) == want);
    mt19937_64 rng(1);
    for (u32& x : big) x = mod - 1 - rng() % 2;
    Poly r = berlekamp_massey(big);
    CHECK(fits(big, r) && r.size() == n / 2 + 1);
  }

  stress("poly_berlekamp_massey_short",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 14), t = rnd(rng, 0, 3);
           Poly a(n);
           for (u32& x : a)
             x = t == 0 ? rng() % 2 : t == 1 ? (rng() % 4 ? 0 : 1) : rng() % mod;
           // 前半段复制到后半段，让递推式短一些
           if (t == 3)
             for (int i = 3; i < n; ++i) a[i] = a[i - 3];
           record_case(a);
           Poly c = berlekamp_massey(a);
           CHECK(!c[0] && fits(a, c));
           CHECK(ssize(c) - 1 == shortest_length(a));
         });
  stress("poly_berlekamp_massey_then_recurrence",
         [](mt19937_64& rng)
         {
           int d = rnd(rng, 1, 30), small = rnd(rng, 0, 1), m = 2 * d + 100;
           Poly c(d + 1), a(m);
           for (int i = 1; i <= d; ++i) c[i] = small ? rng() % 2 : rng() % mod;
           for (int i = 0; i < d; ++i) a[i] = small ? rng() % 2 : rng() % mod;
           for (int i = d; i < m; ++i)
           {
             int s = 0;
             for (int j = 1; j <= d; ++j) s = (s + (int)c[j] * a[i - j]) % mod;
             a[i] = s;
           }
           record_case(a, c);
           // 只给前 2d 项，也能还原后面的
           Poly head(a.begin(), a.begin() + 2 * d), r = berlekamp_massey(head);
           CHECK(r.size() <= c.size() && fits(a, r));
           int k = rnd(rng, 0, m - 1);
           CHECK(linear_recurrence(head, r, k) == a[k]);
         });
}
