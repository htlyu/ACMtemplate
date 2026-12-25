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

#ifndef ACM_DATA_STRUCTURE_STRICT_DOMINANCE
#define ACM_DATA_STRUCTURE_STRICT_DOMINANCE
// 一个点的答案行：它在每一维都严格大于哪些点。
struct DominanceRow
{
  // w 每一位代表一个点，rank[j] 是点 j 对应第几位。
  // 末尾全是 0 的部分可能没存，读到那里就是 false。
  vector<u64> w;
  shared_ptr<vector<int>> rank;
  bool operator[](int j) const
  {
    int k = (*rank)[j];
    return k / 64 < ssize(w) && (w[k / 64] >> (k % 64) & 1);
  }
};
// a[i][d] 是点 i 第 d 维的值，返回每个点的答案行。
// full 为真时，第 j 位就是点 j，每行都存完整长度。
// full 为假是省空间模式，位按第 1 维重新编号，行也更短。
inline vector<DominanceRow> strict_dominance(const vector<vector<int>>& a,
                                             bool full = false)
{
  int n = ssize(a) - 1;
  auto rank = make_shared<vector<int>>(n + 1);
  vector<DominanceRow> ans(n + 1, {{}, rank});
  auto& id = *rank;
  // end[i]：点 i 的行只需考虑编号到 end[i] 的位。
  vector<int> end(n + 1, n);
  // first 是开始建行的维。省空间模式下，第 1 维只用来排名次，
  // 到第 2 维才建行。full 为真或只有一维时，从第 1 维建。
  int first = 1 + (!full && n && ssize(a[1]) > 2);
  vector<pair<int, int>> p(n), tmp;
  for (int d = 1; n && d < ssize(a[1]); ++d)
  {
    // 按第 d 维从小到大排好所有点。
    for (int i = 1; i <= n; ++i) p[i - 1] = {a[i][d], i};
    radix_sort(p, tmp);
    // live 表示还有没有非空的行。seen 是这一维已经扫过的点。
    // j 是 seen 里的点数，t 是下一个新编号，lo 是 seen 里最小的位编号。
    bool live = false;
    vector<u64> seen(n / 64 + 1);
    int j = 0, t = 1, lo = n + 1;
    for (auto [v, i] : p)
    {
      // 只把数值严格小于 v 的点放进 seen，数值相同的先等着。
      while (p[j].first < v)
      {
        int h = id[p[j].second];
        lo = min(lo, h);
        seen[h / 64] |= 1ULL << (h % 64);
        ++j;
      }
      auto& w = ans[i].w;
      // 省空间模式：按第 1 维从小到大重新编号，从 1 开始。
      // 已放进 seen 的 j 个点，编号恰好是 1 到 j。
      if (d == 1)
      {
        id[i] = full ? i : t++;
        if (!full) end[i] = j;
        if (d < first) continue;
      }
      if (d == first)
      {
        // 第一次建行，只抄 seen 的前 k 位。一个点都没有就留空。
        int k = end[i];
        if (k >= lo)
        {
          w.assign(seen.begin(), seen.begin() + k / 64 + 1);
          // 最后一个字里，清掉第 k 位以后的部分。
          w.back() &= ~0ULL >> (63 - k % 64);
        }
      }
      else
      {
        // 后面每一维取交集：两边都是 1 才留下，一次处理 64 位。
        for (int k = 0; k < ssize(w); ++k) w[k] &= seen[k];
        while (!w.empty() && !w.back()) w.pop_back();
      }
      live |= !w.empty();
    }
    // 所有行都空了，或第 1 维全都相等，后面的维不用再看。
    if (!live && (d >= first || !j)) break;
  }
  if (full)
    for (auto& row : ans) row.w.resize(n / 64 + 1);
  return ans;
}
#endif
