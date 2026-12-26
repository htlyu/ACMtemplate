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

#ifndef ACM_STRING_SUFFIX_ARRAY
#define ACM_STRING_SUFFIX_ARRAY
// 后缀数组：返回所有非空后缀按字典序排好后的起点。
vector<int> suffix_array(string_view s)
{
  int n = s.size();
  vector<int> sa(n);
  // rk[i] 是后缀 i 的组号，前 k 个字节相同就同组。tmp 是临时数组。
  // pos[c] 是第 c 组下一个要放的位置。
  vector<int> rk(n), tmp(n), pos(max(n, 256LL));
  // 先按首字节做计数排序，转成无符号才能正确处理负的 char。
  for (int i = 0; i < n; ++i)
  {
    rk[i] = (unsigned char)s[i];
    ++pos[rk[i]];
  }
  partial_sum(pos.begin(), pos.begin() + 256, pos.begin());
  // 倒着往前放，放完后 pos 正好停在每组的开头。
  for (int i = 0; i < n; ++i) sa[--pos[rk[i]]] = i;

  // 已按前 k 个字节排好，这一轮排到前 2k 个。
  for (int k = 1; k < n; k *= 2)
  {
    auto put = [&](int x) { tmp[pos[rk[x]]++] = x; };
    // 先放没有后半段的后缀，它们的后半段为空，最小。
    // 再按后半段从小到大放。
    for (int i = n - k; i < n; ++i) put(i);
    for (int x : sa)
      if (x >= k) put(x - k);
    // 顺序没变，说明已经完全排好。
    if (tmp == sa) break;
    // 旧排列用完了，tmp 改存新组号。pos 改存每组的开头。
    sa.swap(tmp);
    int m = 0;
    pos[0] = tmp[sa[0]] = 0;
    for (int i = 1; i < n; ++i)
    {
      // 前后两半都相同才算同组。
      // x + k == n 表示 x 没有后半段，不与后面的同组。
      int x = sa[i - 1], y = sa[i];
      if (rk[x] != rk[y] || x + k == n || rk[x + k] != rk[y + k]) pos[++m] = i;
      tmp[y] = m;
    }
    // 每个后缀单独成组，已经排好。
    if (m + 1 == n) break;
    rk.swap(tmp);
  }
  return sa;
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

#ifndef ACM_STRING_SUFFIX_LCP
#define ACM_STRING_SUFFIX_LCP
// 快速求两个后缀的公共前缀长度，并比较任意两个子串。
struct SuffixLcp
{
  string data;
  // rmq 查相邻公共前缀长度的最小值。
  BlockRmq rmq;
  // rank[i] 是后缀 i 的名次。用 32 位存，省内存也更快。
  vector<uint32_t> rank;
  // r 不用传，只是建立时临时放名次的地方。
  explicit SuffixLcp(string_view s, vector<int> r = {})
      : data(s), rmq(kasai(s, r, suffix_array(s))), rank(r.begin(), r.end())
  {
  }

  // 返回从 i 和 j 开始，最多有多少个字节相同。
  int lcp(int i, int j) const
  {
    int n = rank.size();
    if (i == j) return n - i;
    // 空后缀或首字节不同，不用查表。
    if (i == n || j == n || data[i] != data[j]) return 0;
    // height 记的是与前一名比较的结果，所以从较小名次加 1 开始。
    int x = rank[i], y = rank[j];
    return rmq.query(min(x, y) + 1, max(x, y));
  }

  // 比较子串 [l1,r1) 与 [l2,r2)，小于、等于、大于返回 -1、0、1。
  int compare(int l1, int r1, int l2, int r2) const
  {
    int a = r1 - l1, b = r2 - l2;
    if (min(a, b) && data[l1] != data[l2])
      return (unsigned char)data[l1] < (unsigned char)data[l2] ? -1 : 1;
    // 较短的一个完全匹配时，比长度。否则由后缀名次决定。
    if (lcp(l1, l2) >= min(a, b)) return (a > b) - (a < b);
    return rank[l1] < rank[l2] ? -1 : 1;
  }
};
#endif
