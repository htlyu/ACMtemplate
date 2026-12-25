#ifndef ACM_MISC_MERGE_INTERVALS
#define ACM_MISC_MERGE_INTERVALS
// 把相交的闭区间合并，返回从左到右、互不相交的区间。
inline vector<pair<int, int>> merge_intervals(vector<pair<int, int>> a)
{
  ranges::sort(a);
  vector<pair<int, int>> b;
  for (auto [l, r] : a)
  {
    // 左端从小到大，所以只可能和最后一个结果相交。
    // 换题改这里：[1,2] 和 [3,4] 也要合并，就在小于等于号右边加 1。
    if (!b.empty() && l <= b.back().second) b.back().second = max(b.back().second, r);
    else b.push_back({l, r});
  }
  return b;
}
#endif
