#ifndef ACM_STRING_PREFIX_FUNCTION
#define ACM_STRING_PREFIX_FUNCTION
// p[i]：前 i+1 个字符中，相同的开头与结尾最长多长（不算整段）。
vector<int> prefix_function(string_view s)
{
  int n = s.size();
  vector<int> p(n);
  // j 是目前已经对上的开头长度，进入循环时等于 p[i-1]。
  for (int i = 1, j = 0; i < n; ++i)
  {
    // 下一个字符接不上，就换成更短的候选长度再试。
    while (j && s[i] != s[j]) j = p[j - 1];
    if (s[i] == s[j]) ++j;
    p[i] = j;
  }
  return p;
}
#endif

#ifndef ACM_STRING_KMP
#define ACM_STRING_KMP
// 返回模式串 t 在文本 s 中出现的所有起点，可以重叠。
vector<int> kmp(string_view s, string_view t)
{
  int n = s.size(), m = t.size();
  vector<int> ans;
  // 空模式在 0 到 n 每个位置都算出现。
  if (!m)
  {
    ans.resize(n + 1);
    iota(ans.begin(), ans.end(), 0);
    return ans;
  }
  auto p = prefix_function(t);
  // j 是以 s[i] 结尾的这一段，已经和 t 的开头对上几个字符。
  for (int i = 0, j = 0; i < n; ++i)
  {
    // 接不上就留下更短的一段再试，i 不用后退。
    while (j && s[i] != t[j]) j = p[j - 1];
    if (s[i] == t[j]) ++j;
    if (j == m)
    {
      // 换题改这里：找到一次出现，起点是 i-m+1。
      ans.push_back(i - m + 1);
      // 留下能重叠的部分。不许重叠时改成 j = 0。
      j = p[j - 1];
    }
  }
  return ans;
}
#endif
