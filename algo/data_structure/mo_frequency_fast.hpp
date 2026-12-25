#ifndef ACM_DATA_STRUCTURE_MO_FREQUENCY_FAST
#define ACM_DATA_STRUCTURE_MO_FREQUENCY_FAST
namespace fast
{
// 求每个询问区间里，出现最多的值出现了几次。
inline vector<int> mode_frequency(vector<int> a, const vector<pair<int, int>>& q)
{
  if (q.empty()) return {};
  // 全数组出现超过 b 次的叫高频值，其余叫低频值，分开算。
  int n = ssize(a) - 1, m = q.size(), b = 4 * sqrt(m);

  vector<int> ans(m);
  // p 存按值归类的位置，cnt 先存每种值的次数，at 见下文。
  // l 和 r 先当询问链的表头，用完后改存别的。
  // 用 32 位存，省内存也更快。
  vector<int32_t> p(n), at(b + 17), cnt(n + 1), l(n + 1, -1), r(n + 1, -1);
  auto [x, y] = ranges::minmax(a | views::drop(1));
  // 把值换成 0 到 n 的编号。跨度大就排序，否则减去最小值。
  if (y - x > n)
  {
    iota(p.begin(), p.end(), 1);
    ranges::sort(p, {}, [&](int i) { return a[i]; });
    int last = 0, c = 0;
    for (int i : p)
    {
      c += a[i] != last;
      last = exchange(a[i], c);
      ++cnt[c];
    }
  }
  else
    for (int i = 1; i <= n; ++i)
    {
      a[i] -= x;
      ++cnt[a[i]];
    }
  // 询问先按左端点挂链，ans 暂存同一条链的下一问。
  for (int i = 0; i < m; ++i) ans[i] = exchange(l[q[i].first - 1], i);

  // 左端点从小到大，把询问改挂到右端点。总插在最前面，
  // 所以同一右端点的询问，左端点从大到小。
  // h 是值不超过 i 的数一共有几个。
  int h = 0;
  for (int i = 0; i <= n; ++i)
  {
    for (int j = l[i]; j >= 0;)
    {
      int next = ans[j];
      ans[j] = exchange(r[q[j].second], j);
      j = next;
    }
    // 有询问从 i+1 开始，也要记住边界 i，用 -2 标记。
    if (l[i] >= 0 && r[i] < 0) r[i] = -2;
    // l 和 cnt 改存值 i 那一段末尾的后一格，高频值的 cnt 取负。
    l[i] = h += cnt[i];
    cnt[i] = cnt[i] > b ? -h : h;
  }
  // 右端点 i 逐个右移，每段从后往前填，最近的位置在最前。
  // at[k]（k ≥ 2）：各低频值倒数第 k 次出现的位置里，最靠右的。
  // r 的前 len 项存询问用到的边界，边界 0 总是先放进去。
  int len = 1;
  r[0] = 0;
  for (int i = 1; i <= n; ++i)
  {
    int c = a[i], t = --l[c], z = 1;
    p[t] = i;
    for (int j = 1; j + t < cnt[c]; ++j) at[j + 1] = max(at[j + 1], p[t + j]);
    // at[k] 不小于左端点，就说明有低频值出现了 k 次。
    // 区间非空，z 从 1 起。左端点越来越小，z 只增不减。
    // 先 16 个一跳，再逐个走。
    for (int j = r[i]; j >= 0; j = exchange(ans[j], z))
    {
      while (at[z + 16] >= q[j].first) z += 16;
      while (at[z + 1] >= q[j].first) ++z;
    }
    // r 的前面已经读完，拿来存边界位置。
    if (r[i] != -1) r[len++] = i;
  }
  // 逐个算高频值，边界 t 从大到小。a[t] 改存段首加上它在 t 之后的出现次数，
  // 所以 a[x-1] - a[y] 就是它在 [x, y] 里的次数。
  for (int c = 0; c <= n; ++c)
    if (cnt[c] < 0)
    {
      int i = l[c];
      for (int t : r | views::take(len) | views::reverse)
      {
        while (i < -cnt[c] && p[i] > t) ++i;
        a[t] = i;
      }
      for (int j = 0; j < m; ++j)
      {
        auto [x, y] = q[j];
        ans[j] = max(ans[j], a[x - 1] - a[y]);
      }
    }
  return ans;
}
} // namespace fast
#endif
