#ifndef ACM_POLY_WALSH_TRANSFORM
#define ACM_POLY_WALSH_TRANSFORM
// 沃尔什变换，原地改 f，长度必须是 2 的幂。inv 为真时做逆变换。
// 只有加减，不取模。异或的逆变换做完，每项还要除以 n。
template <char op, bool inv = false> void walsh(vector<int>& f)
{
  int n = f.size(), h = 1 + countr_zero((u64)n) % 2;
  // 换运算改这里：x、y 的下标只差一位，x 的那位是 0，y 的是 1。
  auto step = [](int& x, int& y)
  {
    int a = x, b = y;
    if (op == '&') x = inv ? a - b : a + b;
    if (op == '|') y = inv ? b - a : a + b;
    if (op == '^') x = a + b, y = a - b;
  };
  // n 是 2 的奇数次方时 h 从 2 开始，最低位在这里单独做。
  if (h == 2)
    for (int i = 0; i < n; i += 2) step(f[i], f[i + 1]);
  // 其余的位两位一组，数组少扫一半遍数。
  for (; h < n; h *= 4)
    for (int i = 0; i < n; i += 4 * h)
      for (int j = i; j < i + h; ++j)
      {
        int a = f[j], b = f[j + h], c = f[j + 2 * h], d = f[j + 3 * h];
        step(a, b), step(c, d), step(a, c), step(b, d);
        f[j] = a, f[j + h] = b, f[j + 2 * h] = c, f[j + 3 * h] = d;
      }
}
// 返回 c，c[k] 是所有满足 i op j = k 的 a[i] · b[j] 之和，对 mod 取模。
template <char op, int mod = 998244353>
vector<int> bitwise_convolve(vector<int> a, vector<int> b)
{
  // 长度补到 2 的幂。g 是异或要乘的 n 的逆元，每翻一倍就乘一次 2 的逆元。
  int n = bit_ceil(max(a.size(), b.size())), g = 1;
  a.resize(n), b.resize(n);
  if (op == '^')
    for (int h = 1; h < n; h *= 2) g = g * (mod / 2 + 1) % mod;
  walsh<op>(a), walsh<op>(b);
  for (int i = 0; i < n; ++i) a[i] = a[i] % mod * (b[i] % mod) % mod * g % mod;
  walsh<op, true>(a);
  for (int& x : a)
  {
    x %= mod;
    if (x < 0) x += mod;
  }
  return a;
}
#endif
