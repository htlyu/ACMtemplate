#include "tests/test.hpp"
#include "algo/poly/walsh_transform.hpp"

// 按定义算，两重循环
template <char op, int mod> vector<int> slow_bitwise(vector<int> a, vector<int> b)
{
  int n = 1;
  while (n < ssize(a) || n < ssize(b)) n *= 2;
  vector<int> c(n);
  for (int i = 0; i < ssize(a); ++i)
    for (int j = 0; j < ssize(b); ++j)
    {
      int k = op == '&' ? i & j : op == '|' ? i | j : i ^ j;
      c[k] = ((c[k] + a[i] * b[j]) % mod + mod) % mod;
    }
  return c;
}

template <char op> void check_bitwise(mt19937_64& rng)
{
  // 有时全取最大值，有时全相同，有时大部分是 0。
  auto make = [&](int n, int lim)
  {
    vector<int> a(n);
    int t = rnd(rng, 0, 4), v = rnd(rng, -lim, lim);
    for (int& x : a)
    {
      x = t == 0 ? lim : t == 1 ? v : rnd(rng, -lim, lim);
      if (t == 2 && rng() % 4) x = 0;
    }
    return a;
  };
  int len = rnd(rng, 0, 1) ? 5 : 70;
  auto a = make(rnd(rng, 0, len), 1000000000), b = make(rnd(rng, 0, len), 1000000000);
  record_case(a, b);
  CHECK(bitwise_convolve<op>(a, b) == slow_bitwise<op, 998244353>(a, b));
  CHECK(bitwise_convolve<op, 1000000007>(a, b) == slow_bitwise<op, 1000000007>(a, b));
  CHECK(bitwise_convolve<op, 3>(a, b) == slow_bitwise<op, 3>(a, b));

  // 不取模的真实值，正变换再逆变换也要还原。
  int n = 1 << rnd(rng, 0, 6), z = op == '^' ? n : 1;
  auto f = make(n, 1000), g = make(n, 1000), p = f, q = g, c = f;
  walsh<op>(p), walsh<op>(q);
  auto o = p;
  walsh<op, true>(o);
  for (int i = 0; i < n; ++i)
  {
    CHECK(o[i] == f[i] * z);
    p[i] *= q[i];
  }
  walsh<op, true>(p);
  fill(c.begin(), c.end(), 0);
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j)
      c[op == '&' ? i & j : op == '|' ? i | j : i ^ j] += f[i] * g[j] * z;
  CHECK(p == c);
}

void test()
{
  CHECK(bitwise_convolve<'&'>({1, 2}, {3, 4}) == vector<int>{13, 8});
  CHECK(bitwise_convolve<'|'>({1, 2}, {3, 4}) == vector<int>{3, 18});
  CHECK(bitwise_convolve<'^'>({1, 2}, {3, 4}) == vector<int>{11, 10});
  CHECK(bitwise_convolve<'^'>({}, {}) == vector<int>{0});
  CHECK(bitwise_convolve<'^'>({5}, {-7}) == vector<int>{998244353 - 35});

  // 单独变换：或是子集和，与是超集和。
  vector<int> f{1, 2, 3, 4}, g = f;
  walsh<'|'>(f), walsh<'&'>(g);
  CHECK(f == vector<int>{1, 3, 4, 10} && g == vector<int>{10, 6, 7, 4});

  // 大长度，全取最大值：异或的每一项都是 n · (mod-1)²，即 n。
  int n = 1 << 20;
  vector<int> a(n, 998244352);
  CHECK(bitwise_convolve<'^'>(a, a) == vector<int>(n, n));

  // 位数是奇数的大长度，全取 -10⁹：k 有 p 个 1，i | j = k 的数对有 3ᵖ 个。
  // 与正好反过来，看的是 0 的个数。
  n = 1 << 19, a.assign(n, -1000000000);
  auto c = bitwise_convolve<'|'>(a, a), d = bitwise_convolve<'&'>(a, a);
  vector<int> want(n, 1000000000000000000 % 998244353);
  for (int k = 1; k < n; ++k) want[k] = want[k & (k - 1)] * 3 % 998244353;
  CHECK(c == want);
  reverse(want.begin(), want.end());
  CHECK(d == want);

  stress("poly_walsh_transform_and", check_bitwise<'&'>);
  stress("poly_walsh_transform_or", check_bitwise<'|'>);
  stress("poly_walsh_transform_xor", check_bitwise<'^'>);
}
