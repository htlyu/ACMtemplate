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
