#ifndef ACM_MISC_KTH_SMALLEST_FAST
#define ACM_MISC_KTH_SMALLEST_FAST
namespace fast
{
// 求 a[l..r] 里第 k 小的数，会打乱这一段的顺序。
inline optional<int> kth_smallest(vector<int>& a, int l, int r, int k)
{
  if (k < 1 || k > r - l + 1) return nullopt;
  // 还需要看的范围是 [p, q)，答案排好序后应在位置 pos。
  auto p = a.begin() + l, q = a.begin() + r + 1, pos = p + (k - 1);
  // 每轮选分界值 x，按小于、等于、大于 x 分三段，只留一段。
  for (int t = 0;; ++t)
  {
    int n = q - p, x;
    // 范围大就抽样选 x。范围小，或已抽样三次，就用平均值，
    // 保证最坏也快。数到 1e18 时总和会超出 long long，所以用 i128。
    if (t < 3 && n >= 128)
    {
      // 每 d 个数取一个，共 s 个，换到最前面并排序。答案约是第 j 个样本。
      // 往中间偏 4 个再取，让答案更可能落在较短的一侧。
      int d = n / 128, s = n / d, j = (pos - p) / d;
      for (int i = 0; i < s; i++) iter_swap(p + i, p + i * d + d / 2);
      sort(p, p + s);
      x = p[j + (j < s / 2 ? 4 : -4)];
    }
    else x = accumulate(p, q, i128(0)) / n;
    // 小于 x 的数都换到前面，占 [p, u)。换到 u 的数小于 x，u 才前进一格。
    // 不写 if，因为数据乱时 CPU 常猜错走哪边，会慢。
    auto u = p;
    for (auto i = p; i != q; ++i) iter_swap(i, u), u += *u < x;
    if (pos < u) q = u;
    else
    {
      // 把等于 x 的数接着放，占 [u, p)。pos 在其中，答案就是 x。
      p = partition(u, q, [&](int z) { return z == x; });
      if (pos < p) return x;
    }
  }
}
} // namespace fast
#endif
