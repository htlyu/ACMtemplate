#ifndef ACM_STRING_LYNDON
#define ACM_STRING_LYNDON
// 返回数组 p：前缀 s[0..j] 的最小后缀从 p[j] 开始。
vector<int> lyndon_min_suffix(string_view s)
{
  int n = s.size();
  vector<int> p(n);
  for (int i = 0; i < n;)
  {
    // i 之前已经切好。从 i 起总是若干个相同的块，加半截块。
    // 块长是 j-k，k 是 j 往前一个块长的位置。
    int j = i + 1, k = i;
    p[i] = i;
    for (; j < n; ++j)
    {
      // 转成无符号，才能正确比较负的 char。
      unsigned char a = s[j], b = s[k];
      if (a < b) break;
      // 相同：照搬 k 的答案，右移一个块长。
      // 更大：从 i 到 j 合成一整块，它自己就是最小后缀。
      if (a == b)
      {
        p[j] = p[k] + j - k;
        ++k;
      }
      else p[j] = k = i;
    }
    // 切下所有完整的块，剩下的半截下一轮重新扫。
    while (i <= k) i += j - k;
  }
  return p;
}

// Lyndon 分解：从左到右返回每一段的起点。
vector<int> lyndon_factors(string_view s)
{
  auto p = lyndon_min_suffix(s);
  vector<int> res;
  // 整串的最小后缀就是最后一段。去掉它，再看剩下的前缀。
  for (int i = s.size(); i; i = p[i - 1]) res.push_back(p[i - 1]);
  ranges::reverse(res);
  return res;
}
#endif
