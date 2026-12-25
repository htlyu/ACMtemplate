#ifndef ACM_DATA_STRUCTURE_RANKS
#define ACM_DATA_STRUCTURE_RANKS
// 离散化：把很大的数换成 1, 2, 3, … 的名次，保持大小关系。
struct Ranks
{
  // value[k] 是第 k 小的不同值，id[i] 是 a[i] 的名次。
  vector<int> value, id;
  Ranks(const vector<int>& a) : value(a), id(a.size())
  {
    // p 是下标 1 到 n，按 a 的值从小到大排好。第 0 项占位，跳过。
    vector<int> order(a.size());
    iota(order.begin(), order.end(), 0LL);
    auto p = order | views::drop(1);
    ranges::sort(p, {}, [&](int i) { return a[i]; });
    // 从小到大扫，遇到新值名次加一。m 是当前名次。
    int m = 0;
    for (int i : p)
    {
      if (!m || value[m] != a[i]) value[++m] = a[i];
      id[i] = m;
    }
    // 只留下第 0 项和 m 个不同的值。
    value.resize(m + !a.empty());
  }
  int size() const { return ssize(value) - !value.empty(); }
};
#endif

#ifndef ACM_DATA_STRUCTURE_PERSISTENT_KTH
#define ACM_DATA_STRUCTURE_PERSISTENT_KTH
// 数组不变，求区间第 k 小、小于 x 的个数、前 k 大之和。
struct PersistentKth
{
  int n;
  // value[i] 是第 i 小的不同值，i 就叫它的排名。
  vector<int> value;
  // 第 d 层看排名减一的二进制第 d 位，是 1 归大组，是 0 归小组。
  // cnt[d][i] 是这一层前 i 个数里有几个归大组。用 int32_t 省内存。
  vector<vector<int32_t>> cnt;
  // sums[d][i] 是这一层大组前 i 个数的和。
  vector<vector<int>> sums;

  PersistentKth(const vector<int>& a, bool with_sums = false) : n(ssize(a) - 1)
  {
    Ranks t(a);
    // h 是层数，要让 2 的 h 次方不小于不同值的个数。
    int h = countr_zero(bit_ceil((u64)t.size()));
    value = move(t.value);
    cnt.resize(h);
    if (with_sums) sums.resize(h);
    // b 是下一层的排列。大组从左端正着放，小组从右端倒着放。
    vector<int> b(n + 1);
    for (int d = h - 1; d >= 0; --d)
    {
      cnt[d].resize(n + 1);
      int l = 0, r = n;
      for (int i = 1; i <= n; ++i)
      {
        int x = t.id[i];
        bool big = (x - 1) >> d & 1;
        if (big) b[++l] = x;
        else b[r--] = x;
        cnt[d][i] = l;
      }
      // 求和时只会整批拿走大组，所以小组不用存和。
      if (with_sums)
      {
        auto& s = sums[d];
        s.resize(l + 1);
        for (int i = 1; i <= l; ++i) s[i] = s[i - 1] + value[b[i]];
      }
      t.id.swap(b);
    }
  }

  // 返回区间第 k 大的值。给了 sum，就把前 k 大加进去。
  int walk(int l, int r, int k, int* sum = nullptr) const
  {
    int v = 1;
    // l 减一后，当前区间是 l+1 到 r。v 是当前这组的最小排名。
    --l;
    for (int d = ssize(cnt) - 1; d >= 0; --d)
    {
      // a、b 是前 l、前 r 个数里大组的个数。
      // 大组够 k 个就进大组，否则整个大组都拿走，剩下的到小组里找。
      int a = cnt[d][l], b = cnt[d][r];
      if (k <= b - a) v += 1LL << d, l = a, r = b;
      else
      {
        k -= b - a;
        if (sum) *sum += sums[d][b] - sums[d][a];
        // 小组是倒着放的，所以区间的左右端点要对调。
        tie(l, r) = pair{n - r + b, n - l + a};
      }
    }
    // 走到底时只剩同一个值，还要拿 k 个。
    if (sum) *sum += k * value[v];
    return value[v];
  }
  // 区间第 k 小的值。
  int kth(int l, int r, int k) const
  {
    // 第 k 小就是第（长度 + 1 - k）大。
    return walk(l, r, r - l + 2 - k);
  }
  // 区间里小于 x 的个数。
  int count_less(int l, int r, int x) const
  {
    if (x <= value[1]) return 0;
    // ans 是已经数到的个数，v 是当前这组的最小排名。
    int ans = 0, v = 1;
    --l;
    for (int d = ssize(cnt) - 1; d >= 0; --d)
    {
      // u 是大组的最小排名。
      int a = cnt[d][l], b = cnt[d][r], u = v + (1LL << d);
      // 大组里可能有小于 x 的数：小组全都小于 x，整个算上，进大组。
      // 否则整个大组都不要，进小组。
      if (a < b && value[u] < x) ans += (r - l) - (b - a), v = u, l = a, r = b;
      else tie(l, r) = pair{n - r + b, n - l + a};
    }
    // 走到底时剩下的数都相同，而且小于 x。
    return ans + r - l;
  }
  // 区间里最大的 k 个数之和，建立时 with_sums 要传 true。
  int top_sum(int l, int r, int k) const
  {
    int ans = 0;
    if (k) walk(l, r, k, &ans);
    return ans;
  }
};
#endif
