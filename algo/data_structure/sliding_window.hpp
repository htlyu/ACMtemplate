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
