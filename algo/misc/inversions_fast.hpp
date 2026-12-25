#ifndef ACM_MISC_INVERSIONS_FAST
#define ACM_MISC_INVERSIONS_FAST
namespace fast
{
// 求逆序对（前面的数严格大于后面的数）的个数，并把 a 排成升序。
inline int count_inversions(vector<int>& a)
{
  int n = ssize(a) - 1, ans = 0;
  if (n < 2) return 0;
  // b 是划分时暂存较大数的临时数组。
  auto b = make_unique_for_overwrite<int[]>(n);
  // 处理从 x[0] 开始的 len 个数。
  auto solve = [&](auto&& self, int* x, int len) -> void
  {
    // 开头若一路不升，直接数逆序对，再整段反转成升序。
    // big 是前面严格大于 x[i] 的数有几个，相等的不算。
    int i = 1;
    for (int big = 0; i < len && x[i] <= x[i - 1]; i++)
    {
      if (x[i] < x[i - 1]) big = i;
      ans += big;
    }
    reverse(x, x + i);
    // 接着做插入排序，每个数往前挪几格就有几个逆序对。
    // len 超过 48 且总共挪得太多时停下，改用下面的划分。
    int start = ans;
    for (; i < len && (len <= 48 || ans - start <= len / 32); ++i)
    {
      int v = x[i], j = i;
      while (j && x[j - 1] > v) x[j] = x[j - 1], --j;
      x[j] = v;
      ans += i - j;
    }
    if (i >= len) return;
    // 数到 1e18 时总和会超出 long long，所以用 i128。
    i128 sum = accumulate(x, x + len, i128(0));
    // cut 是平均值向下取整。总和为负又除不尽时，要多减 1。
    int cut = sum / len - (sum % len < 0);
    // 不超过 cut 的 p 个数留在 x 前部，其余放进 b，各自顺序不变。
    int p = 0;
    for (int i = 0; i < len; ++i)
    {
      // small 是 1 表示 v 归小的一边，是 0 归大的一边。
      int v = x[i], small = v <= cut;
      // 两边都写下 v，只有真正该去的一边会前进一格。
      // v 归小的一边时，前面 i-p 个较大数各和它组成一个逆序对。
      x[p] = b[i - p] = v;
      ans += small * (i - p);
      p += small;
    }
    // 较大的数接回后面，两部分再分别处理。
    copy_n(b.get(), len - p, x + p);
    self(self, x, p);
    self(self, x + p, len - p);
  };
  solve(solve, a.data() + 1, n);
  return ans;
}
} // namespace fast
#endif
