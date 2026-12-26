#ifndef ACM_MISC_KTH_SMALLEST
#define ACM_MISC_KTH_SMALLEST
// 快速选择：求 a[l..r] 里第 k 小的数，会打乱这一段的顺序。
inline optional<int> kth_smallest(vector<int>& a, int l, int r, int k)
{
  if (k < 1 || k > r - l + 1) return nullopt;
  // 第 k 小在 l+k-1，标准库的右端点不包含在区间内。
  auto pos = a.begin() + l + k - 1;
  nth_element(a.begin() + l, pos, a.begin() + r + 1);
  return *pos;
}
#endif
