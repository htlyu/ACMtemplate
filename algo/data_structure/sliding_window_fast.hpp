#ifndef ACM_DATA_STRUCTURE_SLIDING_WINDOW_FAST
#define ACM_DATA_STRUCTURE_SLIDING_WINDOW_FAST
namespace fast
{
// 求每个长度为 k 的窗口的最值，结果按窗口左端点编号。
// minimum 传 true 求最小值，传 false 求最大值。
vector<int> window_extreme(const vector<int>& a, int k, bool minimum)
{
  int n = ssize(a) - 1;
  // b[i] 是第 i 到 i+k-1 项的最值。
  vector<int> b(n - k + 2);
  auto best = [&](int x, int y) { return minimum ? min(x, y) : max(x, y); };

  // 每隔 k 个取一个分界点 i，每个窗口恰好含一个分界点。
  // 最后一个分界点是 n-k+1，向右扫不会越界。
  for (int i = n % k + 1; i < ssize(b); i += k)
  {
    b[i] = a[i];
    // 往左扫，b[j] 先存第 j 到 i 项的最值。
    for (int j = i - 1; j > max(0LL, i - k); --j) b[j] = best(a[j], b[j + 1]);
    // 往右扫，b[i] 暂存第 i 到 j 项的最值，合并出以 j 结尾的窗口。
    for (int j = i + 1; j < i + k; ++j)
    {
      b[i] = best(b[i], a[j]);
      if (j >= k) b[j - k + 1] = best(b[j - k + 1], b[i]);
    }
  }
  return b;
}
} // namespace fast
#endif
