#ifndef ACM_DATA_STRUCTURE_RANGE_MODE_FAST
#define ACM_DATA_STRUCTURE_RANGE_MODE_FAST
namespace fast
{
// 区间众数：查一段里出现最多的值，次数相同取较小的值。
struct RangeMode
{
  // 一段的答案：众数的出现次数，众数最后一次出现的位置。
  // 用 32 位存，省内存也更快。
  using P = pair<int32_t, int32_t>;
  // b 是块长。value[c] 是编号 c 的原值，编号从 0 起，值越小编号越小。
  int b;
  vector<int> value;
  // a[i] 是位置 i 上的值的编号。p 把所有位置按值排好，
  // 同值的从左到右挨在一起。id[i] 是位置 i 在 p 里的下标。
  // 用 32 位存，省内存也更快。
  vector<int32_t> a, p, id;
  // best[s][k] 是第 s 块到第 s+k 块合起来的答案。
  vector<vector<P>> best;
  RangeMode(const vector<int>& v) : b(sqrt(v.size()) + 1), a(v.size()), id(v.size())
  {
    int n = ssize(v) - 1;
    for (int i = 1; i <= n; ++i) p.push_back(i);
    stable_sort(p.begin(), p.end(), [&](int i, int j) { return v[i] < v[j]; });
    for (int i = 0; i < ssize(p); ++i)
    {
      int j = p[i];
      if (value.empty() || value.back() != v[j]) value.push_back(v[j]);
      a[j] = value.size() - 1;
      id[j] = i;
    }
    best.resize(n / b + 1);
    // 从每个块首往右数次数，每走完一块就记一次答案。
    for (int l = 1; l <= n; l += b)
    {
      // f[x] 是值 x 出现的次数，w 是当前众数最后一次出现的位置。
      // 也用 32 位存，更快。
      vector<int32_t> f(value.size());
      int cnt = 0, w = 0, i = l;
      for (int r = l; r <= n; r += b)
      {
        for (; i <= min(n, r + b - 1); ++i)
        {
          int z = ++f[a[i]];
          if (z > cnt || (z == cnt && a[i] < a[w])) cnt = z, w = i;
        }
        best[l / b].emplace_back(cnt, w);
      }
    }
  }
  int query(int l, int r) const
  {
    // 首尾同值，且同值位置恰好有 r-l+1 个，说明整段都是它。
    if (a[l] == a[r] && id[r] - id[l] == r - l) return value[a[l]];
    int s = (l - 1) / b, t = (r - 1) / b;
    // 向外补成整块。那里的众数若每次出现都在询问内，就是答案。
    auto [z, j] = best[s][t - s];
    if (j <= r && p[id[j] - z + 1] >= l) return value[a[j]];
    // 否则从里面整块的众数出发。没有整块就先拿 a[l] 当答案。
    auto [cnt, w] = s + 1 < t ? best[s + 1][t - s - 2] : P{1, l};
    int ans = a[w];
    // 从 i 朝 d 方向跳 cnt 个同值位置，仍在区间内就能刷新答案。
    // 值更小时次数打平也算赢，所以少跳一个。
    // k 为负时转成 u64 会变得极大，比一次就能挡住两头越界，更快。
    auto check = [&](int i, int d)
    {
      int x = a[i], k = id[i] + d * (cnt - (x < ans));
      while ((u64)k < p.size() && a[p[k]] == x && l <= p[k] && p[k] <= r)
      {
        // x 比 ans 小时，第一步只是打平，次数不加。
        cnt += x >= ans;
        ans = x;
        k += d;
      }
    };
    // 左边散块往右跳，右边散块往左跳。
    for (int i = l; i <= min(r, (s + 1) * b); ++i) check(i, 1);
    if (s < t)
      for (int i = r; i > t * b; --i) check(i, -1);
    return value[ans];
  }
};
} // namespace fast
#endif
