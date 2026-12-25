#ifndef ACM_MISC_MERGE_INTERVALS_FAST
#define ACM_MISC_MERGE_INTERVALS_FAST
namespace fast
{
// 把相交的闭区间合并，返回从左到右、互不相交的区间。
inline vector<pair<int, int>> merge_intervals(vector<pair<int, int>> a)
{
  // a 的前 k 项当作栈，存已经处理好的区间。
  int k = 0;
  for (auto [l, r] : a)
  {
    // 新区间和栈顶相交就合成一个，再接着和下一个栈顶比。
    while (k && a[k - 1].second >= l && a[k - 1].first <= r)
    {
      auto [x, y] = a[--k];
      l = min(l, x), r = max(r, y);
    }
    a[k++] = {l, r};
  }
  a.resize(k);
  // 留下的区间已升序或降序，就不会再有相交的。
  if (ranges::is_sorted(a)) return a;
  if (ranges::is_sorted(a | views::reverse))
  {
    ranges::reverse(a);
    return a;
  }
  // 顺序是乱的，隔得远的仍可能相交。按左端排序后再做一遍。
  ranges::sort(a, {}, [](auto p) { return p.first; });
  return merge_intervals(move(a));
}
} // namespace fast
#endif
