#ifndef ACM_DATA_STRUCTURE_SLIDING_WINDOW
#define ACM_DATA_STRUCTURE_SLIDING_WINDOW
// 求每个长度为 k 的窗口的最值，结果按窗口左端点编号。
// minimum 传 true 求最小值，传 false 求最大值。
vector<int> window_extreme(const vector<int>& a, int k, bool minimum)
{
  int n = ssize(a) - 1;
  // b[i] 是第 i 到 i+k-1 项的最值。
  // q[head..tail] 是单调队列，存下标，队头是当前窗口的最值。
  vector<int> b(n - k + 2), q(n + 1);
  int head = 1, tail = 0;
  // 换题改这里：新来的 y 不比 x 差时，x 就没用了。
  auto useless = [&](int x, int y) { return minimum ? x >= y : x <= y; };
  for (int i = 1; i <= n; ++i)
  {
    // 队头滑出窗口就去掉，队尾没用的也去掉，再放入 i。
    if (head <= tail && q[head] <= i - k) ++head;
    while (head <= tail && useless(a[q[tail]], a[i])) --tail;
    q[++tail] = i;
    if (i >= k) b[i - k + 1] = a[q[head]];
  }
  return b;
}
#endif

#ifndef ACM_DATA_STRUCTURE_SLIDING_WINDOW_2D
#define ACM_DATA_STRUCTURE_SLIDING_WINDOW_2D
// 求每个 h 行 w 列窗口的最值，结果按窗口左上角编号。
// minimum 传 true 求最小值，传 false 求最大值。
vector<vector<int>> window_extreme_2d(const vector<vector<int>>& a, int h, int w,
                                      bool minimum)
{
  int n = ssize(a) - 1;
  // 先横着做，b[i][j] 是第 i 行从第 j 列起连续 w 个数的最值。
  vector<vector<int>> b(n + 1);
  for (int i = 1; i <= n; ++i) b[i] = window_extreme(a[i], w, minimum);
  // 把一整行 y 合并进 x。换题改这里：两个数怎样合并。
  auto merge = [&](vector<int>& x, const vector<int>& y)
  {
    for (int j = 1; j < ssize(x); ++j) x[j] = minimum ? min(x[j], y[j]) : max(x[j], y[j]);
  };
  // 每 h 行一块。上一块已算好后缀最值，这一块从上到下算前缀。
  // 以第 i 行为底的跨块窗口，正好是上一块的后缀加上这个前缀。
  for (int l = 1; h > 1 && l <= n; l += h)
  {
    if (l > 1)
    {
      b[0] = b[l];
      for (int i = l; i <= n && i < l + h - 1; ++i)
      {
        if (i > l) merge(b[0], b[i]);
        merge(b[i - h + 1], b[0]);
      }
    }
    // 当前块从下往上算后缀。最后不足 h 行时不会再用到。
    for (int i = l + h - 2; i < n && i >= l; --i) merge(b[i], b[i + 1]);
  }
  b.resize(n - h + 2);
  b[0].assign(b[1].size(), 0);
  return b;
}
#endif
