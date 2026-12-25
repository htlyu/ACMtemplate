#include "tests/test.hpp"
#include "algo/linear_algebra/solution.hpp"
#include "algo/linear_algebra/determinant.hpp"
#include "algo/linear_algebra/matrix.hpp"
#include "algo/linear_algebra/range_xor.hpp"
#include "algo/linear_algebra/xor_basis.hpp"
#include "algo/linear_algebra/xor_walk.hpp"
#include "algo/math/exgcd.hpp"
#include "algo/math/crt.hpp"
#include "algo/math/divisors.hpp"
#include "algo/math/sieve.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/linear_algebra/determinant_fast.hpp"
#include "algo/linear_algebra/matrix_fast.hpp"
#include "algo/linear_algebra/range_xor_fast.hpp"
#include "algo/linear_algebra/xor_basis_fast.hpp"
#include "algo/linear_algebra/xor_walk_fast.hpp"
#include "algo/math/exgcd_fast.hpp"
#include "algo/math/crt_fast.hpp"
#include "algo/math/divisors_fast.hpp"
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
  stress("fast_xor_basis",
         [](auto& rng)
         {
           int b = array{1, 4, 20, 62, 64}[rnd(rng, 0, 4)], n = rnd(rng, 0, 90);
           XorBasis x;
           fast::XorBasis y;
           for (int i = 0; i <= n; ++i)
           {
             u64 v = bits(rng, b), s = bits(rng, b);
             record_case(v, s);
             CHECK(x.contains(v) == y.contains(v) && x.reduce(v) == y.reduce(v));
             CHECK(x.max_xor() == y.max_xor() && x.max_xor(s) == y.max_xor(s));
             // 约定数小于 2 的 63 次方时才能问第 k 小。
             if (b < 63)
             {
               int k = rnd(rng, 1, (1LL << x.rank) + 2);
               CHECK(x.min_xor() == y.min_xor());
               CHECK(x.kth(k) == y.kth(k) && x.kth(k, true) == y.kth(k, true));
             }
             CHECK(x.insert(v) == y.insert(v));
             CHECK(x.rank == y.rank && x.dependent == y.dependent);
           }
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
  stress("fast_crt",
         [](auto& rng)
         {
           int v = array{6, 60, 1000, 1000000000}[rnd(rng, 0, 3)], m = 1;
           int r = rnd(rng, 0, 1000000000000);
           bool planted = rnd(rng, 0, 2);
           vector<pair<int, int>> q;
           for (int i = rnd(rng, 0, 7); i--;)
           {
             int n = rnd(rng, 1, v), l = n / gcd(m, n);
             // 最小公倍数不超过 4e18，满足约定。
             if (l > inf / m) break;
             m *= l;
             int a = planted ? r % n : rnd(rng, 0, n - 1);
             // 余数可以是负数，也可以超过模数。
             q.emplace_back(n, a + n * rnd(rng, -2, 2));
           }
           record_case(q);
           auto x = crt(q);
           auto y = fast::crt(q);
           CHECK(x.has_value() == y.has_value());
           if (x) CHECK(x->residue == y->residue && x->modulus == y->modulus);
           // 单个模数就到 10¹⁸，靠公因数大让最小公倍数不超过 4e18。
           int g = rnd(rng, 1, 1000000000000000000);
           int lim = min(sqrtl(inf / g), 1e9L), n1 = rnd(rng, 1, lim) * g;
           int n2 = rnd(rng, 1, lim) * g, t = rnd(rng, 0, inf);
           // 一半的组余数差 1，g 大于 1 时无解。
           q = {{n1, t % n1}, {n2, (t + rnd(rng, 0, 1)) % n2}, {g, t % g}};
           record_case(q);
           x = crt(q);
           y = fast::crt(q);
           CHECK(x.has_value() == y.has_value());
           if (x) CHECK(x->residue == y->residue && x->modulus == y->modulus);
         });
  stress("fast_exgcd",
         [](auto& rng)
         {
           int v = array<int, 4>{3, 100, 1000000000, 1000000000000000000}[rnd(rng, 0, 3)];
           int a = rnd(rng, -v, v), b = rnd(rng, -v, v);
           record_case(a, b);
           for (auto [p, q] : {pair{a, b}, {b, a}, {a, a}, {a, 0LL}, {0LL, b}, {a, 1LL}})
           {
             auto [d, x, y] = exgcd(p, q);
             auto [e, z, w] = fast::exgcd(p, q);
             CHECK(d == e && x == z && y == w);
           }
         });
  stress("fast_divisors",
         [](auto& rng)
         {
           vector<int> f;
           int s = 1;
           for (int p : {2, 3, 5, 7, 999999937})
             for (int k = rnd(rng, 0, 12); k-- && s <= 1000000000000000000 / p; s *= p)
               f.push_back(p);
           record_case(f);
           CHECK(fast::divisors_from_factors(f) == divisors_from_factors(f));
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
