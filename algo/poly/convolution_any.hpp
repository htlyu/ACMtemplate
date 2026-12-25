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
// 要反复乘的数 w。q 是 w · 2³² / mod 取整，用它估出商，乘的时候就不用除法。
struct Twiddle
{
  u32 w, q;
  Twiddle(u64 w) : w(w), q((w << 32) / mod) {}
  // 结果与 w · x 同余，在 0 到 2mod 之间。
  u32 operator*(u32 x) { return x * w - u32((u64)x * q >> 32) * mod; }
};
// 变换的基本一步：正变换算 a + wb 和 a - wb，逆变换倒着做。
// 中途不化到最简，正变换的数都小于 4mod，逆变换的数都小于 2mod。
template <bool inv> void butterfly(u32& a, u32& b, Twiddle w)
{
  const u32 M = 2 * mod;
  u32 x = a, y = b;
  // min(x, x - M)：x 够减才减 M，不够减时 x - M 会绕成很大的数。
  if (inv) a = min(x + y, x + y - M), b = w * (x - y + M);
  else x = min(x, x - M), y = w * y, a = x + y, b = x - y + M;
}
// 单位根表，第 k 段用 ntt_w[k]，不够长时自动翻倍。
Poly ntt_w{1};
// ntt(f) 是正变换，得到次序打乱的点值；intt(f) 把它们还原成系数。
// f 的长度必须是 2 的幂。
template <bool inv = false> void ntt(Poly& f)
{
  int n = f.size(), odd = countr_zero((u64)n) % 2;
  while (ssize(ntt_w) < n / 2)
  {
    int m = ntt_w.size(), g = qpow(3, mod / 4 / m);
    for (int i = 0; i < m; ++i) ntt_w.push_back(ntt_w[i] * g % mod);
  }
  // 把长 4h 的第 k 段一次做两层，数组少扫一半遍数。
  // u 是外层的根，v、w 是内层左右两段的根。
  auto two = [&](int k, int h)
  {
    u32* p = &f[4 * h * k];
    Twiddle u = ntt_w[k], v = ntt_w[2 * k], w = ntt_w[2 * k + 1];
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
    for (int i = 0; i < odd * n / 2; ++i) butterfly<inv>(f[i], f[i + n / 2], 1);
    for (int h = n >> (2 + odd); h > 1; h /= 4)
      for (int k = 0; 4 * h * k < n; ++k) two(k, h);
  }
  // h = 1 单独写成常数，编译器才会几段一起算。
  for (int k = 0; k < n / 4; ++k) two(k, 1);
  if (inv)
  {
    for (int h = 4; 4 * h <= n; h *= 4)
      for (int k = 0; 4 * h * k < n; ++k) two(k, h);
    for (int i = 0; i < odd * n / 2; ++i) butterfly<inv>(f[i], f[i + n / 2], 1);
    // 用的还是正变换的根，所以要翻转。
    reverse(f.begin() + 1, f.end());
  }
  // 化到 0 至 mod - 1，逆变换还要除以 n。
  // mod - (mod - 1) / n 就是 n 的逆元。
  Twiddle g = inv ? mod - (mod - 1) / n : 1;
  for (u32& x : f) x = g * x, x = min(x, x - (u32)mod);
}
const auto intt = ntt<true>;
// 返回 a 与 b 的乘积。
Poly convolve(Poly a, Poly b)
{
  if (a.empty() || b.empty()) return {};
  int m = a.size() + b.size() - 1, n = bit_ceil((u64)m);
  a.resize(n), b.resize(n);
  ntt(a), ntt(b);
  for (int i = 0; i < n; ++i) a[i] = (int)a[i] * b[i] % mod;
  intt(a), a.resize(m);
  return a;
}
#endif

#ifndef ACM_POLY_FFT
#define ACM_POLY_FFT
// 复数 x + yi。自带的 complex 乘法有额外检查，更慢，所以自己写。
struct FftNum
{
  double x = 0, y = 0;
  FftNum operator+(FftNum b) const { return {x + b.x, y + b.y}; }
  FftNum operator-(FftNum b) const { return {x - b.x, y - b.y}; }
  FftNum operator*(FftNum b) const { return {x * b.x - y * b.y, x * b.y + y * b.x}; }
};
// 基本一步：正变换算 a + wb 和 a - wb。
// 逆变换倒着做，除以 w 就是乘 (w.x, -w.y)。少除的 2 留到最后一起除。
template <bool inv> void fft_step(FftNum& a, FftNum& b, FftNum w)
{
  FftNum x = a, y = inv ? b : b * w;
  a = x + y, b = x - y;
  if (inv) b = b * FftNum{w.x, -w.y};
}
// 段的编号同线段树：整段是 1，第 j 段的两半是 2j 和 2j + 1。
// fft_w[j] 是第 j 段要乘的 w，不够长时自动重算。开头的 0 号不用。
vector<FftNum> fft_w(1);
// fft(f) 把系数换成点值，ifft(f) 还原成系数。f 的长度必须是 2 的幂。
template <bool inv = false> void fft(vector<FftNum>& f)
{
  int n = f.size(), odd = countr_zero((u64)n) % 2;
  if (ssize(fft_w) < n)
  {
    fft_w.resize(n);
    const double q = acos(-1) / 2;
    // t[j] 是 w 的角度：左半段是父亲的一半，右半段再加 90 度。
    vector<double> t(n, -q);
    for (int j = 0; j < n; j += 2)
    {
      t[j] = t[j / 2] / 2, t[j + 1] = t[j] + q;
      double c = cos(t[j]), s = sin(t[j]);
      fft_w[j] = {c, s}, fft_w[j + 1] = {-s, c};
    }
  }
  // 一次做两层。正变换的段长 len 从 n 开始每次除以 4，逆变换反过来。
  for (int s = 1; s < n; s *= 4)
  {
    int len = inv ? s * (odd ? 2 : 4) : n / s, h = len / 4;
    for (int i = 0, j = n / len; i < n; i += len, ++j)
    {
      FftNum *p = &f[i], u = fft_w[j];
      // 层数是奇数时，会剩下长为 2 的段，只做一层。
      if (len == 2)
      {
        fft_step<inv>(p[0], p[1], u);
        continue;
      }
      FftNum v = fft_w[2 * j], w = fft_w[2 * j + 1];
      for (int k = 0; k < h; ++k)
      {
        FftNum a = p[k], b = p[k + h], c = p[k + 2 * h], d = p[k + 3 * h];
        if (!inv) fft_step<inv>(a, c, u), fft_step<inv>(b, d, u);
        fft_step<inv>(a, b, v), fft_step<inv>(c, d, w);
        if (inv) fft_step<inv>(a, c, u), fft_step<inv>(b, d, u);
        p[k] = a, p[k + h] = b, p[k + 2 * h] = c, p[k + 3 * h] = d;
      }
    }
  }
  if (inv)
    for (auto& [x, y] : f) x /= n, y /= n;
}
const auto ifft = fft<true>;
// 返回实数多项式 a 与 b 的乘积。结果是整数时自己用 llround 取整。
vector<double> fft_convolve(const vector<double>& a, const vector<double>& b)
{
  if (a.empty() || b.empty()) return {};
  // 前 n 项放实部，后 n 项放虚部，所以变换长度 n 只要乘积项数的一半。
  // at(f, i) 就是第 i 项存放的位置。
  int m = a.size() + b.size() - 1, n = bit_ceil((u64)(m + 1) / 2);
  vector<FftNum> f(n), g(n);
  auto at = [&](auto& f, int i) -> double& { return i < n ? f[i].x : f[i - n].y; };
  for (int i = 0; i < ssize(a); ++i) at(f, i) = a[i];
  for (int i = 0; i < ssize(b); ++i) at(g, i) = b[i];
  fft(f), fft(g);
  for (int i = 0; i < n; ++i) f[i] = f[i] * g[i];
  ifft(f);
  vector<double> c(m);
  for (int i = 0; i < m; ++i) c[i] = at(f, i);
  return c;
}
#endif

#ifndef ACM_POLY_CONVOLUTION_ANY
#define ACM_POLY_CONVOLUTION_ANY
// 返回 a 与 b 的卷积。M = 0 时是真实值，M > 0 时对 M 取模。
vector<int> convolve_any(const vector<int>& a, const vector<int>& b, int M = 0)
{
  u32 seed = 1;
  // 同一个多项式存两份：f 用来算近似值，g 用来算除以 mod 的余数。
  auto load = [&](const vector<int>& s, vector<double>& f, Poly& g)
  {
    for (int i = 0; i < ssize(s); ++i)
    {
      int x = s[i];
      // 随机把一部分 x 换成 x - M，正负抵消，小数误差就小。
      // r 是 0 到 M - 1 的随机数。M = 0 时减 0，等于不换。
      seed = seed * 1664525 + 1013904223;
      int r = (int)seed * M >> 32;
      x -= r < x ? M : 0;
      f[i] = x, g[i] = (x % mod + mod) % mod;
    }
  };
  vector<double> f(a.size()), h(b.size());
  Poly p(a.size()), q(b.size());
  load(a, f, p), load(b, h, q);
  // f 改存近似的乘积，p 改存乘积除以 mod 的余数。
  f = fft_convolve(f, h), p = convolve(p, q);
  vector<int> c(f.size());
  for (int i = 0; i < ssize(c); ++i)
  {
    // 真实值是 k · mod + p[i]，用近似值 f[i] 求出 k。
    int k = llround((f[i] - p[i]) / mod);
    // 取模时先把 k 对 M 取模，后面的乘积才放得下。
    int r = M ? (k % M * mod + p[i]) % M : k * mod + p[i];
    c[i] = M && r < 0 ? r + M : r;
  }
  return c;
}
#endif
