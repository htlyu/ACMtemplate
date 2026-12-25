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

#ifndef ACM_STRING_KMP_FAST
#define ACM_STRING_KMP_FAST
namespace fast
{
// 返回模式串 t 在文本 s 中出现的所有起点，可以重叠。
vector<int> kmp(string_view s, string_view t)
{
  if (t.size() > s.size()) return {};
  auto p = prefix_function(t);
  vector<int> ans;
  // i 是当前试的起点，j 是从这里起已经对上的字符数。
  // find 找不到时返回 size_t 的最大值，循环就此结束。
  for (size_t i = 0, j = 0; i <= s.size() - t.size();)
  {
    while (j < t.size() && s[i + j] == t[j]) ++j;
    // 全部对上，记录起点。
    if (j == t.size()) ans.push_back(i);
    // 一个都没对上时，直接找下一个与 t 首字符相同的位置。
    if (j)
    {
      // 对上的 j 个字符中，结尾 k 个与 t 的开头相同，可以留下。
      // 所以起点右移 j-k，这 k 个字符不用重新比较。
      size_t k = p[j - 1];
      i += j - k;
      j = k;
    }
    else i = t.empty() ? i + 1 : s.find(t[0], i + 1);
  }
  return ans;
}
} // namespace fast
#endif
