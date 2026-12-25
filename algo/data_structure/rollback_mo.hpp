#ifndef ACM_DATA_STRUCTURE_ROLLBACK_MO
#define ACM_DATA_STRUCTURE_ROLLBACK_MO
// 回滚莫队：只会加入、不会直接删除时用。
// add(i, cur) 加入位置 i 并返回新答案，undo(i) 撤销最近一次加入。
inline auto rollback_mo(int n, const vector<pair<int, int>>& q, auto init, auto add,
                        auto undo)
{
  // m 是询问数，b 是块长，约 n/√m。m 加一是防止没有询问时除以 0。
  int m = q.size(), b = n / sqrt(m + 1) + 1;
  // block[k] 装左端在第 k 块的询问，每项是右端和询问号。
  vector<vector<pair<int, int>>> block(n / b + 1);
  for (int i = 0; i < m; ++i) block[q[i].first / b].emplace_back(q[i].second, i);
  vector<decltype(init)> ans(m);
  // mid 是当前块的最后一个位置。
  int mid = -1;
  for (auto& v : block)
  {
    // 块内按右端排序。
    ranges::sort(v);
    mid += b;
    int r = mid;
    // best 是块右边 [mid+1, r] 的答案，同块内 r 只增不减。
    auto best = init;
    for (auto [y, i] : v)
    {
      while (r < y) best = add(++r, best);
      // 左边这截 [x, ed] 临时加入，从右往左加，记下答案。
      int x = q[i].first, ed = min(y, mid);
      auto cur = best;
      for (int j = ed; j >= x; --j) cur = add(j, cur);
      ans[i] = cur;
      // 后加的先撤，所以从左往右撤。
      for (int j = x; j <= ed; ++j) undo(j);
    }
    // 这一块做完，把右边的也撤干净。
    while (r > mid) undo(r--);
  }
  return ans;
}
#endif
