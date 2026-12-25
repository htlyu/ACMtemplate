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
