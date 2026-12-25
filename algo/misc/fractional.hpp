#ifndef ACM_MISC_FRACTIONAL
#define ACM_MISC_FRACTIONAL
// 从 a 中恰好选 k 项，让分子之和除以分母之和最大。
inline long double max_ratio(vector<pair<int, int>> a, int k)
{
  // p、q 是当前所选 k 项的分子和与分母和，先随便选前 k 项。
  int p = 0, q = 0;
  for (int i = 0; i < k; i++) p += a[i].first, q += a[i].second;
  while (true)
  {
    // 换题改这里：一项的得分 q*x-p*y，大于 0 表示它比 p/q 更划算。
    // 和可到 1e15，再乘 1e9 会超出 long long，所以用 i128。
    auto score = [&](const pair<int, int>& t)
    { return (i128)q * t.first - (i128)p * t.second; };
    // 把得分最大的 k 项换到最前面。
    nth_element(a.begin(), a.begin() + k, a.end(),
                [&](const auto& s, const auto& t) { return score(s) > score(t); });
    int u = 0, v = 0;
    for (int i = 0; i < k; i++) u += a[i].first, v += a[i].second;
    // 新比值 u/v 没有变大，p/q 就是答案。两个和相乘也要 i128。
    if ((i128)u * q <= (i128)p * v) return (long double)p / q;
    p = u, q = v;
  }
}
#endif
