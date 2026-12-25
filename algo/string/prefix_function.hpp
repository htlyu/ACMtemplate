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
