#include "tests/test.hpp"
#include "algo/poly/mod_poly.hpp"
#include "algo/poly/lagrange.hpp"
#include "algo/poly/berlekamp_massey.hpp"

// 这两份模板只该带上 mod_poly，抄的时候不用抄 ntt。
#ifdef ACM_POLY_NTT
#error lagrange 或 berlekamp_massey 又把 ntt 带进来了
#endif

void test()
{
  static_assert(sizeof(Poly::value_type) == 4 && mod == 998244353);
  CHECK(qpow(2, 10) == 1024 && qpow(5, 0) == 1 && qpow(0, 0) == 1 && qpow(0, 5) == 0);
  CHECK(qpow(1) == 1 && qpow(2) == (mod + 1) / 2 && qpow(mod - 1) == mod - 1);
  CHECK(qpow(3, mod - 1) == 1 && qpow(3, (mod - 1) / 2) == mod - 1);
  CHECK(lagrange_at({0, 1, 5, 14}, 100) == 338350);
  CHECK(berlekamp_massey({0, 1, 1, 2, 3, 5}) == Poly{0, 1, 1});

  stress("poly_mod_poly",
         [](mt19937_64& rng)
         {
           int a = rnd(rng, 0, 1) ? rnd(rng, 0, 3) : rnd(rng, mod - 1000, mod - 1);
           int b = rnd(rng, 0, 100), p = 1;
           record_case(a, b);
           // 逐次相乘的暴力
           for (int i = 0; i < b; ++i) p = p * a % mod;
           CHECK(qpow(a, b) == p);
           if (a) CHECK(qpow(a) > 0 && qpow(a) < mod && a * qpow(a) % mod == 1);
           // 指数很大时，用次数相加等于结果相乘来核对
           int c = rnd(rng, 0, 1000000000000000000), d = rnd(rng, 0, 1000000000000000000);
           record_case(c, d);
           CHECK(qpow(a, c + d) == qpow(a, c) * qpow(a, d) % mod);
         });
}
