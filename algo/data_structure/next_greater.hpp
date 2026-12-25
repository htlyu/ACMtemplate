#ifndef ACM_DATA_STRUCTURE_NEXT_GREATER
#define ACM_DATA_STRUCTURE_NEXT_GREATER
// 单调栈：对每个位置，求右边第一个严格更大的数的下标，没有记 0。
vector<int> next_greater(const vector<int>& a)
{
  // stk[1..top] 存下标，越靠近栈顶，位置越靠左，数越小。
  // stk[0] 一直是 0，栈空时正好当作没有答案。
  vector<int> p(a.size()), stk(a.size());
  int top = 0;
  for (int i = ssize(a) - 1; i > 0; --i)
  {
    // 换题改这里：不够大的数被 a[i] 挡住，以后也用不上，弹掉。
    while (top && a[stk[top]] <= a[i]) --top;
    p[i] = stk[top];
    stk[++top] = i;
  }
  return p;
}

// 对每个 i，求以 a[i] 为最大值的最长一段 {l, r}。
// 左边遇到大于等于它的数停，右边遇到大于它的数停。
// 相等的数不会重复算：一个子数组只归给其中最左边的最大值。
vector<array<int, 2>> dominate_range(const vector<int>& a)
{
  int n = ssize(a) - 1, top = 0;
  vector<array<int, 2>> ans(a.size());
  vector<int> stk(a.size());
  for (int i = 1; i <= n; ++i)
  {
    // 换题改这里：以 a[i] 为最小值就改成大于号。
    // 栈顶被 a[i] 弹掉，说明它向右只能伸到 i-1。
    while (top && a[stk[top]] < a[i])
    {
      ans[stk[top]][1] = i - 1;
      --top;
    }
    // 右端先当成能伸到末尾，以后被弹掉时再改小。
    ans[i] = {stk[top] + 1, n};
    stk[++top] = i;
  }
  return ans;
}
#endif
