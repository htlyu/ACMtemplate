#ifndef ACM_MISC_FRACTIONAL_FAST
#define ACM_MISC_FRACTIONAL_FAST
namespace fast
{
// 从 a 中恰好选 k 项，让分子之和除以分母之和最大。
inline long double max_ratio(vector<pair<int, int>> a, int k)
{
  // p、q 是上一轮所选 k 项的分子和与分母和，p/q 是当前答案。
  for (int p = 0, q = 0;;)
  {
    // 前 k 项是这一轮的选择。两个和 u、v 都没变，说明不能更好了。
    int u = 0, v = 0;
    for (int i = 0; i < k; i++) u += a[i].first, v += a[i].second;
    if ((p == u && q == v) || k == ssize(a)) return (long double)u / v;
    p = u, q = v;
    // 给每项打分 q*x-p*y，把分数最大的 k 项换到最前面。
    // 只比两项的分数之差，每次比较少做两次乘法。
    // 和可到 1e15，再乘 1e9 会超出 long long，所以用 i128。
    // 同分时先选分母小的，免得在同样好的选法间来回换。
    nth_element(a.begin(), a.begin() + k - 1, a.end(),
                [&](auto x, auto y)
                {
                  i128 l = (i128)q * (x.first - y.first);
                  i128 r = (i128)p * (x.second - y.second);
                  return l == r ? x.second < y.second : l > r;
                });
  }
}
} // namespace fast
#endif
