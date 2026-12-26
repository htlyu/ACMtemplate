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

#ifndef ACM_STRING_SUFFIX_INFO
#define ACM_STRING_SUFFIX_INFO
// 把后缀数组的三个常用数组放在一起，并求不同子串数。
struct SuffixArray
{
  // sa[i] 是第 i 名的起点，rank 反查名次，名次从 0 开始。
  // height[i] 是第 i 名与前一名的公共前缀长度，它最后算，要声明在最后。
  vector<int> sa, rank, height;
  explicit SuffixArray(string_view s, vector<int> order = {})
      : sa(order.empty() ? suffix_array(s) : move(order)), height(kasai(s, rank, sa))
  {
  }

  int distinct() const
  {
    int n = sa.size();
    // 子串总个数减去重复的个数。
    return n * (n + 1) / 2 - accumulate(height.begin(), height.end(), 0LL);
  }
};
#endif
