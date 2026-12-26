#include "tests/test.hpp"
#include "algo/linear_algebra/solution.hpp"
#include "algo/linear_algebra/determinant.hpp"
#include "algo/linear_algebra/matrix.hpp"
#include "algo/linear_algebra/range_xor.hpp"
#include "algo/linear_algebra/xor_walk.hpp"
#include "algo/math/divisors.hpp"
#include "algo/math/sieve.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/linear_algebra/determinant_fast.hpp"
#include "algo/linear_algebra/matrix_fast.hpp"
#include "algo/linear_algebra/range_xor_fast.hpp"
#include "algo/linear_algebra/xor_walk_fast.hpp"
#include "algo/math/sieve_fast.hpp"
} // namespace fast

// 模数：很小的、2 的幂、常用质数、10⁹、允许的上限 2×10⁹。
int pick_mod(mt19937_64& rng)
{
  int p =
      array{0, 1, 1 << 30, 998244353, 1000000000, 1999999973, 2000000000}[rnd(rng, 0, 6)];
  return p ? p : rnd(rng, 1, 100);
}

// 绝对值上限：很小的容易出现 0 和重复，也测 10⁹ 和 2×10⁹。
int pick_bound(mt19937_64& rng)
{
  return array{1, 9, 1000000000, 2000000000}[rnd(rng, 0, 3)];
}

// 只留低若干位的随机数，包括恰好 64 位。
u64 bits(mt19937_64& rng, int b)
{
  return rng() >> (64 - b);
}

void test()
{
  stress("fast_determinant",
         [](auto& rng)
         {
           int n = rnd(rng, 0, 9), mod = pick_mod(rng), v = pick_bound(rng);
           vector a(n + 1, vector<int>(n + 1));
           for (auto& row : a)
             for (int& x : row) x = rnd(rng, -v, v);
           // 换成模数约数的倍数，主元常常没有逆元，或者直接变成 0。
           if (!rnd(rng, 0, 3))
             for (auto& row : a)
               for (int& x : row) x = mod / rnd(rng, 1, 8) * rnd(rng, -2, 2);
           // 抄一行，让行列式为 0。
           if (n > 1 && !rnd(rng, 0, 3)) a[rnd(rng, 1, n)] = a[rnd(rng, 1, n)];
           record_case(mod, a);
           CHECK(fast::determinant(a, mod) == determinant(a, mod));
         });
  stress("fast_matrix",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 6), m = rnd(rng, 1, 6), k = rnd(rng, 1, 6);
           int p = pick_mod(rng), v = pick_bound(rng);
           // 一半的组里所有数都取到最大或最小，累加和最容易出界。
           bool edge = rnd(rng, 0, 1);
           auto fill = [&](auto& a, auto& b)
           {
             for (int i = 1; i <= a.rows; ++i)
               for (int j = 1; j <= a.cols; ++j)
                 a[i][j] = b[i][j] = edge ? (rnd(rng, 0, 4) ? v : -v) : rnd(rng, -v, v);
           };
           Matrix a(n, m, p), b(m, k, p), c(n, n, p);
           fast::Matrix x(n, m, p), y(m, k, p), z(n, n, p);
           fill(a, x);
           fill(b, y);
           fill(c, z);
           record_case(p, a.a, b.a, c.a);
           CHECK((a * b).a == (x * y).a);
           int e = rnd(rng, 0, 1) ? rnd(rng, 0, 5) : rnd(rng, 0, 1000000000000000000);
           CHECK(c.pow(e).a == z.pow(e).a);
         });
  stress("fast_range_xor",
         [](auto& rng)
         {
           int n = rnd(rng, 1, rnd(rng, 0, 3) ? 40 : 200), q = rnd(rng, 0, 60);
           int b = array{1, 5, 30, 64}[rnd(rng, 0, 3)], kind = rnd(rng, 0, 2);
           vector<u64> a(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             a[i] = bits(rng, b);
             if (kind == 1) a[i] = 1ULL << rnd(rng, 0, b - 1);
             if (kind == 2) a[i] = a[rnd(rng, 0, i - 1)] ^ rnd(rng, 0, 1);
           }
           vector<pair<int, int>> qs(q);
           // 询问只落在一段里，左右两边都有用不到的数。
           int lo = rnd(rng, 1, n), hi = rnd(rng, lo, n);
           for (auto& [l, r] : qs) l = rnd(rng, lo, hi), r = rnd(rng, l, hi);
           record_case(a, qs);
           CHECK(fast::range_xor_max(a, qs) == range_xor_max(a, qs));
           // 所有数都相同时，全 0 和全 1 也要对。
           ranges::fill(a, rnd(rng, 0, 1) ? ~0ULL : 0);
           CHECK(fast::range_xor_max(a, qs) == range_xor_max(a, qs));
           CHECK(fast::range_xor_max({0}, {}).empty());
         });
  stress("fast_xor_walk",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 20), m = rnd(rng, 0, rnd(rng, 0, 3) ? 40 : 150);
           int b = array{1, 5, 30, 64}[rnd(rng, 0, 3)];
           vector<array<int, 3>> e(m);
           for (auto& [u, v, w] : e)
             u = rnd(rng, 1, n), v = rnd(rng, 1, n), w = bits(rng, b);
           record_case(n, e);
           int s = rnd(rng, 1, n), t = rnd(rng, 1, n);
           CHECK(fast::max_xor_walk(n, e, s, t) == max_xor_walk(n, e, s, t));
           CHECK(fast::max_xor_walk(n, e, s, s) == max_xor_walk(n, e, s, s));
         });
  stress("fast_sieve",
         [](auto& rng)
         {
           int n = rnd(rng, 0, rnd(rng, 0, 1) ? 30 : 2000);
           record_case(n);
           Sieve a(n);
           fast::Sieve b(n);
           CHECK(a.primes == b.primes && a.min_prime == b.min_prime);
           for (int x = max(1LL, n - 40); x <= n; ++x)
             CHECK(a.factors(x) == b.factors(x) && a.divisors(x) == b.divisors(x));
         });
}
