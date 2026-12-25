#ifndef ACM_POLY_MOD_POLY
#define ACM_POLY_MOD_POLY
// 系数用 32 位存，省内存也更快。两个系数相乘前要先转成 int。
using u32 = unsigned;
using Poly = vector<u32>;
// 换模数改这里，必须是质数。用到 ntt 的模板不能换。
const int mod = 998244353;
// a 的 b 次方。只写 qpow(a) 就是 a 的逆元。
int qpow(int a, int b = mod - 2)
{
  int r = 1;
  for (; b; b /= 2, a = a * a % mod)
    if (b % 2) r = r * a % mod;
  return r;
}
#endif

#ifndef ACM_POLY_BERLEKAMP_MASSEY
#define ACM_POLY_BERLEKAMP_MASSEY
// 求最短的递推式 a[i] = c[1]a[i-1] + c[2]a[i-2] + ... + c[d]a[i-d]。
// 返回 c，长度是 d + 1，c[0] 固定是 0。
Poly berlekamp_massey(const Poly& a)
{
  // 过程中 c[0] = 1，其余是递推系数的相反数。
  // b 是上次变长之前的 c，inv 是那时误差的逆元，m 是距那时几步。
  Poly c{1}, b{1};
  int inv = 1;
  for (int i = 0, m = 1; i < ssize(a); ++i, ++m)
  {
    // 误差：现在的递推式算第 i 项差多少。
    // 十来个乘积相加就会超过 64 位，用 u128 存，最后只取一次模。
    u128 s = 0;
    for (int j = 0; j < ssize(c); ++j) s += (int)c[j] * a[i - j];
    int e = s % mod;
    if (!e) continue;
    // b 错开 m 位，乘上合适的倍数加进来，正好抵消误差。
    Poly old;
    if (b.size() + m > c.size()) old = c, c.resize(b.size() + m);
    int w = mod - e * inv % mod;
    for (int j = 0; j < ssize(b); ++j) c[j + m] = (c[j + m] + w * b[j]) % mod;
    // 这一步变长了，就把变长之前的 c 留作新的 b。
    if (!old.empty()) b = old, inv = qpow(e), m = 0;
  }
  for (u32& x : c) x = (mod - x) % mod;
  c[0] = 0;
  return c;
}
#endif
