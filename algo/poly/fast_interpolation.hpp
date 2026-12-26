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

#ifndef ACM_POLY_MULTIPOINT_EVALUATION
#define ACM_POLY_MULTIPOINT_EVALUATION
// 一组取值点 x 的乘积树，建好后可以对很多个多项式求值。
// 每个节点管一段连续的点 a，存这些 (X - a) 的乘积。叶子管 16 个点。
struct PointTree
{
  // n 是点数，N 是补 0 后的点数，是 2 的幂。
  int n, N;
  // leaf 从第 l 项起的 16 项是管第 l 个点的叶子的系数，M 是根的系数。
  // 乘积的最高次项一定是 1，都省掉不存。
  Poly a, leaf, M;
  // T[k] 是叶子往上第 k 层，叶子是第 0 层。
  // 每个节点管 m 个点，存乘积做长 2m 的 NTT 后的 2m 个点值。
  vector<Poly> T;
  PointTree(const Poly& x) : n(x.size()), N(bit_ceil(max<u64>(n, 16))), a(x)
  {
    a.resize(N), M.resize(N);
    // 叶子直接暴力，逐个乘 (X - a[i])。乘到 16 次的那一项正好丢掉。
    for (int l = 0; l < n; l += 16)
    {
      M[l] = 1;
      for (int i = l; i < l + 16; ++i)
        for (int j = l + 15, v = mod - a[i]; j >= l; --j)
          M[j] = (v * M[j] + (j > l ? M[j - 1] : 0)) % mod;
    }
    leaf = M;
    // M 一直存当前这一层的系数，相邻两段乘起来就是上一层。
    // 只补了 0 的段乘积是 X 的幂，存下的系数全是 0，不用算。
    // S 装这一层的点值，算完放进 T。b 是临时数组。
    for (int m = 16; m < N; m *= 2)
    {
      Poly S(2 * N), b;
      for (int l = 0; l < n; l += 2 * m)
      {
        for (int c : {l, l + m})
        {
          b.assign(&M[c], &M[c] + m), b.resize(2 * m), b[m] = 1;
          ntt(b);
          copy(b.begin(), b.end(), &S[2 * c]);
        }
        for (int i = 0; i < 2 * m; ++i) b[i] = (int)b[i] * S[2 * l + i] % mod;
        // 最高次项的 1 绕回到了常数项，减掉它。
        intt(b), b[0] = (b[0] + mod - 1) % mod;
        copy(b.begin(), b.end(), &M[l]);
      }
      T.push_back(move(S));
    }
  }
  // 返回 f 在每个点处的值。
  Poly eval(Poly f)
  {
    int L = f.size();
    // 点或系数很少时直接代入，省掉大变换。
    if (min(n, L) <= 16)
    {
      Poly y(n);
      for (int i = 0; i < n; ++i)
        for (u32 x : views::reverse(f)) y[i] = ((int)y[i] * a[i] + x) % mod;
      return y;
    }
    // 求 f / M 展开后 X 的 -N 到 -1 次项，放进 f[0] 到 f[N-1]。
    // 倒着放系数，就变成普通的幂级数除法。
    Poly g(M.rbegin(), M.rend()), b, d;
    g.insert(g.begin(), 1), g.resize(L);
    reverse(f.begin(), f.end());
    f = convolve(f, poly_inverse(g));
    f.resize(L), reverse(f.begin(), f.end()), f.resize(N);
    // 从根往下。去左边就乘右边的乘积，去右边就乘左边的。
    for (int k = T.size() - 1, m = N / 2; k >= 0; --k, m /= 2)
      for (int l = 0; l < n; l += 2 * m)
      {
        b.assign(&f[l], &f[l] + 2 * m), d.resize(2 * m), ntt(b);
        for (int c = 0; c <= m; c += m)
        {
          u32* s = &T[k][2 * (l + m - c)];
          for (int i = 0; i < 2 * m; ++i) d[i] = (int)b[i] * s[i] % mod;
          // 绕回来的项只弄脏前一半，要留的 -m 到 -1 次项在后一半。
          intt(d), copy(&d[m], &d[m] + m, &f[l + c]);
        }
      }
    for (int l = 0; l < n; l += 16)
    {
      // 再乘回叶子的乘积，得到 f 除以它的余数 r，不到 16 项。
      u32 r[16];
      for (int k = 0; k < 16; ++k)
      {
        // 最多加 16 个乘积，u64 放得下。
        u64 s = f[l + k];
        for (int j = k + 1; j < 16; ++j) s += (u64)leaf[l + j] * f[l + 16 + k - j];
        r[k] = s % mod;
      }
      // 余数和 f 在这些点上的值一样，从高位到低位逐项代入。
      // w 是取值点。要反复乘它，用 ntt 里的 Twiddle 比取模快。
      for (int i = l; i < l + 16; ++i)
      {
        Twiddle w = a[i];
        u32 s = 0;
        for (int k = 15; k >= 0; --k) s = w * s + r[k];
        f[i] = s % mod;
      }
    }
    f.resize(n);
    return f;
  }
};
#endif

#ifndef ACM_POLY_FAST_INTERPOLATION
#define ACM_POLY_FAST_INTERPOLATION
// 求次数小于 n 且经过所有点 (x[i], y[i]) 的多项式，返回 n 个系数。
// x 两两不同。传入 x 或 move(t) 复用已有树，得到的函数可传多组 y。
auto prepare_interpolation(PointTree t)
{
  int n = t.n, N = t.N;
  // M 是所有 (X - x[i]) 的乘积，d 先存 M 的导数，再换成它在各点的值。
  // 树里补了 N - n 个 0，所以 M 的系数往后错开了 N - n 项。
  Poly d(n), q(n + 1, 1);
  for (int i = 1; i <= n; ++i) d[i - 1] = i * (i < n ? t.M[N - n + i] : 1) % mod;
  d = t.eval(move(d));
  // q 是 d 的前缀积，v 是前缀积的逆元，这样只求一次逆元。
  for (int i = 0; i < n; ++i) q[i + 1] = (int)q[i] * d[i] % mod;
  for (int i = n - 1, v = qpow(q[n]); i >= 0; --i)
  {
    q[i] = v * q[i] % mod;
    v = v * d[i] % mod;
  }
  // q[i] 是 1 / d[i]。末项保留原总积，等于 0 说明有重合的点。
  return [t = move(t), q = move(q)](const Poly& y)
  {
    int n = t.n, N = t.N;
    if (!q[n] || ssize(y) != n) return Poly{};
    Poly p(N), b, c;
    for (int i = 0; i < n; ++i)
    {
      // w 是 y[i] / d[i]，也就是第 i 项的倍数。l 是所在叶子的起点。
      // e 从高位到低位，依次是叶子的乘积除以 (X - x[i]) 的各个系数。
      int w = (int)q[i] * y[i] % mod, l = i / 16 * 16, e = 1;
      for (int k = l + 15; k >= l; --k)
      {
        p[k] = (p[k] + w * e) % mod;
        e = (e * t.a[i] + t.leaf[k]) % mod;
      }
    }
    // 从叶子往上合并：左边的和乘右边的乘积，加上右边的和乘左边的乘积。
    for (int m = 16, k = 0; m < N; m *= 2, ++k)
      for (int l = 0; l < n; l += 2 * m)
      {
        const u32* s = &t.T[k][2 * l];
        b.assign(&p[l], &p[l] + m), b.resize(2 * m), ntt(b);
        c.assign(&p[l + m], &p[l + m] + m), c.resize(2 * m), ntt(c);
        for (int i = 0; i < 2 * m; ++i)
          b[i] = ((int)b[i] * s[2 * m + i] + (int)c[i] * s[i]) % mod;
        intt(b), copy(b.begin(), b.end(), &p[l]);
      }
    // 补的 0 让结果多乘了 X 的 N - n 次方，去掉前面这些项。
    return Poly(p.end() - n, p.end());
  };
}
Poly fast_interpolate(const Poly& x, const Poly& y)
{
  return prepare_interpolation(x)(y);
}
#endif
