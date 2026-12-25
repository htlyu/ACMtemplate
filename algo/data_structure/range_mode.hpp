#ifndef ACM_DATA_STRUCTURE_RANGE_MODE
#define ACM_DATA_STRUCTURE_RANGE_MODE
// 区间众数：查一段里出现最多的值，次数相同取较小的值。
struct RangeMode
{
  // b 是块长。位置 i 在第 (i-1)/b 块，块从 0 编号。
  int n, b;
  // value[c] 是编号 c 的原值，值越小编号越小。
  // 编号 c 的出现位置从左到右放在 p 的下标 st[c] 到 st[c+1]-1。
  vector<int> value, st;
  // a[i] 是位置 i 上的值的编号，id[i] 是位置 i 在 p 里的下标。
  // 用 32 位存，省内存也更快。
  vector<int32_t> a, p, id;
  // 第 s 到 t 块合起来，众数编号是 mode[s][t]，出现 num[s][t] 次。
  vector<vector<int>> mode, num;
  RangeMode(const vector<int>& v)
      : n(v.size() - 1), b(sqrt(n) + 1), a(n + 1), p(n), id(n + 1)
  {
    // 离散化，顺便得到每种值的出现位置。
    iota(p.begin(), p.end(), 1);
    stable_sort(p.begin(), p.end(), [&](int i, int j) { return v[i] < v[j]; });
    for (int k = 0; k < n; ++k)
    {
      int i = p[k];
      if (value.empty() || value.back() != v[i])
      {
        value.push_back(v[i]);
        st.push_back(k);
      }
      a[i] = value.size() - 1;
      id[i] = k;
    }
    st.push_back(n);
    // 从每个块首往右数次数，每走完一块就记一次答案。
    int m = (n + b - 1) / b;
    mode.assign(m, vector<int>(m));
    num = mode;
    for (int s = 0; s < m; ++s)
    {
      // f[x] 是值 x 出现的次数，也用 32 位存，更快。
      vector<int32_t> f(value.size());
      int ans = 0, cnt = 0;
      for (int t = s; t < m; ++t)
      {
        for (int i = t * b + 1; i <= min(n, (t + 1) * b); ++i)
        {
          int x = a[i], y = ++f[x];
          // 换题改这里：打平时谁赢。查询里的 x < ans 要一起改。
          if (y > cnt || (y == cnt && x < ans)) ans = x, cnt = y;
        }
        mode[s][t] = ans;
        num[s][t] = cnt;
      }
    }
  }
  int query(int l, int r) const
  {
    int s = (l - 1) / b, t = (r - 1) / b, ans = a[l], cnt = 0;
    // 先拿中间整块的众数当答案，没有整块就从 0 次开始。
    if (s + 1 < t) ans = mode[s + 1][t - 1], cnt = num[s + 1][t - 1];
    // 左边散块：从 i 往右跳，看值 x 够不够 cnt+1 次。
    // x 比 ans 小时次数打平也换，所以少跳一个。
    for (int i = l; i <= min(r, (s + 1) * b); ++i)
    {
      int x = a[i], k = id[i], end = st[x + 1];
      auto ok = [&](int j) { return j < end && p[j] <= r; };
      if (!ok(k + cnt - (x < ans))) continue;
      ans = x;
      while (ok(k + cnt)) ++cnt;
    }
    // 右边散块：同样的事，改成从 i 往左跳。
    if (s < t)
      for (int i = r; i > t * b; --i)
      {
        int x = a[i], k = id[i], begin = st[x];
        auto ok = [&](int j) { return j >= begin && p[j] >= l; };
        if (!ok(k - cnt + (x < ans))) continue;
        ans = x;
        while (ok(k - cnt)) ++cnt;
      }
    // 换题改这里：ans 是众数编号，cnt 是它的次数。
    return value[ans];
  }
};
#endif
