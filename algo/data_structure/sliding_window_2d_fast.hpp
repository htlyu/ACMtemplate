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

#ifndef ACM_DATA_STRUCTURE_SLIDING_WINDOW_2D_FAST
#define ACM_DATA_STRUCTURE_SLIDING_WINDOW_2D_FAST
namespace fast
{
// 求每个 h 行 w 列窗口的最值，结果按窗口左上角编号。
// minimum 传 true 求最小值，传 false 求最大值。
vector<vector<int>> window_extreme_2d(const vector<vector<int>>& a, int h, int w,
                                      bool minimum)
{
  // 窗口首行最大是第 last 行，b 只留第 0 到 last 行。
  int n = ssize(a) - 1, last = n - h + 1;
  vector<vector<int>> b(last + 1);
  // 先横着做，每行压成宽为 w 的窗口的最值。
  for (int i = 1; i <= last; ++i) b[i] = window_extreme(a[i], w, minimum);
  // 把第 y 行合并进第 x 行。y 超过 last 时没有存，现算到第 0 行。
  auto join = [&](int x, int y)
  {
    if (y > last)
    {
      b[0] = window_extreme(a[y], w, minimum);
      y = 0;
    }
    for (int j = 1; j < ssize(b[x]); ++j)
    {
      int& u = b[x][j];
      u = minimum ? min(u, b[y][j]) : max(u, b[y][j]);
    }
  };
  // 再竖着做，每隔 h 行取一个分界行 i，最后一个恰好是 last。
  // i 必须从小到大，这样 i 下面的行还没被改过。
  for (int i = n % h + 1; i <= last; i += h)
  {
    // 往上扫，第 j 行变成第 j 到 i 行的最值。
    for (int j = i - 1; j > max(0LL, i - h); --j) join(j, j + 1);
    // 往下扫，第 i 行暂存第 i 到 j 行的最值，再与上半合并。
    for (int j = i + 1; j < i + h; ++j)
    {
      join(i, j);
      if (j >= h && j - h + 1 < i) join(j - h + 1, i);
    }
  }
  // 第 0 行只是暂存用的，清成 0。
  b[0].assign(b[1].size(), 0);
  return b;
}
} // namespace fast
#endif
