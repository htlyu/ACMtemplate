#ifndef ACM_STRING_SAIS
#define ACM_STRING_SAIS
// 后缀排序的主体。s 的每个值在 0 到 sigma-1 之间，递归时也用它。
vector<int> sais_order(const auto& s, int sigma)
{
  int n = s.size();
  if (!n) return {};
  // sa 是答案。start[c] 是首字符为 c 的那一段（桶）在 sa 里的起点，
  // start[c+1] 就是这一段的终点。key 存关键位置。
  vector<int> sa(n), start(sigma + 1), key;
  // type[i] 为 0：后缀 i 比后缀 i+1 大（大型）。非 0：比它小（小型）。
  // 为 2：小型，且左边相邻的是大型，叫关键位置。
  vector<char> type(n);
  key.reserve(n / 2);
  // 从右往左定类型，key 里的关键位置因此从大到小排。
  for (int i = n - 2; i >= 0; --i)
  {
    type[i] = s[i] == s[i + 1] ? type[i + 1] : s[i] < s[i + 1];
    if (!type[i] && type[i + 1])
    {
      type[i + 1] = 2;
      key.push_back(i + 1);
    }
  }
  for (int x : s) ++start[x + 1];
  partial_sum(start.begin(), start.end(), start.begin());
  // 由关键位置的先后，推出全部后缀的先后。
  // 扫到 0 就跳过：它要么是空位，要么是没有左邻的后缀 0。
  auto induce = [&]
  {
    // 先把关键位置从各桶的末尾往前放。
    auto p = start;
    for (int x : views::reverse(key)) sa[--p[s[x] + 1]] = x;
    // 从左往右扫到 x，若 x-1 是大型，就从它的桶头往后放。
    // 最后一个字符是大型，又没有右邻，所以最先放。
    p = start;
    sa[p[s[n - 1]]++] = n - 1;
    for (int x : sa)
      if (x && !type[x - 1]) sa[p[s[x - 1]]++] = x - 1;
    // 从右往左扫到 x，若 x-1 是小型，就从它的桶尾往前放。
    // 这会盖掉开头放的关键位置，换成推出来的次序。
    p = start;
    for (int x : views::reverse(sa))
      if (x && type[x - 1]) sa[--p[s[x - 1] + 1]] = x - 1;
  };
  induce();
  // 按刚推出的次序重新收集关键位置。
  int m = 0;
  for (int x : sa)
    if (type[x] == 2) key[m++] = x;
  // 次序和放进去时一样，再推一遍也不会变，直接返回。
  if (ranges::is_sorted(key, {}, [&](int x) { return pair{s[x], -x}; })) return sa;
  // 比较两个关键位置到各自下一个关键位置为止的片段是否相同。
  auto same = [&](int a, int b)
  {
    if (s[a] != s[b]) return false;
    while (++a < n && ++b < n && s[a] == s[b] && type[a] == type[b])
      if (type[a] == 2) return true;
    return false;
  };
  // 给片段按大小编号，相同的同号。编号借 sa 存放，k 是编号种数。
  int k = 0;
  for (int i = 0; i < m; ++i)
  {
    if (!i || !same(key[i - 1], key[i])) ++k;
    sa[key[i]] = k - 1;
  }
  // 有重号时片段分不出先后，把编号串成新串，递归排序。
  if (k < m)
  {
    for (int i = 1, j = 0; i < n; ++i)
      if (type[i] == 2)
      {
        // key 收编号，sa 前部改存对应的原位置。
        key[j] = sa[i];
        sa[j++] = i;
      }
    key = sais_order(key, k);
    // 短串里的下标换回原位置。
    for (int& x : key) x = sa[x];
  }
  // key 已是正确次序，清空 sa 后再推一遍。
  fill(sa.begin(), sa.end(), 0);
  induce();
  return sa;
}

// 对外入口：返回字节串的后缀排序，下标从 0 开始。
vector<int> sais(string_view s)
{
  return sais_order(span((const unsigned char*)s.data(), s.size()), 256);
}
#endif

#ifndef ACM_STRING_KASAI
#define ACM_STRING_KASAI
// 由后缀数组求名次 rank 和相邻两名的最长公共前缀长度。
vector<int> kasai(const auto& s, vector<int>& rank, vector<int> sa)
{
  // sa 必须与 s 同长。这样字符串字面量的末尾零也不会被算入。
  int n = sa.size();
  rank.resize(n);
  for (int i = 0; i < n; ++i) rank[sa[i]] = i;
  if (n) sa[0] = 0;
  // h 是后缀 i 与它后一名的公共前缀长度。i 右移一位时最多少 1。
  for (int i = 0, h = 0; i < n; ++i)
  {
    int r = rank[i] + 1;
    if (r == n) continue;
    // 后一名字典序更大，不会先到结尾，只需检查 i 这边。
    while (i + h < n && s[i + h] == s[sa[r] + h]) ++h;
    // sa[r] 只在这里用到，之后不再需要，可以直接改存答案。
    sa[r] = h;
    if (h) --h;
  }
  return sa;
}
#endif

#ifndef ACM_DATA_STRUCTURE_BLOCK_RMQ
#define ACM_DATA_STRUCTURE_BLOCK_RMQ
// 省内存的区间最小值查询，数组不能修改。
struct BlockRmq
{
  vector<int> a;
  // mask[r] 的第 j 位为 1，表示右端点是 r 时，
  // 位置 r-j 还可能是答案。
  // 必须用无符号 32 位，左移时太旧的位置才会自动被挤掉。
  vector<uint32_t> mask;
  // st[k][x] 是从第 x 块起、连续 2^k 块的最小值，块从 0 数。
  vector<vector<int>> st;

  BlockRmq(vector<int> v) : a(move(v)), mask(a.size()), st(1)
  {
    uint32_t s = 0;
    for (int i = 1; i < ssize(a); ++i)
    {
      // i 前进一格，旧位置都左移一位，超出 32 位的被挤掉。
      s <<= 1;
      // 最低位的 1 是最近留下的位置。它不比 a[i] 小，就扔掉。
      while (s && a[i - countr_zero(s)] >= a[i]) s &= s - 1;
      s |= 1;
      mask[i] = s;
      // 凑满 32 个数，记下这一块的最小值。
      if (i % 32 == 0) st[0].push_back(inside(i - 31, i));
    }
    // 对各块的最小值建稀疏表。
    int n = st[0].size();
    for (int d = 1, k = 1; 2 * d <= n; d *= 2, ++k)
    {
      auto& t = st.emplace_back(n - 2 * d + 1);
      auto& p = st[k - 1];
      for (int i = 0; i < ssize(t); ++i) t[i] = min(p[i], p[i + d]);
    }
  }

  // 长度不超过 32 的区间：左移挤掉 l 之前的位置，
  // 剩下的最高位就是最早留下的位置，那里的数最小。
  int inside(int l, int r) const { return a[l + countl_zero(mask[r] << (31 - r + l))]; }
  int query(int l, int r) const
  {
    if (r - l < 32) return inside(l, r);
    // 两端各查 32 个，中间剩下的完整块是第 x 到 y-1 块。
    int x = (l - 1) / 32 + 1, y = (r - 1) / 32;
    int ans = min(inside(l, l + 31), inside(r - 31, r));
    if (x >= y) return ans;
    int k = bit_width((u64)(y - x)) - 1;
    return min({ans, st[k][x], st[k][y - (1LL << k)]});
  }
};
#endif

#ifndef ACM_STRING_RUNS
#define ACM_STRING_RUNS
// 求所有 run，每个返回 {p, l, r}：s[l..r) 的最小周期是 p。
vector<array<int, 3>> string_runs(string_view s)
{
  int n = s.size();
  // rank[i] 是后缀 i 的名次，to[i] 是右边第一个比它小的后缀。
  // 右边没有更小的，to[i] 就是 n。
  vector<int> rank, to(n);
  BlockRmq h(kasai(s, rank, sais(s)));
  vector<array<int, 3>> res;
  // flip 为 1 是第二遍，把大小反过来，to[i] 变成右边第一个比它大的后缀。
  for (int flip : {0, 1})
    for (int i = n - 1; i >= 0; --i)
    {
      int j = i + 1;
      while (j < n && (rank[j] < rank[i]) == flip) j = to[j];
      to[i] = j;
      if (j == n) continue;
      // 猜周期是 p，从 i 和 j 同时向左，最多能多配上 d 个字符。
      // 配满 p 个就停，这个 run 会由更靠左的 i 找到。
      int p = j - i, d = 0;
      while (d < p && d < i && s[i - d - 1] == s[j - d - 1]) ++d;
      if (d == p) continue;
      // e 是同时向右能配上的字符数，查相邻公共前缀的最小值。
      int x = rank[i], y = rank[j];
      int e = h.query(min(x, y) + 1, max(x, y));
      // 总长 d+p+e 至少是 2p 才算 run。
      if (d + e >= p) res.push_back({p, i - d, j + e});
    }
  return res;
}
#endif
