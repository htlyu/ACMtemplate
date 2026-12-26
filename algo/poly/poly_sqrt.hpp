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

#ifndef ACM_POLY_POLY_INVERSE
#define ACM_POLY_POLY_INVERSE
// 求逆：返回 g，使 f 乘 g 的前 n 项是 1, 0, 0, ...，n 是 f 的长度。
// f 为空或常数项是 0 时没有逆，返回空。
Poly poly_inverse(const Poly& f)
{
  int m = f.size();
  if (!m || !f[0]) return {};
  // g 存已经求对的前 h 项，每轮翻倍。
  Poly g{(u32)qpow(f[0])};
  for (int h = 1; h < m; h *= 2)
  {
    // 都用长 2h 的变换。乘积超出 2h 的部分绕回到前 h 项，
    // 前 h 项本来就不要，所以清零，后 h 项不受影响。
    Poly a(f.begin(), f.begin() + min(2 * h, m)), b = g;
    a.resize(2 * h), b.resize(2 * h);
    ntt(b);
    // 第一轮得到 f 乘 g 的后 h 项 e，第二轮得到 e 乘 g。
    for (int t = 0; t < 2; ++t)
    {
      ntt(a);
      for (int i = 0; i < 2 * h; ++i) a[i] = (int)a[i] * b[i] % mod;
      intt(a);
      fill(a.begin(), a.begin() + h, 0);
    }
    // 牛顿迭代：新的后 h 项是 -e 乘 g，前 h 项不变。
    g.resize(2 * h);
    for (int i = h; i < 2 * h; ++i) g[i] = (mod - a[i]) % mod;
  }
  g.resize(m);
  return g;
}
#endif

#ifndef ACM_POLY_POLY_SQRT
#define ACM_POLY_POLY_SQRT
// 开根：返回 g，使 g 乘 g 的前 n 项等于 f，n 是 f 的长度，无解返回空。
// 两个解互为相反数，返回第一个非零系数较小的那个。
Poly poly_sqrt(Poly f)
{
  // f 最低的非零项是 x 的 z 次方，先除掉它。z 是奇数时无解。
  int n = f.size(), z = 0;
  while (z < n && !f[z]) ++z;
  if (z == n) return f;
  if (z % 2) return {};
  f.erase(f.begin(), f.begin() + z);
  // 每段 b 项，最多分 16 段。第一段递归求出，其余逐段往后推。
  int m = n - z, b = bit_ceil((m + 15ull) / 16);
  Poly g;
  if (m > 1) g = poly_sqrt(Poly(f.begin(), f.begin() + b));
  else
  {
    // 求 r 使 r² = c。mod - 1 = 2²³ · 119，先取 r 为 c 的 60 次方。
    // e 每轮减半。r²/c 的 e 次方不是 1，就给 r 乘 u 改成 1。
    // e = 1 时就有 r² = c。做完仍不相等，说明 c 开不了根。
    int c = f[0], r = qpow(c, 60), inv = qpow(c);
    for (int e = 1 << 21, u = qpow(3, 119); e; e /= 2, u = u * u % mod)
      if (qpow(r * r % mod * inv % mod, e) != 1) r = r * u % mod;
    if (r * r % mod == c) g = {(u32)min(r, mod - r)};
  }
  if (g.empty()) return {};
  // v 是 1/(2g) 前 b 项的点值，推每一段都要用。
  Poly v = poly_inverse(g);
  v.resize(2 * b), ntt(v);
  for (u32& x : v) x = x * (mod / 2 + 1) % mod;
  f.resize(m + b);
  // 段号从 0 开始。G[i] 是第 i 段的点值。
  // D[i] 是第 i-1 段接上第 i 段，这连续 2b 项的点值，D[0] 不用。
  vector<Poly> G, D(1, Poly(2 * b));
  for (int k = 1; k * b < m; ++k)
  {
    Poly a(g.end() - b, g.end());
    a.resize(2 * b), ntt(a), G.push_back(a);
    // 把第 k-1 段接到 D[k-1] 的后一半，也就是加上 a 乘 x 的 b 次方。
    // x 的 b 次方在前一半点上是 1，后一半点上是 -1。
    Poly& d = D.back();
    for (int j = 0; j < 2 * b; ++j) d[j] = (d[j] + (j < b ? a[j] : mod - a[j])) % mod;
    // 第 k 段还不知道，D[k] 里先当成 0。
    D.push_back(a);
    // 最多加 15 个乘积，u64 放得下。
    vector<u64> s(2 * b);
    for (int i = 0; i < k; ++i)
      for (int j = 0; j < 2 * b; ++j) s[j] += (u64)G[i][j] * D[k - i][j];
    for (int j = 0; j < 2 * b; ++j) a[j] = s[j] % mod;
    intt(a);
    // a 的后 b 项是已有各段对 g² 第 k 段的贡献，f 减去它是还差的量。
    for (int j = 0; j < b; ++j)
    {
      a[j] = (f[k * b + j] + mod - a[j + b]) % mod;
      a[j + b] = 0;
    }
    // 差的量乘 1/(2g)，前 b 项就是 g 的第 k 段。
    ntt(a);
    for (int j = 0; j < 2 * b; ++j) a[j] = (int)a[j] * v[j] % mod;
    intt(a);
    g.insert(g.end(), a.begin(), a.begin() + b);
  }
  // 只留前 m 项，乘回 x 的 z/2 次方，再补 0 到 n 项。
  g.resize(m);
  g.insert(g.begin(), z / 2, 0);
  g.resize(n);
  return g;
}
#endif
