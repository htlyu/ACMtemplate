#ifndef ACM_DATA_STRUCTURE_RADIX_SORT
#define ACM_DATA_STRUCTURE_RADIX_SORT
// 基数排序：按第一项升序排 a，第一项相同的保持原顺序。
inline void radix_sort(vector<pair<int, int>>& a, vector<pair<int, int>>& b)
{
  // diff 的某一位为 1，说明这一位上各个键不全相同。
  u64 diff = 0;
  for (auto [x, i] : a) diff |= x ^ a.front().first;
  b.resize(a.size());
  // 从低位起每趟排 11 位，全相同就跳过。shift 是已经排过的位数。
  for (int shift = 0; diff; shift += 11, diff >>= 11)
  {
    if (!(diff & 2047)) continue;
    int cnt[2048]{};
    // 翻转符号位，让负数排在正数前面，再取出当前 11 位，即桶号。
    auto key = [&](int x) { return ((x ^ (1ULL << 63)) >> shift) & 2047; };
    for (auto [x, i] : a) ++cnt[key(x)];
    // 求前缀和，cnt[k] 变成 0 到 k 号桶的总数，也就是 k 号桶的末尾。
    partial_sum(cnt, cnt + 2048, cnt);
    // 从后往前放，桶也从末尾往前填，相等的元素才不会颠倒。
    for (auto p : views::reverse(a)) b[--cnt[key(p.first)]] = p;
    a.swap(b);
  }
}
#endif

#ifndef ACM_DP_TOP_K_PENALTY_FAST
#define ACM_DP_TOP_K_PENALTY_FAST
namespace fast
{
// 每件物品是 (a, b)。选 k 件的得分是 a 的和减去其中最大的 b。
// 对每个 k 求最高得分，存在 ans[k]。
inline vector<int> top_k_penalty(vector<pair<int, int>> a)
{
  int n = a.size();
  // 按 pair 的第一项从小到大排序。
  auto sort_key = [&]
  {
    vector<pair<int, int>> buf;
    radix_sort(a, buf);
  };
  if (!ranges::is_sorted(a, greater<>(), &pair<int, int>::first))
  {
    sort_key();
    ranges::reverse(a);
  }
  vector<int> ans;
  // a 从大到小时 b 恰好从小到大，直接取前 k 件就是最优。
  if (ranges::is_sorted(a, {}, &pair<int, int>::second))
  {
    ans.resize(n + 1);
    int s = 0;
    for (int i = 1; i <= n; i++)
    {
      s += a[i - 1].first;
      ans[i] = s - a[i - 1].second;
    }
    return ans;
  }
  // 名次是按 a 从大到小的排名，t[i] 是第 i 名的 a。
  // bit 每 64 个名次压成一个整数，某位为 1 表示这一名还在。
  // prev、next 只连接不为 0 的整数，找邻居时可跳过空的。
  int z = n / 64 + 2;
  vector<int> t(n + 1), prev(z), next(z);
  vector<u64> bit(z, ~0ULL);
  for (int i = 1; i < z; i++) prev[i] = i - 1, next[i - 1] = i;
  // right 找 p 之后第一个还在的名次，left 找 p 之前的，都不含 p。
  // 第 0 名和超过 n 的位始终为 1，防止找出界。
  auto right = [&](int p)
  {
    int i = p / 64;
    u64 w = bit[i] & (~1ULL << (p % 64));
    if (!w) i = next[i], w = bit[i];
    return i * 64 + countr_zero(w);
  };
  auto left = [&](int p)
  {
    int i = p / 64;
    u64 w = bit[i] & ((1ULL << (p % 64)) - 1);
    if (!w) i = prev[i], w = bit[i];
    return i * 64 + 63 - countl_zero(w);
  };
  // 把 a 改存 (b, 名次)，再按 b 从小到大排。
  for (int i = 1; i <= n; ++i)
  {
    t[i] = a[i - 1].first;
    a[i - 1] = {a[i - 1].second, i};
  }
  sort_key();
  ans.resize(n + 1);
  // len：现在留下 b 最小的前 len 件，其余的已在 bit 里删掉。
  int len = n;
  // 求选 l 到 r 件的答案，已知最优的 len 在 [lo, hi]。
  // 后三个参数是现成的起点：前 hi 件中最大的 k 个 a 之和为 s，
  // 其中第 k 大的名次为 p。
  auto solve = [&](auto&& self, int l, int r, int lo, int hi, int k, int p, int s) -> void
  {
    if (l > r) return;
    // 把删掉的物品倒着加回来，直到有 hi 件。后删的先加回，
    // 所以断开的整数里记着的左右邻居仍然正确。
    while (len < hi)
    {
      int j = a[len].second, i = j / 64;
      len++;
      if (!bit[i]) next[prev[i]] = prev[next[i]] = i;
      bit[i] |= 1ULL << (j % 64);
    }
    // flat 表示第 lo 到 hi 件的 b 全相同，len 取最长的 hi 就最优。
    // m 是这次先算的件数，best 是目前最优的 len。
    // len 至少要有 m，所以最短只试到 shortest。
    bool flat = a[lo - 1].first == a[hi - 1].first;
    int m = flat ? l : (l + r) / 2, best = hi, shortest = max(lo, m);
    // 一件件增减，把 k 移到 m。
    while (k > m) k--, s -= t[p], p = left(p);
    while (k < m) k++, p = right(p), s += t[p];
    ans[m] = s - a[hi - 1].first;
    if (flat)
    {
      while (k < r) k++, p = right(p), s += t[p], ans[k] = s - a[hi - 1].first;
      return;
    }
    // chosen 是 len 等于 best 时第 m 大的名次。
    // full 和 sum 记下 len 等于 hi 时的名次与和，留给右半用。
    int chosen = p, full = p;
    int sum = s;
    // 从 hi 往短试。越短，s 只减不增，而罚分至少是最短时的罚分，
    // 按这个估计也赢不了就停。分数相同保留较长的。
    while (len > shortest && s - a[shortest - 1].first > ans[m])
    {
      len--;
      int j = a[len].second, i = j / 64;
      bit[i] ^= 1ULL << (j % 64);
      if (!bit[i]) next[prev[i]] = next[i], prev[next[i]] = prev[i];
      // 删掉的是前 m 大之一，就由后一名补上。
      if (j <= p) p = right(p), s += t[p] - t[j];
      int x = s - a[len - 1].first;
      if (x > ans[m]) ans[m] = x, best = len, chosen = p;
    }
    // 较小的 k 只用试 [lo, best]，较大的只用试 [best, hi]。
    self(self, l, m - 1, lo, best, m, chosen, ans[m] + a[best - 1].first);
    self(self, m + 1, r, best, hi, m, full, sum);
  };
  solve(solve, 1, n, 1, n, 0, 0, 0);
  return ans;
}
} // namespace fast
#endif
