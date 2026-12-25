#ifndef ACM_DP_LONGEST_INCREASING
#define ACM_DP_LONGEST_INCREASING
// 最长上升子序列，从左到右返回选中的下标。a 从 1 开始放数。
// equal 为 true 时允许相邻两个相等，也就是最长不降子序列。
inline vector<int> longest_increasing(const vector<int>& a, bool equal = false)
{
  int n = a.size() - 1;
  // f[k]：长 k + 1 的上升子序列，末尾最小是几。f 从小到大有序。
  // len[i]：以 a[i] 结尾的上升子序列最长多长。
  vector<int> f, len(n + 1);
  for (int i = 1; i <= n; ++i)
  {
    // 找第一个不能接 a[i] 的末尾。允许相等时，改找大于 a[i] 的。
    auto p = lower_bound(f.begin(), f.end(), a[i] + equal);
    len[i] = p - f.begin() + 1;
    if (p == f.end()) f.push_back(a[i]);
    else *p = a[i];
  }
  // 从右往左，依次找长度为 k、k - 1、…、1 的第一个位置。
  vector<int> res(f.size());
  for (int i = n, k = f.size(); k; --i)
    if (len[i] == k) res[--k] = i;
  return res;
}
#endif
