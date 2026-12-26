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

#ifndef ACM_POLY_ONLINE_CONVOLUTION
#define ACM_POLY_ONLINE_CONVOLUTION
// 半在线卷积：g 事先给好，从 f[0] 到 f[n-1] 依次算出并返回 f。
// 转移写在 calc(i, s) 里：s 是所有 j < i 的 f[j] · g[i-j] 之和（已取模），
// calc 要返回 f[i]。
template <class C> Poly online_convolution(int n, Poly g, C calc)
{
  // 还没轮到 i 时，f[i] 暂存前面各块已经加给它的和。
  Poly f(n), p;
  g.resize(2 * n);
  // 第 t 层每块长 c = 16, 256, 4096, ...，相邻 16 块拼成更长的一块。
  // F[t][j] 是组里第 j 块 f 的点值（j 从 1 开始）。
  // G[t][d] 是把一块 f 加到它后面第 d 块时，要乘的那段 g 的点值。
  vector<array<Poly, 16>> F(5), G(5);
  for (int l = 0; l < n; l += 16)
  {
    // l 之前的 f 都已算好。取能整除 l 的最大块长 c，
    // 把同组的前 k 块一起加给从 l 起的 c 个位置。
    if (l)
    {
      int c = 16, t = 0;
      for (; l % (16 * c) == 0; c *= 16) ++t;
      int k = l / c % 16;
      Poly &a = F[t][k], &b = G[t][k];
      a.assign(&f[l - c], &f[l]), a.resize(2 * c), ntt(a);
      if (b.empty()) b.assign(&g[(k - 1) * c], &g[(k + 1) * c]), ntt(b);
      // 点值先乘再加，k 块只做一次逆变换。最多加 15 个乘积，u64 放得下。
      vector<u64> sum(2 * c);
      for (int j = 1; j <= k; ++j)
        for (int i = 0; i < 2 * c; ++i) sum[i] += (u64)F[t][j][i] * G[t][k + 1 - j][i];
      p.resize(2 * c);
      for (int i = 0; i < 2 * c; ++i) p[i] = sum[i] % mod;
      // 超长的项只会绕回前 c 项，要用的后 c 项是对的。
      intt(p);
      for (int i = l; i < min(l + c, n); ++i) f[i] = (f[i] + p[c + i - l]) % mod;
    }
    // 这 16 个数之间的贡献直接暴力加。
    for (int i = l; i < min(l + 16, n); ++i)
    {
      u64 s = f[i];
      for (int j = l; j < i; ++j) s += (u64)f[j] * g[i - j];
      f[i] = calc(i, s % mod);
    }
  }
  return f;
}
#endif
