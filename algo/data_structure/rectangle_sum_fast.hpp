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

#ifndef ACM_DATA_STRUCTURE_SCAN_AXES
#define ACM_DATA_STRUCTURE_SCAN_AXES
// 逐个坐标轴，把点和询问的上下界混在一起，从小到大访问。
inline void scan_axes(const auto& p, const auto& q, initializer_list<int> dims,
                      auto visit)
{
  int n = ssize(p), m = ssize(q);
  // a 存（坐标，编号），b 是排序用的临时空间。
  vector<pair<int, int>> a(n + 2 * m), b;
  for (int d : dims)
  {
    // 按下界、点、上界的顺序放入。排序不打乱相等的坐标，
    // 所以同坐标时下界在点前，上界在点后，两端都算在区间内。
    for (int i = 0; i < n; i++) a[m + i] = {p[i][d], i};
    for (int i = 0; i < m; i++)
    {
      // 询问的前一半是下界，后一半是上界。
      a[i] = {q[i][d], i - m};
      a[m + n + i] = {q[i][d + q[i].size() / 2], n + i};
    }
    radix_sort(a, b);
    for (auto [x, i] : a) visit(d, i, i >= 0 && i < n);
  }
}
#endif

#ifndef ACM_DATA_STRUCTURE_RECTANGLE_SUM_FAST
#define ACM_DATA_STRUCTURE_RECTANGLE_SUM_FAST
namespace fast
{
// 离线求多个矩形内的点权和，边界上的点也算。
inline vector<int> rectangle_sum(const vector<array<int, 3>>& p,
                                 const vector<array<int, 4>>& q)
{
  int n = p.size(), m = q.size();
  // 点的 rank 是它的横向槽号。询问边界的 rank 是它左边有几个槽。
  // 下标依次是 m 个左边界、n 个点、m 个右边界。
  // 用 32 位存，省内存也更快。
  vector<int32_t> rank(n + 2 * m);
  // bit 是按槽号求前缀和的树状数组。
  vector<int> bit(n + 1), ans(m);
  // 中间没有询问边界隔开的一串点，共用一个槽。h 是槽数。
  int h = 0;
  bool prev = false;
  // 先扫 x，只分配槽号。再扫 y，遇到点就把点权加进树状数组。
  scan_axes(p, q, {0, 1},
            [&](int d, int k, bool point)
            {
              if (d == 0)
              {
                // 是点，而且前一个不是点，才开新槽。
                h += point && !prev;
                rank[k + m] = h;
                prev = point;
              }
              else if (point)
              {
                for (int i = rank[k + m]; i <= h; i += i & -i) bit[i] += p[k][2];
              }
              else
              {
                // 遇到询问边界，j 是询问号，用两次前缀和求横向范围内的和。
                // 上边界加上这个和。下边界要减去，所以交换 l 和 r。
                int j = k < 0 ? k + m : k - n, l = rank[j], r = rank[n + m + j];
                if (k < 0) swap(l, r);
                for (; r; r -= r & -r) ans[j] += bit[r];
                for (; l; l -= l & -l) ans[j] -= bit[l];
              }
            });
  return ans;
}
} // namespace fast
#endif
