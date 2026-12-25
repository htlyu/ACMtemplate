#include "tests/test.hpp"
#include "algo/math/mobius.hpp"

// 按定义求：逐个除掉质因子。
static int slow_mu(int x)
{
  int s = 1;
  for (int p = 2; p <= x; ++p)
    if (x % p == 0)
    {
      x /= p, s = -s;
      if (x % p == 0) return 0;
    }
  return s;
}

void test()
{
  Mobius one(1);
  CHECK(one.mu == vector<int>{0, 1} && one.primes.empty());
  CHECK(mobius_gcd_sum(one.mu, 1, 1000000000) == 1000000000);
  Mobius ten(10);
  CHECK(ten.mu == vector<int>{0, 1, -1, -1, 0, -1, 1, -1, 0, 0, 1});
  CHECK(ten.primes == vector<int>{2, 3, 5, 7});

  // 10⁶ 以内的互质有序数对个数是已知值。
  Mobius big(1000000);
  auto s = big.mu;
  partial_sum(s.begin(), s.end(), s.begin());
  CHECK(mobius_gcd_sum(s, 1000000, 1000000) == 607927104783);

  stress(
      "math_mobius",
      [](mt19937_64& rng)
      {
        int top = rnd(rng, 1, 60);
        Mobius mob(top);
        CHECK(ssize(mob.mu) == top + 1);
        int cnt = 0;
        for (int x = 1; x <= top; ++x)
        {
          CHECK(mob.mu[x] == slow_mu(x));
          bool prime = x > 1;
          for (int d = 2; d < x; ++d) prime &= x % d > 0;
          if (prime) CHECK(mob.primes[cnt++] == x);
        }
        CHECK(cnt == ssize(mob.primes));

        // 反演后，约数的 g 加起来要变回 f。f 可以比 mu 短。
        int len = rnd(rng, 0, top), kind = rnd(rng, 0, 3);
        vector<int> f(len + 1);
        for (int x = 1; x <= len; ++x)
          f[x] = kind == 0 ? x == 1 : kind == 1 ? x : rnd(rng, -1000000000, 1000000000);
        auto g = f;
        mob.inverse(g);
        for (int x = 1; x <= len; ++x)
        {
          int sum = 0;
          for (int d = 1; d <= x; ++d)
            if (x % d == 0) sum += g[d];
          CHECK(sum == f[x]);
          if (kind == 0) CHECK(g[x] == mob.mu[x]);
        }

        // 一边可以超过预处理的范围，只要较小的那边不超过。
        int n = rnd(rng, 0, len), m = rnd(rng, n, 100), want = 0, lcms = 0;
        if (rnd(rng, 0, 1)) swap(n, m);
        record_case(top, n, m, f);
        auto pre = g;
        partial_sum(pre.begin(), pre.end(), pre.begin());
        for (int i = 1; i <= n; ++i)
          for (int j = 1; j <= m; ++j) want += f[gcd(i, j)], lcms += lcm(i, j);
        CHECK(mobius_gcd_sum(pre, n, m) == want);

        // 每段要首尾相接，段内的商都相同，并且段不能再变长。
        int last = 0, pa = -1, pb = -1;
        mobius_blocks(n, m,
                      [&](int l, int r, int a, int b)
                      {
                        CHECK(l == last + 1 && l <= r && (a != pa || b != pb));
                        for (int d = l; d <= r; ++d) CHECK(n / d == a && m / d == b);
                        last = r, pa = a, pb = b;
                      });
        CHECK(last == min(n, m));

        // 说明里的改法：最小公倍数之和。
        vector<int> h(top + 1);
        for (int d = 1; d <= top; ++d)
          for (int t = d; t <= top; t += d) h[t] += d * mob.mu[d] * t;
        partial_sum(h.begin(), h.end(), h.begin());
        int got = 0;
        mobius_blocks(
            n, m, [&](int l, int r, int a, int b)
            { got += (h[r] - h[l - 1]) * (a * (a + 1) / 2) * (b * (b + 1) / 2); });
        CHECK(got == lcms);
        // 同一题的取模写法，每一步都取余。
        const int mod = 97;
        got = 0;
        for (int& x : h) x = (x % mod + mod) % mod;
        mobius_blocks(n, m,
                      [&](int l, int r, int a, int b)
                      {
                        int t = (h[r] - h[l - 1] + mod) % mod;
                        t = t * (a * (a + 1) / 2 % mod) % mod;
                        got = (got + t * (b * (b + 1) / 2 % mod)) % mod;
                      });
        CHECK(got == lcms % mod);

        // 说明里的改法：数组里最大公因数恰好为 d 的数对。
        vector<int> a(rnd(rng, 0, 20)), exact(top + 1), pairs(top + 1);
        for (int& x : a) x = rnd(rng, 1, top);
        for (int i = 0; i < ssize(a); ++i)
          for (int j = 0; j < i; ++j) ++exact[gcd(a[i], a[j])];
        for (int d = 1; d <= top; ++d)
        {
          int c = ranges::count_if(a, [&](int x) { return x % d == 0; });
          pairs[d] = c * (c - 1) / 2;
        }
        for (int p : mob.primes)
          for (int i = 1; i <= top / p; ++i) pairs[i] -= pairs[i * p];
        CHECK(pairs == exact);
      });
}
