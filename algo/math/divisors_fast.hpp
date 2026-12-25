#ifndef ACM_MATH_DIVISORS_FAST
#define ACM_MATH_DIVISORS_FAST
namespace fast
{
// 由质因子列表生成全部约数，相同的质因子要挨在一起。
inline vector<int> divisors_from_factors(const vector<int>& factors)
{
  // d 为空指针时只数个数，否则把约数填进 d。
  auto fill = [&](int* d)
  {
    // n 是已有约数个数，p 是当前质数，
    // b 是第一次遇到 p 时已有的约数个数。
    int n = 1, b = 0, p = 0;
    for (int x : factors)
    {
      if (x != p) p = x, b = n;
      if (d)
        // 最近 b 个约数各乘一次 x，得到 b 个新约数。
        for (int j = n; j < n + b; ++j) d[j] = d[j - b] * x;
      n += b;
    }
    return n;
  };
  vector<int> d(fill(nullptr));
  d[0] = 1;
  fill(d.data());
  return d;
}
} // namespace fast
#endif
