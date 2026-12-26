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
