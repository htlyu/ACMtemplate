#ifndef ACM_DATA_STRUCTURE_DOMINANCE_CHAIN_FAST
#define ACM_DATA_STRUCTURE_DOMINANCE_CHAIN_FAST
namespace fast
{
// 选一串点，四个坐标都不下降，求权值和的最大值。
// 每个点依次是 x、y、z、t、权值。
inline optional<int> dominance_chain(vector<array<int, 5>> p)
{
  if (p.empty()) return nullopt;
  // hi 是最大的单点权值，total 是所有正权之和。
  int hi = -inf, total = 0;
  // 权值不是正数的点，从链里去掉只会更好，先全部删掉。
  erase_if(p,
           [&](const auto& a)
           {
             hi = max(hi, a[4]);
             total += max(0LL, a[4]);
             return a[4] <= 0;
           });
  // 没有正权点，又必须选，就选最大的那一个。
  if (p.empty()) return hi;
  // 按 x 排序，x 相同再看 y、z、t。前驱一定排在前面。
  ranges::sort(p);
  int n = p.size();
  // 两个特例：相邻点都接得上，全部点就是一条链；
  // 某一维从头到尾一路变小，任何两点都接不上，只能选一个。
  auto desc = [](auto& a, auto& b) { return a[1] > b[1] || a[2] > b[2] || a[3] > b[3]; };
  if (ranges::adjacent_find(p, desc) == p.end()) return total;
  for (int d : {1, 2, 3})
    if (ranges::adjacent_find(p, [&](auto& a, auto& b) { return a[d] <= b[d]; }) ==
        p.end())
      return hi;
  // 把 z、t 换成名次 1 到 n。数值相同时，排在前面的名次小，
  // 所以之后直接比名次大小即可。循环最后处理 y，id 就是 y 序。
  // 用 32 位存，省内存也更快。
  vector<int32_t> id(n);
  iota(id.begin(), id.end(), 0);
  for (int d : {3, 2, 1})
  {
    ranges::sort(id, {}, [&](int i) { return pair{p[i][d], i}; });
    if (d != 1)
      for (int j = 0; j < n; j++) p[id[j]][d] = j + 1;
  }
  // 前 n 格是 y 序，后面的 2n 格给递归当草稿纸。
  id.resize(3 * n);
  // dp[i] 是以点 i 结尾的最大权值和。
  // bit 是树状数组，存 t 名次在某一段内的最大 dp。
  vector<int> dp(n), bit(n + 1);
  // 算出下标 [l, r) 内的 dp。a 里是这些点，按 y 从小到大排。
  auto solve = [&](auto&& self, int l, int r, int32_t* a) -> void
  {
    int k = r - l, m = (l + r) / 2;
    // 前面的点都已转移完，这时才加上自己的权值。
    if (k == 1)
    {
      dp[l] += p[l][4];
      return;
    }
    // 按 y 序把点拆成左右两半，分别放进草稿区。
    auto right = a + k, left = right + (r - m);
    partition_copy(a, a + k, left, right, [&](int x) { return x < m; });
    // 若右半的点在 y 序中全排在左半之前，左半就帮不上右半。
    // 这时 a[r-m] 正好是左半的第一个点，也就是 left[0]。
    // 左递归会改写 left，所以要先判断。
    bool can = left[0] != a[r - m];
    self(self, l, m, left);
    // 用左半的 dp 更新右半。a 里有 k 个点，按 y 排好。
    // zl、zr 是这些点 z 名次的范围，b 是可以随便写的草稿数组。
    auto cross = [&](auto&& rec, int32_t* a, int32_t* b, int k, int zl, int zr) -> void
    {
      // 点很少时，直接两两比较更快。
      if (k <= 44)
      {
        for (int i = 0; i < k; i++)
          if (a[i] >= m)
          {
            int x = a[i];
            for (int j = 0; j < i; j++)
            {
              int u = a[j];
              if (u < m && dp[u] > dp[x] && p[u][2] < p[x][2] && p[u][3] < p[x][3])
                dp[x] = dp[u];
            }
          }
        return;
      }
      // 按 z 名次分成小、大两组。小组的左半点写入树状数组，
      // 大组的右半点查询 t 更小的最大 dp。写入时若格子里
      // 已经不小于 dp[x]，后面的格子也一样，可以提前停。
      int mid = (zl + zr) / 2, u = 0, v = 0;
      for (int i = 0; i < k; i++)
      {
        int x = a[i], t = p[x][3];
        if (p[x][2] <= mid)
        {
          a[u++] = x;
          if (x < m)
            for (; t <= n && bit[t] < dp[x]; t += t & -t) bit[t] = dp[x];
        }
        else
        {
          b[v++] = x;
          if (x >= m)
            for (; t; t -= t & -t) dp[x] = max(dp[x], bit[t]);
        }
      }
      // 只清掉刚才写过的格子，不必重置整个数组。
      for (int i = 0; i < u; i++)
        if (a[i] < m)
          for (int t = p[a[i]][3]; t <= n && bit[t]; t += t & -t) bit[t] = 0;
      // 两组各自继续分。a 和 b 没用到的尾部，正好互相当草稿。
      rec(rec, a, b + v, u, zl, mid);
      rec(rec, b, a + u, v, mid + 1, zr);
    };
    if (can) cross(cross, a, left, k, 1, n);
    self(self, m, r, right);
  };
  solve(solve, 0, n, id.data());
  return ranges::max(dp);
}
} // namespace fast
#endif
