#ifndef ACM_DATA_STRUCTURE_RANGE_KNAPSACK
#define ACM_DATA_STRUCTURE_RANGE_KNAPSACK
// 离线回答：只用第 l 到 r 件物品、容量 c 的 01 背包最大价值。
inline vector<int> range_knapsack(const vector<pair<int, int>>& items,
                                  const vector<array<int, 3>>& queries)
{
  int n = ssize(items) - 1;
  vector<int> ans(queries.size());
  struct Group
  {
    int head = -1, lo = inf, hi = 0, W = 1;
  };
  vector<Group> groups(n);
  int space = 0;
  for (int j = 0; j < ssize(queries); ++j)
  {
    auto [l, r, c] = queries[j];
    if (l == r)
    {
      auto [v, w] = items[l];
      ans[j] = v <= c ? max(0LL, w) : 0;
      continue;
    }
    // 在最高不同位切开两个零基下标。转回一基，有 l <= m < r。
    int m = (r - 1) & -bit_floor(u64((l - 1) ^ (r - 1)));
    auto& [head, lo, hi, W] = groups[m];
    ans[j] = exchange(head, j);
    lo = min(lo, l), hi = max(hi, r), W = max(W, c + 1);
    space = max(space, (hi - lo + 2) * W);
  }
  vector<int> f(space);
  for (int m = 1; m < n; ++m)
  {
    auto [head, lo, hi, W] = groups[m];
    if (head < 0) continue;
    // 只保留本组跨度和容量。第 lo-1 行代表空背包。
    auto row = [&](int i) { return f.data() + (i - lo + 1) * W; };
    fill_n(f.begin(), W, 0);
    auto add = [&](int from, int i)
    {
      auto [v, w] = items[i];
      int *a = row(from), *b = row(i);
      copy_n(a, min(v, W), b);
      for (int k = v; k < W; ++k) b[k] = max(a[k], a[k - v] + w);
    };
    for (int i = m; i >= lo; --i) add(i == m ? lo - 1 : i + 1, i);
    for (int i = m + 1; i <= hi; ++i) add(i == m + 1 ? lo - 1 : i - 1, i);
    for (int j = head; j >= 0;)
    {
      auto [l, r, c] = queries[j];
      int *a = row(l), *b = row(r);
      int best = 0;
      for (int k = 0; k <= c; ++k) best = max(best, a[k] + b[c - k]);
      j = exchange(ans[j], best);
    }
  }
  return ans;
}
#endif
