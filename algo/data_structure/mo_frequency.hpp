#ifndef ACM_DATA_STRUCTURE_MO_FREQUENCY
#define ACM_DATA_STRUCTURE_MO_FREQUENCY
// 求每个询问区间里，出现最多的值出现了几次。
inline vector<int> mode_frequency(vector<int> a, const vector<pair<int, int>>& q)
{
  if (q.empty()) return {};
  // 全数组出现超过 b 次的叫高频值，其余叫低频值，分开算。
  int n = ssize(a) - 1, m = q.size(), b = 4 * sqrt(m);

  // 离散化：把值换成 1 到 k 的编号，v[c] 是编号 c 的原值。
  auto v = a;
  sort(v.begin() + 1, v.end());
  v.erase(unique(v.begin() + 1, v.end()), v.end());
  int k = ssize(v) - 1;
  vector<int> cnt(k + 1), ed(k + 1);
  for (int i = 1; i <= n; ++i)
  {
    a[i] = lower_bound(v.begin() + 1, v.end(), a[i]) - v.begin();
    ++cnt[a[i]];
  }

  // 值 c 出现的位置放在 p[st[c]] 到 p[ed[c]-1]，从后往前填，
  // 所以段里第一个就是最近一次出现的位置。
  for (int c = 1; c <= k; ++c) ed[c] = ed[c - 1] + cnt[c];
  auto st = ed;
  // at[j]：各低频值倒数第 j 次出现的位置里，最靠右的。
  // p 和 at 用 32 位存，省内存也更快。
  vector<int32_t> p(n), at(b + 2);

  // 询问按右端点挂成链表。
  vector<int> ans(m), head(n + 1, -1), nxt(m);
  for (int i = 0; i < m; ++i)
  {
    int r = q[i].second;
    nxt[i] = head[r];
    head[r] = i;
  }
  // 低频值：右端点 r 从左往右走，加入 a[r] 后回答挂在 r 上的询问。
  for (int r = 1; r <= n; ++r)
  {
    int c = a[r];
    p[--st[c]] = r;
    if (cnt[c] <= b)
      for (int j = 1, x = st[c]; x < ed[c]; ++j, ++x) at[j] = max(at[j], p[x]);
    // at 从大到小，二分出满足 at[j] ≥ l 的最大 j，就是答案。
    // 换题改这里：ans[i] 不为 0 时，v[a[at[ans[i]]]] 就是那个值。
    for (int i = head[r]; i >= 0; i = nxt[i])
    {
      auto it = upper_bound(at.begin() + 1, at.end(), q[i].first, greater<>());
      ans[i] = it - at.begin() - 1;
    }
  }

  // 高频值：逐个做前缀和，只算询问用到的边界 l-1 和 r。
  vector<char> need(n + 1);
  for (auto [l, r] : q) need[l - 1] = need[r] = 1;
  vector<int> t, sum(n + 1);
  for (int i = 0; i <= n; ++i)
    if (need[i]) t.push_back(i);
  for (int c = 1; c <= k; ++c)
  {
    if (cnt[c] <= b) continue;
    // sum[i]：c 在前 i 项里出现几次。段尾是最早的位置，倒着读。
    int x = ed[c];
    for (int i : t)
    {
      while (x > st[c] && p[x - 1] <= i) --x;
      sum[i] = ed[c] - x;
    }
    for (int i = 0; i < m; ++i)
    {
      auto [l, r] = q[i];
      ans[i] = max(ans[i], sum[r] - sum[l - 1]);
    }
  }
  return ans;
}
#endif
