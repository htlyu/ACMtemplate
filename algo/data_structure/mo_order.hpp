#ifndef ACM_DATA_STRUCTURE_MO_ORDER
#define ACM_DATA_STRUCTURE_MO_ORDER
// 给莫队的询问排处理顺序，key(i) 是第 i 问的左端和右端。
// 返回块长、每块的第一问 head、每问的下一问 next，-1 为没有。
inline auto mo_order(int n, int m, auto key, bool roll = false)
{
  // b 是块长，约 n/√m。m 加一是防止没有询问时除以 0。
  int b = n / sqrt(m + 1) + 1;
  // block[k] 装左端在第 k 块的询问，每项是右端和询问号。
  vector<vector<pair<int, int>>> block(n / b + 1);
  for (int i = 0; i < m; ++i)
  {
    auto [x, y] = key(i);
    int k = x / b;
    // 奇数块的右端取负，变成从大到小，右指针就能一去一回。
    // 回滚莫队的右端只能从小到大，不取负。
    block[k].emplace_back(!roll && k % 2 ? -y : y, i);
  }
  vector<int> head(n / b + 1, -1), next(m);
  for (int k = 0; k <= n / b; ++k)
  {
    ranges::sort(block[k]);
    // 每块串成一条链表。每次插在最前面，所以要倒着插。
    for (auto [y, i] : block[k] | views::reverse)
    {
      next[i] = head[k];
      head[k] = i;
    }
  }
  return tuple{b, move(head), move(next)};
}
#endif
