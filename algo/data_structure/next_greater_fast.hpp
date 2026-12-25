#ifndef ACM_DATA_STRUCTURE_NEXT_GREATER_FAST
#define ACM_DATA_STRUCTURE_NEXT_GREATER_FAST
namespace fast
{
// 对每个位置，求右边第一个严格更大的数的下标，没有记 0。
vector<int> next_greater(const vector<int>& a)
{
  vector<int> p(a.size());
  for (int i = ssize(a) - 2; i > 0; --i)
  {
    // 从右往左算，右边的答案都已知。
    // a[j] 不够大时，j 到 p[j] 之间的也不够大，直接跳到 p[j]。
    int j = i + 1;
    while (j && a[j] <= a[i]) j = p[j];
    p[i] = j;
  }
  return p;
}

// 对每个 i，求以 a[i] 为最大值的最长一段 {l, r}。
// 左边遇到大于等于它的数停，右边遇到大于它的数停。
vector<array<int, 2>> dominate_range(const vector<int>& a)
{
  int n = ssize(a) - 1;
  vector<array<int, 2>> ans(a.size());
  for (int i = 1; i <= n; ++i)
  {
    // a[j] 比 a[i] 小：j 向右只能伸到 i-1。
    // j 那一段也都比 a[i] 小，跳到它左边再看。
    int j = i - 1;
    while (j && a[j] < a[i])
    {
      ans[j][1] = i - 1;
      j = ans[j][0] - 1;
    }
    // 右端先当成能伸到末尾，以后被跳过时再改小。
    ans[i] = {j + 1, n};
  }
  return ans;
}
} // namespace fast
#endif
