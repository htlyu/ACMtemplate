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

#ifndef ACM_DATA_STRUCTURE_MO_FAST
#define ACM_DATA_STRUCTURE_MO_FAST
namespace fast
{
// 普通莫队：重排询问，让当前区间每次只挪一小段。
// add、del 收到位置，get 收到询问号（从 0 起）。
inline vector<int> mo(int n, const vector<pair<int, int>>& q, auto add, auto del,
                      auto get)
{
  // ans[i] 先存下一问的编号，读出后改存第 i 问的答案，省一个数组。
  auto [b, head, ans] = mo_order(n, ssize(q), [&](int i) { return q[i]; });
  // 当前区间是 [l, r]，l > r 表示空。
  int l = 1, r = 0;
  for (int i : head)
    while (i >= 0)
    {
      auto [x, y] = q[i];
      // 和新区间没有公共部分：全部删空，直接跳过去。
      if (x > r || y < l)
      {
        while (l <= r) del(r--);
        l = x;
        r = x - 1;
      }
      // 先扩后缩，保证不会删掉还没加进来的位置。
      while (l > x) add(--l);
      while (r < y) add(++r);
      while (l < x) del(l++);
      while (r > y) del(r--);
      int next = ans[i];
      ans[i] = get(i);
      i = next;
    }
  return ans;
}
} // namespace fast
#endif
