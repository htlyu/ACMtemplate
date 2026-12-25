#include "tests/test.hpp"
#include "algo/math/euler_phi.hpp"

// 按定义数互质的数。
static int slow_phi(int n)
{
  int c = 0;
  for (int i = 1; i <= n; ++i) c += gcd(i, n) == 1;
  return c;
}

// 幂塔的真实值，超过 10⁶ 就返回 10⁶ 表示很大。
static int tower_value(const vector<int>& a, int l, int r)
{
  if (l > r) return 1;
  int e = tower_value(a, l + 1, r), v = 1;
  if (a[l] == 1) return 1;
  for (int i = 0; i < e && v < 1000000; ++i) v = min(v * a[l], 1000000LL);
  return v;
}

// 不用欧拉定理：逐个乘出余数，找到循环的起点和长度，再递归求指数。
static int slow_tower(const vector<int>& a, int l, int r, int m)
{
  if (l > r) return 1 % m;
  vector<int> at(m, -1), seq;
  int x = 1 % m;
  while (at[x] < 0)
  {
    at[x] = seq.size();
    seq.push_back(x);
    x = x * (a[l] % m) % m;
  }
  int st = at[x], len = ssize(seq) - st, e = tower_value(a, l + 1, r);
  if (e < 1000000) return e < st ? seq[e] : seq[st + (e - st) % len];
  int rem = slow_tower(a, l + 1, r, len);
  return seq[st + ((rem - st) % len + len) % len];
}

// 用 128 位乘法直接做快速幂，指数不做任何取余。
static int slow_power(int a, int e, int m)
{
  i128 ans = 1 % m, x = a % m;
  for (; e; e /= 2, x = x * x % m)
    if (e % 2) ans = ans * x % m;
  return ans;
}

void test()
{
  CHECK(euler_phi(1) == 1 && euler_phi(2) == 1 && euler_phi(1000000007) == 1000000006);
  // 999950884 是 2、97、163 三个质数乘积的平方。
  CHECK(euler_phi(999950884) == 31622 * 96 * 162 && euler_phi(1 << 29) == 1 << 28);
  CHECK(euler_phi_table(1) == vector<int>{0, 1});
  CHECK(euler_phi_table(6) == vector<int>{0, 1, 1, 2, 2, 4, 2});

  // 两个大质数，以及一直试到根号的大质数。
  CHECK(euler_phi(1000003LL * 999983) == 1000002LL * 999982);
  CHECK(euler_phi(999999999989) == 999999999988);
  // 10⁶ 以内的互质有序数对个数是已知值。
  auto large = euler_phi_table(1000000);
  CHECK(2 * accumulate(large.begin(), large.end(), 0LL) - 1 == 607927104783);

  // 最大一档模数，指数很长。
  string ten = "1" + string(100000, '0');
  CHECK(EulerPower(1000000007).big(1000000006, ten) == 1);
  CHECK(EulerPower(1500000000).big(1499999999, ten + "1") == 1499999999);
  CHECK(EulerPower(1).big(5, "3") == 0 && EulerPower(7).big(0, "0") == 1);
  CHECK(EulerPower(6).big(0, "12") == 0);

  // 小模数把三层以内的幂塔全部试一遍，包括底数与模数不互质。
  for (int m = 1; m <= 60; ++m)
  {
    EulerPower p(m);
    for (int x = 1; x <= 6; ++x)
      for (int y = 1; y <= 6; ++y)
        for (int z = 1; z <= 6; ++z)
        {
          vector<int> a{0, x, y, z};
          for (int r = 1; r <= 3; ++r) CHECK(p.tower(a, 1, r) == slow_tower(a, 1, r, m));
        }
  }

  stress("math_euler_phi",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 300);
           auto phi = euler_phi_table(n);
           CHECK(ssize(phi) == n + 1 && phi[0] == 0);
           int x = rnd(rng, 1, n), sum = 0;
           CHECK(phi[x] == slow_phi(x) && euler_phi(x) == phi[x] &&
                 euler_phi(n) == phi[n]);
           // 所有约数的欧拉函数加起来是它自己。
           for (int d = 1; d <= n; ++d)
             if (n % d == 0) sum += phi[d];
           CHECK(sum == n);
           // 两个互质的大数相乘，结果也相乘。
           int u = rnd(rng, 1, 30000), v = rnd(rng, 1, 30000);
           if (gcd(u, v) == 1) CHECK(euler_phi(u * v) == euler_phi(u) * euler_phi(v));

           // 说明里的两个改法。
           int pairs = 0, want = 0, g = 0, h = 0;
           int k = min(n, 40LL);
           for (int i = 1; i <= k; ++i)
             for (int j = 1; j <= k; ++j) pairs += gcd(i, j) == 1;
           for (int i = 1; i <= k; ++i) want += phi[i];
           CHECK(pairs == 2 * want - 1);
           for (int i = 1; i <= n; ++i)
           {
             g += gcd(i, n);
             if (n % i == 0) h += i * phi[n / i];
           }
           CHECK(g == h);
         });
  stress("math_euler_power",
         [](mt19937_64& rng)
         {
           int m = rnd(rng, 1, rnd(rng, 0, 1) ? 40 : 1000);
           EulerPower p(m);
           // 指数按位拆开，每位先取 10 次方，不涉及欧拉函数。
           int a = rnd(rng, 0, 2000);
           string b;
           for (int i = rnd(rng, 1, 25); i; --i) b += (char)('0' + rnd(rng, 0, 9));
           if (rnd(rng, 0, 2) == 0) b = to_string(rnd(rng, 0, 20));
           int ans = 1 % m;
           for (char c : b)
           {
             int t = 1 % m;
             for (int i = 0; i < 10; ++i) t = t * ans % m;
             for (int i = '0'; i < c; ++i) t = t * a % m;
             ans = t;
           }
           record_case(m, a, b);
           CHECK(p.big(a, b) == ans);

           int n = rnd(rng, 1, 8), big = rnd(rng, 0, 1) ? 3 : 1000;
           vector<int> v(n + 1);
           for (int i = 1; i <= n; ++i) v[i] = rnd(rng, 1, big);
           int l = rnd(rng, 1, n), r = rnd(rng, l, n);
           record_case(v, l, r);
           CHECK(p.tower(v, l, r) == slow_tower(v, l, r, m));
         });
  stress("math_euler_large",
         [](mt19937_64& rng)
         {
           // 模数到 15 亿，专门试质因子多、与底数不互质、指数在 phi(m) 附近的情况。
           const int special[]{1500000000, 1396755360, 1102701600, 223092870, 1 << 30};
           int m = rnd(rng, 0, 1) ? special[rnd(rng, 0, 4)] : rnd(rng, 1, 1500000000);
           EulerPower p(m);
           int a = rnd(rng, 0, 1) ? rnd(rng, 1, 1000000000) : m * rnd(rng, 1, 3);
           if (rnd(rng, 0, 3) == 0) a = rnd(rng, 1, 30);
           int e = rnd(rng, 0, 1) ? rnd(rng, 0, 1000000000000000000)
                                  : max(0LL, p.phi[1] + rnd(rng, -2, 2));
           record_case(m, a, e);
           CHECK(p.big(a, to_string(e)) == slow_power(a, e, m));
           if (e) CHECK(p.tower({0, a, e}, 1, 2) == slow_power(a, e, m));
           // 三层：上面两层的真实值不超过 10¹⁸。
           int x = rnd(rng, 1, 60), y = rnd(rng, 1, 10), v = 1;
           for (int i = 0; i < y; ++i) v *= x;
           CHECK(p.tower({0, a, x, y}, 1, 3) == slow_power(a, v, m));
         });
}
