#include "tests/test.hpp"
#include "algo/math/divisors.hpp"
#include "algo/math/sieve.hpp"
#include "algo/math/inverses.hpp"
#include "algo/math/exgcd.hpp"
#include "algo/math/positive_solutions.hpp"
#include "algo/math/crt.hpp"

constexpr int hi = 1000000000000000000, lo = -hi;
int choice(mt19937_64& g)
{
  int a[] = {hi, lo, hi - 1,         lo + 1,        -1, 0, 0, 1, 2, 3, 4, 7,
             8,  17, rnd(g, lo, hi), rnd(g, lo, hi)};
  return a[g() % size(a)];
}
vector<int> enumerate(int n)
{
  vector<int> v;
  for (int i = 1; i <= n; i++)
    if (n % i == 0) v.push_back(i);
  return v;
}
void expansion(mt19937_64& g)
{
  int n = 1;
  vector<int> f, p{2, 3, 5, 7, 11, 13};
  ranges::shuffle(p, g);
  for (int x : p)
    for (int e = rnd(g, 0, 4); e > 0 && n * x < 4000; e--) f.push_back(x), n *= x;
  record_case(f);
  auto expected = enumerate(n);
  auto check = [&](auto fn)
  {
    auto d = fn(f);
    ranges::sort(d);
    CHECK(d == expected);
  };
  check(divisors_from_factors);
}
void small_table(mt19937_64& g)
{
  int n = rnd(g, 0, 255), x = rnd(g, 1, max(1LL, n));
  record_case(n, x);
  vector<int> p, low(n + 1), f;
  for (int i = 2; i <= n; i++)
  {
    int j = 2;
    while (i % j) j++;
    low[i] = j;
    if (i == j) p.push_back(i);
  }
  if (n)
    for (int y = x; y > 1; y /= low[y]) f.push_back(low[y]);
  auto check = [&]<class T>()
  {
    T s(n);
    CHECK(ranges::equal(s.min_prime, low) && ranges::equal(s.primes, p));
    if (n)
    {
      CHECK(s.factors(x) == f);
      auto d = s.divisors(x);
      ranges::sort(d);
      CHECK(d == enumerate(x));
    }
    for (int i = 0; i < ssize(p); i++) s.min_prime[p[i]] = -i - 1;
    if (n)
      for (int y = x; y > 1;)
      {
        int v = s.min_prime[y] < 0 ? y : s.min_prime[y];
        CHECK(v == low[y] && p.at(-s.min_prime[v] - 1) == v);
        y /= v;
      }
  };
  check.template operator()<Sieve>();
}
void inv_table(mt19937_64& g)
{
  int ps[] = {2, 3, 5, 17, 257, 1009, 1000000007, 2147483647, 4294967291LL};
  int p = ps[g() % size(ps)], n = rnd(g, 0, min(1300LL, p - 1));
  record_case(n, p);
  auto check = [&](auto fn)
  {
    auto a = fn(n, p);
    CHECK(ssize(a) == n + 1 && !a[0]);
    for (int i = 1; i <= n; i++) CHECK(a[i] > 0 && a[i] < p && i128(i) * a[i] % p == 1);
  };
  check(inverses);
}
void coefficients(mt19937_64& g)
{
  // 小数、1e9 级别、1e18 级别（合并后的模数）都测，负数和 0 也会出现。
  int lims[] = {3, 30, 1000000000, 1000000000000000000};
  int la = lims[g() % 4], lb = lims[g() % 4];
  int a = rnd(g, -la, la), b = rnd(g, -lb, lb);
  record_case(a, b);
  int d = gcd(a, b);
  auto check = [&](auto fn)
  {
    auto [z, x, y] = fn(a, b);
    CHECK(z == d && i128(a) * x + i128(b) * y == z);
    CHECK(abs(x) <= max(abs(b), 1LL) && abs(y) <= max(abs(a), 1LL));
    if (!a && !b) CHECK(x == 1 && y == 0);
  };
  check(exgcd);
}
void solutions(mt19937_64& g)
{
  int a = rnd(g, 1, 63), b = rnd(g, 1, 63), c = rnd(g, -30, 600);
  // 系数到 1e9。c 一半情况取大数，其中又有一半到 1e18。
  int big = 1000000000, lim = g() % 2 ? big : big * big;
  if (g() % 2) c = rnd(g, -lim, lim);
  if (g() % 3 == 0) a = rnd(g, 1, big), b = rnd(g, 1, big);
  if (g() % 4 == 0) a = 1, b = big;
  record_case(a, b, c);
  int d = gcd(a, b);
  auto check = [&](auto fn)
  {
    auto ans = fn(a, b, c);
    CHECK(bool(ans) == (c % d == 0));
    if (!ans) return;
    auto [n, x, y, X, Y] = *ans;
    CHECK(x > 0 && x <= b / d && y > 0 && y <= a / d);
    CHECK((c - a * x) % b == 0 && (c - b * y) % a == 0);
    i128 r = c - a * x - b * y;
    if (r < 0) CHECK(!n && !X && !Y);
    else
    {
      CHECK(n == r / (i128(a / d) * b) + 1);
      CHECK(a * x + b * Y == c && a * X + b * y == c);
    }
  };
  check(positive_solutions);
}
void periods(mt19937_64& g)
{
  vector<pair<int, int>> eq;
  int n = rnd(g, 0, 9), mode = rnd(g, 0, 4), target = choice(g);
  for (int i = 0; i < n; i++)
  {
    int m = rnd(g, 1, 9), a = choice(g);
    if (mode == 1 && i % 3 == 0) m = rnd(g, 1, 1000000000000);
    if (mode == 2) m = (i % 2 ? 1000000000000 : 2);
    if (mode == 4) m = rnd(g, 1, 1000000000000);
    if (mode >= 3) a = target;
    eq.emplace_back(m, a);
  }
  int kind = 0, period = 1;
  for (int i = 0; i < n; i++)
  {
    auto [m, a] = eq[i];
    for (int j = 0; j < i; j++)
      if ((i128(a) - eq[j].second) % gcd(m, eq[j].first)) kind = 2;
    if (kind) break;
    i128 z = i128(period / gcd(m, period)) * m;
    // 周期超过 10¹⁸ 的条件不属于正常数据，从这里截断。
    if (z > hi)
    {
      eq.resize(i);
      break;
    }
    period = z;
  }
  record_case(eq);
  auto check = [&](auto fn)
  {
    auto ans = fn(eq);
    if (kind == 2)
    {
      CHECK(!ans);
      return;
    }
    CHECK(ans && ans->modulus == period);
    int x = ans->residue;
    CHECK(0 <= x && x < period);
    for (auto [m, a] : eq) CHECK((i128(x) - a) % m == 0);
  };
  check(crt);
}
void test()
{
  for (int p : {1009LL, 1000003LL, 4294967291LL})
  {
    int n = min(p - 1, 1000002LL);
    auto a = inverses(n, p);
    for (int i = 1; i <= n; ++i) CHECK(0 < a[i] && a[i] < p && i128(i) * a[i] % p == 1);
  }
  stress("math_expansion", expansion);
  stress("math_small_table", small_table);
  stress("math_inverse_table", inv_table);
  stress("math_coefficients", coefficients);
  stress("math_solution_bounds", solutions);
  stress("math_period_bounds", periods);
}
