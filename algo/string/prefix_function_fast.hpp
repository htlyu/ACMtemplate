#ifndef ACM_STRING_PREFIX_FUNCTION_FAST
#define ACM_STRING_PREFIX_FUNCTION_FAST
namespace fast
{
// p[i]：前 i+1 个字符中，相同的开头与结尾最长多长（不算整段）。
vector<int> prefix_function(string_view s)
{
  vector<int> p(s.size());
  // i 是正在求的位置，j 是目前已经对上的开头长度。
  // find 找不到时返回 size_t 的最大值，循环就此结束。
  for (size_t i = 1, j = 0; i < s.size();)
  {
    // 下一个字符接不上，就换成更短的候选长度再试。
    while (j && s[i] != s[j]) j = p[j - 1];
    // 接上就记录。否则跳到下一个等于 s[0] 的字符，途中答案全是 0。
    if (s[i] == s[j])
    {
      ++j;
      p[i] = j;
      ++i;
    }
    else i = s.find(s[0], i + 1);
  }
  return p;
}
} // namespace fast
#endif
