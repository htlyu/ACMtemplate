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

#ifndef ACM_POLY_POLY_LOG
#define ACM_POLY_POLY_LOG
// 返回 ln(f) 的前 n 项，n 是 f 的长度。f[0] 必须是 1。
Poly poly_log(Poly f)
{
  // 分成最多 16 块，每块 c 项，块内用长 w 的变换。
  int n = f.size(), c = max<int>(1, bit_ceil((u64)n) / 16), w = 2 * c;
  if (!n) return {};
  // inv[i] 是 i 的逆元，不够长时接着往后算，多次调用共用。
  static Poly inv{0, 1};
  for (int i = inv.size(); i < n; ++i)
    inv.push_back((mod - mod / i) * inv[mod % i] % mod);
  // g 是 1/f 的前 c 项的点值。
  Poly g = poly_inverse(Poly(f.begin(), f.begin() + c));
  f.resize(n + w), g.resize(w), ntt(g);
  // q 先存每项乘下标的 f，再从前往后逐块除以 f。
  Poly q = f, p(w);
  for (int i = 0; i < n; ++i) q[i] = f[i] * i % mod;
  // Q[j] 是 q 第 j 块的点值，F[d] 是 f 第 d-1 和第 d 两块合起来的点值。
  Poly F[17], Q[17];
  vector<u64> s;
  for (int l = 0, k = 0; l < n; l += c, ++k)
  {
    // 第 k 块从第 l 项开始。
    // 前 k 块 q 乘 f 落在这一块的和。最多加 15 个乘积，u64 放得下。
    s.assign(w, 0);
    for (int j = 1; j <= k; ++j)
      for (int i = 0; i < w; ++i) s[i] += (u64)F[j][i] * Q[k - j][i];
    for (int i = 0; i < w; ++i) p[i] = s[i] % mod;
    // 超长的项只会绕回前 c 项，要用的后 c 项是对的。
    intt(p);
    // 减掉这个和，再乘 g，就是这一块的商。
    for (int i = 0; i < c; ++i) p[i] = 0, p[c + i] = (q[l + i] + mod - p[c + i]) % mod;
    ntt(p);
    for (int i = 0; i < w; ++i) p[i] = (int)p[i] * g[i] % mod;
    intt(p);
    copy(&p[c], &p[c] + c, &q[l]);
    // 存下点值，后面每一块都要用。
    Q[k].assign(&q[l], &q[l] + c), Q[k].resize(w), ntt(Q[k]);
    F[k + 1].assign(&f[l], &f[l] + w), ntt(F[k + 1]);
  }
  q.resize(n);
  for (int i = 0; i < n; ++i) q[i] = (int)q[i] * inv[i] % mod;
  return q;
}
#endif

#ifndef ACM_POLY_POLY_EXP
#define ACM_POLY_POLY_EXP
// 返回 exp(f) 的前 n 项，n 是 f 的长度。f[0] 必须是 0。
Poly poly_exp(Poly f)
{
  // 分成最多 16 块，每块 c 项，块内用长 w 的变换。
  int n = f.size(), c = max<int>(1, bit_ceil((u64)n) / 16), w = 2 * c;
  if (n < 2) return Poly(n, 1);
  // inv[i] 是 i 的逆元，不够长时接着往后算，多次调用共用。
  static Poly inv{0, 1};
  for (int i = inv.size(); i < n + c; ++i)
    inv.push_back((mod - mod / i) * inv[mod % i] % mod);
  // 第 0 块递归算出。g 是它的逆的点值，p 是做变换用的临时数组。
  Poly h = poly_exp(Poly(f.begin(), f.begin() + c)), g = poly_inverse(h), p(w);
  g.resize(w), ntt(g);
  // 后面补 0，最后一块不满 c 项也能照常取。
  f.resize(n + c), h.resize(n + c);
  // 从这里起 f 的每一项都乘上下标。
  for (int i = 0; i < n; ++i) f[i] = f[i] * i % mod;
  // 把 p 的后 c 项乘上点值为 b 的多项式，结果仍看后 c 项。
  // 超长的项只会绕回前 c 项，用之前清零即可。
  auto mul = [&](Poly& b)
  {
    fill(p.begin(), p.begin() + c, 0);
    ntt(p);
    for (int i = 0; i < w; ++i) p[i] = (int)p[i] * b[i] % mod;
    intt(p);
  };
  // H[j] 是 h 第 j 块的点值，F[d] 是 f 第 d-1 和第 d 两块合起来的点值。
  Poly F[16], H[16];
  vector<u64> s;
  for (int l = c, k = 1; l < n; l += c, ++k)
  {
    // 上一块 h 刚算完，先求它的点值。
    H[k - 1].assign(&h[l - c], &h[l]);
    H[k - 1].resize(w), ntt(H[k - 1]);
    F[k].assign(&f[l - c], &f[l - c] + w), ntt(F[k]);
    // 前 k 块 h 乘 f 落在这一块的和，放进 p。最多加 15 个乘积，u64 放得下。
    s.assign(w, 0);
    for (int j = 1; j <= k; ++j)
      for (int i = 0; i < w; ++i) s[i] += (u64)F[j][i] * H[k - j][i];
    for (int i = 0; i < w; ++i) p[i] = s[i] % mod;
    intt(p);
    // 乘 g，每项除以下标，再乘第 0 块，就是这一块的 h。
    mul(g);
    for (int i = 0; i < c; ++i) p[c + i] = (int)p[c + i] * inv[l + i] % mod;
    mul(H[0]);
    copy(&p[c], &p[c] + c, &h[l]);
  }
  h.resize(n);
  return h;
}
#endif

#ifndef ACM_POLY_POLY_POWER
#define ACM_POLY_POLY_POWER
// 返回 f 的 k 次方的前 n 项，n 是 f 的长度，k 不能是负数。
Poly poly_power(const Poly& f, int k)
{
  // f 最低的非零项是 c 乘 x 的 z 次方。
  int n = f.size(), z = 0;
  while (z < n && !f[z]) ++z;
  Poly h(n);
  if (n && !k) h[0] = 1;
  // 答案最低是 x 的 z·k 次方，超出前 n 项就全是 0。z·k 可能溢出，用除法比。
  if (!k || z == n || (z && k > (n - 1) / z)) return h;
  // g 是 f 除掉这一项后的结果，常数项是 1。答案只剩 n - shift 项要求。
  int c = f[z], inv = qpow(c), shift = z * k;
  Poly g(f.begin() + z, f.begin() + n - shift + z);
  for (u32& x : g) x = x * inv % mod;
  // 取 ln，乘 k，再取 exp，就是 g 的 k 次方。
  g = poly_log(g);
  for (u32& x : g) x = k % mod * x % mod;
  g = poly_exp(g);
  // 乘回 c 的 k 次方，再整体右移 shift 位。
  int ck = qpow(c, k % (mod - 1));
  for (int i = shift; i < n; ++i) h[i] = g[i - shift] * ck % mod;
  return h;
}
#endif
