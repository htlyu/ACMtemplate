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

#ifndef ACM_MATH_BINOMIAL
#define ACM_MATH_BINOMIAL
// 预处理阶乘，之后每次求组合数只要两次乘法。p 是质数，n < p。
struct Binomial
{
  // f[i] 是 i 的阶乘，g[i] 是 f[i] 的逆元，也就是模 p 时的 1 / i!。
  int p;
  vector<int> f, g;
  Binomial(int n, int p) : p(p), f(n + 1, 1), g(n + 1, 1)
  {
    for (int i = 1; i <= n; ++i) f[i] = f[i - 1] * i % p;
    // 用快速幂求 n! 的 p-2 次方，它就是 n! 的逆元。
    for (int x = f[n], k = p - 2; k; k /= 2, x = x * x % p)
      if (k & 1) g[n] = g[n] * x % p;
    // 1 / (i-1)! 等于 1 / i! 再乘 i，所以倒着推，不用再求逆元。
    for (int i = n; i; --i) g[i - 1] = g[i] * i % p;
  }

  // 从 n 个不同的东西里选 k 个，C 不管顺序，A 还要排成一列。
  int C(int n, int k) const
  {
    return k < 0 || k > n ? 0 : f[n] * g[k] % p * g[n - k] % p;
  }
  int A(int n, int k) const { return k < 0 || k > n ? 0 : f[n] * g[n - k] % p; }
  // n 个相同的球放进 k 个不同的盒子，可以有空盒。没有盒子时只能放 0 个球。
  int balls(int n, int k) const { return k ? C(n + k - 1, n) : n == 0; }
  // a 个左括号和 b 个右括号排成一列，任何前缀里右括号都不比左括号多。
  int ballot(int a, int b) const
  {
    return b > a ? 0 : (C(a + b, b) - C(a + b, b - 1) + p) % p;
  }
  // 第 n 个卡特兰数，也就是 n 对括号的合法排法。
  int catalan(int n) const { return ballot(n, n); }
  // d[i]：i 个人都拿到别人的帽子，有几种拿法。它等于 i * d[i-1] ± 1，
  // i 是偶数加 1，是奇数减 1。
  vector<int> derangements(int n) const
  {
    vector<int> d(n + 1, 1);
    for (int i = 1; i <= n; ++i) d[i] = (d[i - 1] * i + (i & 1 ? p - 1 : 1)) % p;
    return d;
  }
};
#endif

#ifndef ACM_POLY_COUNTING_SERIES
#define ACM_POLY_COUNTING_SERIES
// 每个函数都返回第 0 到 n 项，模 998244353。各函数互不调用，可以只抄一个。
// 分拆数：第 i 项是把 i 拆成若干正整数之和的方案数，不管次序。
Poly partition_numbers(int n)
{
  // (1-x)(1-x²)(1-x³)... 展开后只有这些位置非零，它的逆就是答案。
  Poly f(n + 1);
  for (int k = 0; k * (3 * k - 1) / 2 <= n; ++k)
    for (int i : {k * (3 * k - 1) / 2, k * (3 * k + 1) / 2})
      if (i <= n) f[i] = k % 2 ? mod - 1 : 1;
  return poly_inverse(f);
}
// 贝尔数：第 i 项是把 i 个不同的东西分成若干组的方案数，组不编号。
Poly bell_numbers(int n)
{
  // b.f[i] 是 i!，b.g[i] 是 1/i!，后面几个函数也一样。
  Binomial b(n, mod);
  Poly f(b.g.begin(), b.g.end());
  f[0] = 0, f = poly_exp(f);
  for (int i = 0; i <= n; ++i) f[i] = f[i] * b.f[i] % mod;
  return f;
}
// 第一类斯特林数：第 k 项是把 n 个不同的人排成 k 个圆圈的方案数。
Poly stirling_first_row(int n)
{
  // 答案是 x(x+1)...(x+n-1) 的系数。先求前一半，平移后就是后一半。
  if (!n) return {1};
  Poly f = stirling_first_row(n / 2);
  f = convolve(f, taylor_shift(f, n / 2));
  if (n % 2 == 0) return f;
  // n 是奇数时还差一个因式 x+n-1。前面插 0 是乘 x，再加上原来的 n-1 倍。
  f.insert(f.begin(), 0);
  for (int i = 0; i < n; ++i) f[i] = (f[i] + f[i + 1] * (n - 1)) % mod;
  return f;
}
// 第二类斯特林数：第 k 项是把 n 个不同的东西分成 k 个非空组的方案数。
Poly stirling_second_row(int n)
{
  Binomial b(n, mod);
  Poly f(n + 1), g(n + 1);
  // f[i] 先存 i 的 n 次方。只有质数用快速幂，合数由两个因数相乘得到。
  for (int i = 0; i <= n; ++i)
  {
    if (!f[i]) f[i] = qpow(i, n);
    for (int j = 2; j <= i && i * j <= n; ++j) f[i * j] = (int)f[i] * f[j] % mod;
  }
  for (int i = 0; i <= n; ++i)
    f[i] = f[i] * b.g[i] % mod, g[i] = i % 2 ? mod - b.g[i] : b.g[i];
  f = convolve(f, g), f.resize(n + 1);
  return f;
}
// 伯努利数：B[0] = 1，B[1] = -1/2，B[2] = 1/6，用来求 k 次方和。
Poly bernoulli_numbers(int n)
{
  // 答案除以 i! 后，是 (e^x - 1) / x 的逆，后者第 i 项是 1/(i+1)!。
  Binomial b(n + 1, mod);
  Poly f = poly_inverse(Poly(b.g.begin() + 1, b.g.end()));
  for (int i = 0; i <= n; ++i) f[i] = f[i] * b.f[i] % mod;
  return f;
}
// 第 i 项是 i 个有编号的点连成连通图的方案数，无重边自环，第 0 项是 0。
Poly connected_graph_numbers(int n)
{
  Binomial b(n, mod);
  Poly f(n + 1);
  // c 是 i 个点的所有图数，也就是 2 的 i(i-1)/2 次方，p 是 2 的 i 次方。
  for (int i = 0, c = 1, p = 1; i <= n; ++i)
  {
    f[i] = c * b.g[i] % mod;
    // 多一个点，它和前面 i 个点各自可连可不连，图数乘 p。
    c = c * p % mod, p = p * 2 % mod;
  }
  f = poly_log(f);
  for (int i = 0; i <= n; ++i) f[i] = f[i] * b.f[i] % mod;
  return f;
}
#endif
