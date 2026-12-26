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

#ifndef ACM_POLY_NTT
#define ACM_POLY_NTT
// 默认模数 998244353。附加参数 P 也可用 469762049、167772161。
// 要反复乘的数 w。q 是 w · 2³² / P 取整，用它估出商，乘的时候就不用除法。
template <int P> struct NttRoot
{
  u32 w, q;
  NttRoot(u64 w) : w(w), q((w << 32) / P) {}
  // 结果与 w · x 模 P 同余，在 0 到 2P 之间。
  u32 operator*(u32 x) { return x * w - u32((u64)x * q >> 32) * P; }
};
using Twiddle = NttRoot<mod>;
// 变换的基本一步：正变换算 a + wb 和 a - wb，逆变换倒着做。
// 中途不化到最简，正变换的数都小于 4P，逆变换的数都小于 2P。
template <bool inv, int P> void butterfly(u32& a, u32& b, NttRoot<P> w)
{
  const u32 M = 2 * P;
  u32 x = a, y = b;
  // min(x, x - M)：x 够减才减 M，不够减时 x - M 会绕成很大的数。
  if (inv) a = min(x + y, x + y - M), b = w * (x - y + M);
  else x = min(x, x - M), y = w * y, a = x + y, b = x - y + M;
}
// 单位根表，第 k 段用 ntt_w[k]，不够长时自动翻倍。
template <int P> Poly& ntt_roots()
{
  // 全局预计算也可能调用卷积，第一次用时再建表。
  static Poly w{1};
  return w;
}
auto& ntt_w = ntt_roots<mod>();
// ntt(f) 是正变换，得到次序打乱的点值；intt(f) 把它们还原成系数。
// f 的长度必须是 2 的幂。
template <bool inv = false, int P = mod> void ntt(Poly& f)
{
  auto& ntt_w = ntt_roots<P>();
  int n = f.size(), odd = countr_zero((u64)n) % 2;
  ntt_w.reserve(n / 2);
  while (ssize(ntt_w) < n / 2)
  {
    int m = ntt_w.size(), g = 1;
    for (int a = 3, k = P / 4 / m; k; k /= 2, a = a * a % P)
      if (k & 1) g = g * a % P;
    for (int i = 0; i < m; ++i) ntt_w.push_back(ntt_w[i] * g % P);
  }
  // 把长 4h 的第 k 段一次做两层，数组少扫一半遍数。
  // u 是外层的根，v、w 是内层左右两段的根。
  auto two = [&](int k, int h)
  {
    u32* p = &f[4 * h * k];
    NttRoot<P> u = ntt_w[k], v = ntt_w[2 * k], w = ntt_w[2 * k + 1];
    for (int i = 0; i < h; ++i)
    {
      u32 a = p[i], b = p[i + h], c = p[i + 2 * h], d = p[i + 3 * h];
      if (!inv) butterfly<inv>(a, c, u), butterfly<inv>(b, d, u);
      butterfly<inv>(a, b, v), butterfly<inv>(c, d, w);
      if (inv) butterfly<inv>(a, c, u), butterfly<inv>(b, d, u);
      p[i] = a, p[i + h] = b, p[i + 2 * h] = c, p[i + 3 * h] = d;
    }
  };
  if (!inv)
  {
    // 层数是奇数时，最长的那层单独做。
    for (int i = 0; i < odd * n / 2; ++i) butterfly<inv, P>(f[i], f[i + n / 2], 1);
    for (int h = n >> (2 + odd); h > 1; h /= 4)
      for (int k = 0; 4 * h * k < n; ++k) two(k, h);
  }
  // h = 1 单独写成常数，编译器才会几段一起算。
  for (int k = 0; k < n / 4; ++k) two(k, 1);
  if (inv)
  {
    for (int h = 4; 4 * h <= n; h *= 4)
      for (int k = 0; 4 * h * k < n; ++k) two(k, h);
    for (int i = 0; i < odd * n / 2; ++i) butterfly<inv, P>(f[i], f[i + n / 2], 1);
    // 用的还是正变换的根，所以要翻转。
    reverse(f.begin() + 1, f.end());
  }
  // 化到 0 至 P - 1，逆变换还要除以 n。
  // P - (P - 1) / n 就是 n 的逆元。
  NttRoot<P> g = inv ? P - (P - 1) / n : 1;
  for (u32& x : f) x = g * x, x = min(x, x - (u32)P);
}
const auto intt = ntt<true>;
// 返回线性卷积的前 limit 项，不补尾零。limit 非负。
template <int P = mod> Poly convolve(Poly a, Poly b, int limit = inf)
{
  if (a.size() < b.size()) a.swap(b);
  if (!limit || b.empty()) return {};
  if (ssize(a) > limit) a.resize(limit);
  if (ssize(b) > limit) b.resize(limit);
  int m = a.size() + b.size() - 1, k = min(m, limit);
  if (b.size() <= 16)
  {
    // 从高到低覆盖 a。每项最多 16 个乘积，u64 装得下。
    a.resize(k);
    for (int i = k - 1; i >= 0; --i)
    {
      u64 s = 0;
      for (int j = 0; j <= i && j < ssize(b); ++j) s += (u64)a[i - j] * b[j];
      a[i] = s % P;
    }
    return a;
  }
  // 变换长度必须覆盖两段前缀的完整乘积，避免高次项绕回低位。
  int n = bit_ceil((u64)m);
  a.resize(n), b.resize(n);
  ntt<false, P>(a), ntt<false, P>(b);
  for (int i = 0; i < n; ++i) a[i] = (int)a[i] * b[i] % P;
  ntt<true, P>(a), a.resize(k);
  return a;
}
#endif

#ifndef ACM_POLY_TAYLOR_SHIFT
#define ACM_POLY_TAYLOR_SHIFT
// 返回 f(x + c) 的系数，长度和 f 一样，c 可以是负数。
Poly taylor_shift(Poly f, int c)
{
  int n = f.size(), fac = 1;
  // f[i] 先乘 i!。
  for (int i = 1; i < n; ++i) fac = fac * i % mod, f[i] = fac * f[i] % mod;
  // g[i] 是 i! 的逆元。只求一次逆元，从大到小推出其余的。
  Poly g(n), h(n);
  int inv = qpow(fac);
  for (int i = n - 1; i >= 0; --i) g[i] = inv, inv = inv * i % mod;
  // h 倒着放：h[n-1-i] 是 c 的 i 次方除以 i!。pw 是 c 的 i 次方。
  c = (c % mod + mod) % mod;
  for (int i = 0, pw = 1; i < n; ++i, pw = pw * c % mod) h[n - 1 - i] = pw * g[i] % mod;
  h = convolve(f, h);
  // h 倒放过，所以新的第 i 项在乘积的第 n-1+i 项，最后除以 i!。
  for (int i = 0; i < n; ++i) f[i] = (int)h[n - 1 + i] * g[i] % mod;
  return f;
}
#endif
