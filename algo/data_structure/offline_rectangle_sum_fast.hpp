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

#ifndef ACM_DATA_STRUCTURE_OFFLINE_RECTANGLE_SUM_FAST
#define ACM_DATA_STRUCTURE_OFFLINE_RECTANGLE_SUM_FAST
namespace fast
{
// 先做完所有矩形加，再回答所有矩形求和。
inline vector<int> offline_rectangle_sum(const vector<array<int, 5>>& updates,
                                         const vector<array<int, 4>>& queries)
{
  int m = updates.size(), n = m + queries.size();
  // 矩形编号 1 到 n，先修改后查询。编号 -k 取第 k 个矩形的左（下）端，
  // 编号 k 取右（上）端。d 为 0 取横坐标，为 1 取纵坐标。
  auto at = [&](int i, int d)
  {
    int k = abs(i);
    d += 2 * (i > 0);
    return k <= m ? updates[k - 1][d] : queries[k - m - 1][d];
  };
  vector<pair<int, int>> a, b;
  // 把所有端点按坐标排序。坐标相同时保持编号从小到大，
  // 即查询左端、修改左端、修改右端、查询右端。
  auto sweep = [&](int d) -> auto&
  {
    a.clear();
    a.reserve(2 * n);
    for (int i = -n; i <= n; ++i)
      if (i) a.emplace_back(at(i, d), i);
    // 先都减去最小值，排完再加回来。数变小了，基数排序的趟数就少。
    int lo = inf;
    for (auto [x, i] : a) lo = min(lo, x);
    for (auto& [x, i] : a) x -= lo;
    radix_sort(a, b);
    for (auto& [x, i] : a) x += lo;
    return a;
  };
  // 给纵坐标编槽号（树状数组的下标），h 是槽数。
  // 中间没有查询隔开的修改共用一槽。
  // pos[n+j] 是端点 j 的槽号，对查询来说就是要累加到第几槽。
  vector<int> pos(2 * n + 1);
  int h = 0;
  // last 表示上一个端点是不是修改。
  bool last = false;
  for (auto [y, j] : sweep(1))
  {
    bool add = abs(j) <= m;
    if (add && !last) ++h;
    pos[n + j] = h;
    last = add;
  }
  // 最后一个查询之后的修改不影响任何答案，把这一槽丢掉。
  h -= last;
  // 树状数组，每格存 v、v*x、v*y、v*x*y 四个和，(x,y) 是加 v 的角。
  // 坐标和 v 都到 1e9 时，v*x*y 有 1e27，超过 long long，所以用 i128。
  vector<array<i128, 4>> bit(h + 1);
  // 单个前缀和也可能超过 long long，四个加减完才装得下。
  vector<i128> ans(queries.size());
  // 从左到右扫横坐标：遇到修改就加入两个角，遇到查询就求前缀和。
  for (auto [x, i] : sweep(0))
  {
    int k = abs(i);
    // 前缀和相减，所以左端要减 1。
    int X = x - (i < 0);
    // 这条竖边有下、上两个角，j 是角的纵坐标所用的编号。
    for (int j : {-k, k})
    {
      int t = pos[n + j];
      int Y = at(j, 1) - (j < 0);
      if (k <= m)
      {
        i128 v = updates[k - 1][4];
        // 左下、右上两个角为正，另外两个角为负。
        if (i != j) v = -v;
        for (; t <= h; t += t & -t)
        {
          auto& [s, sx, sy, sxy] = bit[t];
          s += v;
          sx += v * X;
          sy += v * Y;
          sxy += v * X * Y;
        }
      }
      else
      {
        int q = k - m - 1;
        array<i128, 4> total{};
        for (; t; t -= t & -t)
          for (int w = 0; w < 4; w++) total[w] += bit[t][w];
        auto [s, sx, sy, sxy] = total;
        // 把每个 v*(X-x)*(Y-y) 展开后求和，得到 (X,Y) 的前缀和。
        i128 z = (s * X - sx) * Y - sy * X + sxy;
        ans[q] += i == j ? z : -z;
      }
    }
  }
  return vector<int>(ans.begin(), ans.end());
}
} // namespace fast
#endif
