#ifndef ACM_POLY_SUBSET_CONVOLUTION
#define ACM_POLY_SUBSET_CONVOLUTION
// 子集卷积：把集合 s 拆成 t 和剩下的 r，c[s] 是所有 a[t] · b[r] 之和。
// a、b 一样长，长度是 2 的幂，最大 2²⁰。
template <int mod = 998244353>
vector<int> subset_convolve(vector<int> a, const vector<int>& b)
{
  int n = a.size(), m = countr_zero((u64)n);
  const unsigned M = mod;
  // f[s][k]：s 的子集中，恰有 k 个元素的那些 a 值之和。g 对应 b。
  // 用 32 位存，省内存也更快。
  using Row = array<unsigned, 21>;
  vector<Row> f(n), g(n);
  auto count = [](int s) { return popcount((u64)s); };
  for (int s = 0; s < n; ++s) f[s][count(s)] = a[s], g[s][count(s)] = b[s];
  // 取模的加减：x - M 不够减时会绕成很大的数，min 就选另一个。
  auto add = [&](unsigned& x, unsigned y) { x = min(x + y, x + y - M); };
  auto sub = [&](unsigned& x, unsigned y) { x = min(x - y, x - y + M); };
  // 逐位处理：含这一位的行，加上（或减去）去掉这一位的行。
  // 前 r 行凑满 2h 行就立刻合并，总在附近的内存上算，比逐位扫全表快。
  auto sweep = [&](vector<Row>& v, auto op)
  {
    for (int r = 2; r <= n; r += 2)
      for (int h = 1; r % (2 * h) == 0; h *= 2)
        for (int s = r - h; s < r; ++s)
          for (int k = 0; k <= 20; ++k) op(v[s][k], v[s - h][k]);
  };
  sweep(f, add), sweep(g, add);
  for (int s = 0; s < n; ++s)
  {
    // 两行当成多项式相乘。元素个数小于 p 的项以后用不到，不算。
    int p = count(s);
    Row c{};
    for (int k = p; k <= m; ++k)
    {
      // x 够减就减去 8mod²，这样一直加也不会溢出。
      u64 x = 0, big = (u64)8 * mod * mod;
      for (int i = k - p; i <= p; ++i)
        x += (u64)f[s][i] * g[s][k - i], x = min(x, x - big);
      c[k] = x % mod;
    }
    f[s] = c;
  }
  sweep(f, sub);
  for (int s = 0; s < n; ++s) a[s] = f[s][count(s)];
  return a;
}
#endif
