#ifndef ACM_DATA_STRUCTURE_MO_ORDER_FAST
#define ACM_DATA_STRUCTURE_MO_ORDER_FAST
namespace fast
{
// 给莫队的询问排处理顺序，不用比较排序。
// 返回块长、每块的第一问 head、每问的下一问 next，-1 为没有。
inline auto mo_order(int n, int m, auto key, bool roll = false)
{
  // 左端每 b 个位置一块。右端每 2 的 h 次方个一桶，回滚时一个一桶。
  int b = n / sqrt(m + 1) + 1, h = roll ? 0 : bit_width((u64)n / (m + 1));
  // end[j] 是第 j 桶的第一问，next 先用来串同一桶的询问。
  vector<int> end((n >> h) + 1, -1), head(n / b + 1, -1), next(m);
  for (int i = 0; i < m; ++i)
  {
    auto [x, y] = key(i);
    // 先按右端装桶。奇数块把右端翻转，相邻两块就能一去一回。
    int j = !roll && x / b % 2 ? n - y : y;
    next[i] = exchange(end[j >> h], i);
  }
  // 再从大桶到小桶取出，插到所属左块的最前面，小桶就排在前。
  for (int i : views::reverse(end))
    while (i >= 0)
    {
      // j 是同一桶的下一问。next[i] 从现在起改记同一块的下一问。
      int j = next[i], k = key(i).first / b;
      next[i] = exchange(head[k], i);
      i = j;
    }
  return tuple{b, move(head), move(next)};
}
} // namespace fast
#endif

#ifndef ACM_DATA_STRUCTURE_ROLLBACK_MO_FAST
#define ACM_DATA_STRUCTURE_ROLLBACK_MO_FAST
namespace fast
{
// 回滚莫队：只会加入、不会直接删除时用。
// add(i, cur) 加入位置 i 并返回新答案，undo(i) 撤销最近一次加入。
inline auto rollback_mo(int n, const vector<pair<int, int>>& q, auto init, auto add,
                        auto undo)
{
  vector<decltype(init)> ans(q.size());
  // 最后传 true，让每块的右端严格从小到大。
  auto [b, head, next] = mo_order(n, ssize(q), [&](int i) { return q[i]; }, true);
  // mid 是当前左块的最后一个位置。
  int mid = -1;
  for (int p : head)
  {
    mid += b;
    int r = mid;
    // best 是块右边 [mid+1, r] 的答案，同块内 r 只增不减。
    auto best = init;
    for (int i = p; i >= 0; i = next[i])
    {
      auto [x, y] = q[i];
      while (r < y) best = add(++r, best);
      // 左边这截临时加入，从右往左加，记下答案。
      auto cur = best;
      for (int j = min(y, mid); j >= x; --j) cur = add(j, cur);
      ans[i] = cur;
      // 后加的先撤，所以从左往右撤。
      for (int j = x; j <= min(y, mid); ++j) undo(j);
    }
    // 这一块做完，把右边的也撤干净。
    while (r > mid) undo(r--);
  }
  return ans;
}
} // namespace fast
#endif
