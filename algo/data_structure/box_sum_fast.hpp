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

#ifndef ACM_DATA_STRUCTURE_BOX_SUM_FAST
#define ACM_DATA_STRUCTURE_BOX_SUM_FAST
namespace fast
{
// 离线求多个长方体内的点权和，边界上的点也算。
inline vector<int> box_sum(const vector<array<int, 4>>& p, const vector<array<int, 6>>& q)
{
  int n = p.size(), m = q.size();
  // 点的 z 是槽号，询问边界的 z 是它下方有几个槽。x 存横向次序。
  // 下标依次是询问下界、点、询问上界。用 32 位存，省内存也更快。
  vector<int32_t> z(n + 2 * m), x(n + 2 * m);
  // t 是横向次序，各不相同。k 为负表示点，编号是 ~k，
  // 也就是 -k-1，这时 l 是它的 z 槽号。
  // k 非负是询问编号，答案要加上前缀 r、减去前缀 l。
  // 用 32 位存，省内存也更快。
  struct Event
  {
    int32_t t, k, l, r;
  };
  vector<Event> a;
  a.reserve(n + 4 * m);
  // h 是 z 的槽数，t 是下一个空闲的横向次序。
  int h = 0, t = 0;
  bool prev = false;
  // 先扫 z 分槽：中间没有询问边界隔开的一串点，共用一个槽。
  // 再扫 x 定次序：询问边界要造两个事件，占两个次序，点占一个。
  // 最后扫 y，按从小到大的顺序造事件。
  scan_axes(p, q, {2, 0, 1},
            [&](int d, int i, bool point)
            {
              int j = i + m;
              if (d == 2)
              {
                h += point && !prev;
                z[j] = h;
                prev = point;
              }
              else if (d == 0)
              {
                x[j] = t;
                t += 2 - point;
              }
              else if (point) a.push_back({x[j], (int32_t)~i, z[j], 0});
              else
              {
                // k 是询问号，它的下界存在位置 k，上界存在位置 up。
                int32_t k = i < 0 ? j : i - n, up = n + m + k, l = z[k], r = z[up];
                // x 和 y 都取上界或都取下界时为加，一上一下时为减。
                // 要减时交换 l 和 r。
                if (i >= n) swap(l, r);
                a.push_back({x[k] + (i >= n), k, l, r});
                a.push_back({x[up] + (i >= n), k, r, l});
              }
            });
  vector<Event> b(a.size());
  vector<int> bit(h + 1), ans(m);
  // a 的 [l, r) 段按 y 有序，t 恰好也是 l 到 r-1。b 是临时数组。
  // 计算段内的点对段内询问的贡献，要求点的 y 更早且 t 更小。
  auto cdq = [&](auto&& self, int l, int r, auto& a, auto& b) -> void
  {
    // 段很短时直接两两比较，比继续递归快。
    if (r - l <= 20)
    {
      for (int i = l; i < r; ++i)
        if (a[i].k >= 0)
        {
          auto [t, k, lo, hi] = a[i];
          for (int j = l; j < i; ++j)
            if (a[j].k < 0 && a[j].t < t)
            {
              int s = a[j].l, w = p[~a[j].k][3];
              ans[k] += w * ((s <= hi) - (s <= lo));
            }
        }
      return;
    }
    // 按 t 分成左右两半，各自保持 y 的先后。
    // 左半的点加入树状数组，右半的询问从中查和。
    int mid = (l + r) / 2, u = l, v = mid;
    for (int i = l; i < r; ++i)
    {
      // 询问用到槽 lo 和 hi。点只用 lo，它就是点的槽号。
      auto [t, k, lo, hi] = a[i];
      if (t < mid)
      {
        b[u++] = a[i];
        if (k < 0)
        {
          int w = p[~k][3];
          for (; lo <= h; lo += lo & -lo) bit[lo] += w;
        }
      }
      else
      {
        b[v++] = a[i];
        if (k >= 0)
        {
          for (; lo; lo -= lo & -lo) ans[k] -= bit[lo];
          for (; hi; hi -= hi & -hi) ans[k] += bit[hi];
        }
      }
    }
    // 只清空用过的格子。沿点的更新路线走，遇到 0 就停。
    // 再往上若还有非零的格子，会由另一个点的路线清掉。
    for (int i = l; i < mid; ++i)
      if (b[i].k < 0)
        for (int s = b[i].l; s <= h && bit[s]; s += s & -s) bit[s] = 0;
    // 两半内部的贡献交给递归，a 和 b 交换角色。
    self(self, l, mid, b, a);
    self(self, mid, r, b, a);
  };
  cdq(cdq, 0, a.size(), a, b);
  return ans;
}
} // namespace fast
#endif
