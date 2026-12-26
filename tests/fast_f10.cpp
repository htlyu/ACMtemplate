#include "tests/test.hpp"
#include "algo/linear_algebra/solution.hpp"
#include "algo/linear_algebra/determinant.hpp"
#include "algo/linear_algebra/matrix.hpp"
#include "algo/linear_algebra/range_xor.hpp"
#include "algo/linear_algebra/xor_basis.hpp"
#include "algo/linear_algebra/xor_walk.hpp"
#include "algo/math/divisors.hpp"
#include "algo/math/sieve.hpp"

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
  stress("determinant_subsets",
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
           // 枚举已选列的集合，按新增逆序对数确定符号。
           vector<int> f(1 << n);
           f[0] = 1 % mod;
           for (int mask = 1; mask < (1 << n); ++mask)
           {
             int row = popcount((u64)mask);
             for (int j = 0; j < n; ++j)
               if (mask >> j & 1)
               {
                 int x = f[mask ^ (1 << j)] * (a[row][j + 1] % mod);
                 if (popcount((u64)mask >> (j + 1)) & 1) x = -x;
                 f[mask] = (f[mask] + x) % mod;
               }
           }
           CHECK((f.back() + mod) % mod == determinant(a, mod));
         });
  stress("matrix_wide",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 6), m = rnd(rng, 1, 6), k = rnd(rng, 1, 6);
           int p = pick_mod(rng), v = pick_bound(rng);
           // 一半的组里所有数都取到最大或最小，累加和最容易出界。
           bool edge = rnd(rng, 0, 1);
           auto fill = [&](auto& a)
           {
             for (int i = 1; i <= a.rows; ++i)
               for (int j = 1; j <= a.cols; ++j)
                 a[i][j] = edge ? (rnd(rng, 0, 4) ? v : -v) : rnd(rng, -v, v);
           };
           Matrix a(n, m, p), b(m, k, p), c(n, n, p);
           fill(a);
           fill(b);
           fill(c);
           record_case(p, a.a, b.a, c.a);
           auto multiply = [&](const Matrix& x, const Matrix& y)
           {
             Matrix z(x.rows, y.cols, p);
             for (int i = 1; i <= x.rows; ++i)
               for (int j = 1; j <= y.cols; ++j)
               {
                 i128 sum = 0;
                 for (int l = 1; l <= x.cols; ++l) sum += (i128)x[i][l] * y[l][j];
                 z[i][j] = (sum % p + p) % p;
               }
             return z;
           };
           CHECK((a * b).a == multiply(a, b).a);
           int e = rnd(rng, 0, 1) ? rnd(rng, 0, 5) : rnd(rng, 0, 1000000000000000000);
           Matrix z(n, n, p);
           for (int i = 1; i <= n; ++i) z[i][i] = 1 % p;
           for (int bit = bit_width((u64)e) - 1; bit >= 0; --bit)
           {
             z = multiply(z, z);
             if (e >> bit & 1) z = multiply(z, c);
           }
           CHECK(c.pow(e).a == z.a);
         });
  stress("range_xor_rebuild",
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
           auto rebuild = [&]
           {
             vector<u64> ans;
             for (auto [l, r] : qs)
             {
               XorBasis b;
               for (int j = l; j <= r; ++j) b.insert(a[j]);
               ans.push_back(b.max_xor());
             }
             return ans;
           };
           CHECK(rebuild() == range_xor_max(a, qs));
           // 所有数都相同时，全 0 和全 1 也要对。
           ranges::fill(a, rnd(rng, 0, 1) ? ~0ULL : 0);
           CHECK(rebuild() == range_xor_max(a, qs));
           CHECK(range_xor_max({0}, {}).empty());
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
           vector<optional<u64>> d(n + 1);
           d[s] = 0;
           for (int j = 1; j < n; ++j)
             for (auto [u, v, w] : e)
             {
               if (d[u] && !d[v]) d[v] = *d[u] ^ w;
               if (d[v] && !d[u]) d[u] = *d[v] ^ w;
             }
           XorBasis basis;
           for (auto [u, v, w] : e)
             if (d[u]) basis.insert(*d[u] ^ *d[v] ^ w);
           optional<u64> ans;
           if (d[t]) ans = basis.max_xor(*d[t]);
           CHECK(max_xor_walk(n, e, s, t) == ans);
           CHECK(max_xor_walk(n, e, s, s) == basis.max_xor());
         });
  stress("sieve_trial",
         [](auto& rng)
         {
           int n = rnd(rng, 0, rnd(rng, 0, 1) ? 30 : 2000);
           record_case(n);
           Sieve a(n);
           vector<int32_t> primes;
           for (int x = 2; x <= n; ++x)
           {
             int p = 2;
             while (p * p <= x && x % p) ++p;
             if (p * p > x) p = x;
             CHECK(a.min_prime[x] == p);
             if (p == x) primes.push_back(x);
           }
           CHECK(a.primes == primes);
           for (int x = max(1LL, n - 40); x <= n; ++x)
           {
             auto d = a.divisors(x);
             ranges::sort(d);
             vector<int> want;
             for (int i = 1; i * i <= x; ++i)
               if (x % i == 0)
               {
                 want.push_back(i);
                 if (i * i != x) want.push_back(x / i);
               }
             ranges::sort(want);
             CHECK(d == want);
           }
         });
}
