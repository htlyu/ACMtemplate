#include "tests/test.hpp"
#include "algo/poly/subset_convolution.hpp"

// 按定义算：枚举两个集合，不相交才算
template <int mod> vector<int> slow_subset(const vector<int>& a, const vector<int>& b)
{
  int n = a.size();
  vector<int> c(n);
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j)
      if (!(i & j)) c[i + j] = (c[i + j] + a[i] * b[j]) % mod;
  return c;
}

template <int mod> void check_subset(mt19937_64& rng)
{
  int n = 1 << rnd(rng, 0, 6);
  // 有时全取最大值，有时全相同，有时大部分是 0。
  auto make = [&]
  {
    vector<int> a(n);
    int t = rnd(rng, 0, 4), v = rnd(rng, 0, mod - 1);
    for (int& x : a)
    {
      x = t == 0 ? mod - 1 : t == 1 ? v : rnd(rng, 0, mod - 1);
      if (t == 2 && rng() % 4) x = 0;
    }
    return a;
  };
  auto a = make(), b = make();
  record_case(a, b);
  auto c = slow_subset<mod>(a, b);
  CHECK(subset_convolve<mod>(a, b) == c);

  // 说明里的省内存办法：按最高位切两半，调用三次。
  if (n == 1) return;
  int h = n / 2;
  auto cut = [&](const vector<int>& v, int l)
  { return vector<int>(v.begin() + l, v.begin() + l + h); };
  auto low = subset_convolve<mod>(cut(a, 0), cut(b, 0));
  auto x = subset_convolve<mod>(cut(a, 0), cut(b, h));
  auto y = subset_convolve<mod>(cut(a, h), cut(b, 0));
  for (int i = 0; i < h; ++i) CHECK(c[i] == low[i] && c[i + h] == (x[i] + y[i]) % mod);
}

// 系数都贴近 mod-1，相乘时会反复触发“减去 8mod²”；期望值用枚举子集算
template <int mod> void check_large()
{
  int n = 1 << 13;
  mt19937_64 rng(mod);
  vector<int> a(n), b(n), c(n);
  for (int s = 0; s < n; ++s) a[s] = mod - 1 - rng() % 3, b[s] = mod - 1 - rng() % 3;
  for (int s = 0; s < n; ++s)
    for (int t = s;; t = (t - 1) & s)
    {
      c[s] = (c[s] + a[t] * b[s ^ t]) % mod;
      if (!t) break;
    }
  CHECK(subset_convolve<mod>(a, b) == c);
}

void test()
{
  CHECK(subset_convolve({1, 2, 3, 4}, {5, 6, 7, 8}) == vector<int>{5, 16, 22, 60});
  CHECK(subset_convolve({3}, {4}) == vector<int>{12});
  CHECK(subset_convolve({0, 0}, {5, 6}) == vector<int>{0, 0});

  // 大集合，全取最大值：k 个元素的集合有 2ᵏ 种拆法，每种乘积是 1。
  int m = getenv("ROUNDS") && stoll(getenv("ROUNDS")) < 1000 ? 14 : 20;
  vector<int> a(1 << m, 998244352), c = subset_convolve(a, a);
  for (int s = 0; s < 1 << m; ++s) CHECK(c[s] == 1 << __builtin_popcountll(s));

  check_large<998244353>();
  check_large<1000000007>();
  // 说明里写的模数上限，不必是质数。
  check_large<1400000000>();

  stress("poly_subset_convolution", check_subset<998244353>);
  stress("poly_subset_convolution_mod", check_subset<1000000007>);
}
