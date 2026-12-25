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
