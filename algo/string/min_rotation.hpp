#ifndef ACM_STRING_MIN_ROTATION
#define ACM_STRING_MIN_ROTATION
// 返回最小循环移位的起点，下标从 0 开始。
int min_rotation(string_view s)
{
  // i 是目前最好的起点，j 是挑战者。j 之前除了 i 都已淘汰。
  // k 是两边已经连续相同的字符数。i 比到串尾还没输，它就是答案。
  int n = s.size(), i = 0, j = 1, k = 0;
  while (j < n && i + k < n)
  {
    // j 这边可能越过串尾，减 n 绕回开头。
    int t = j + k;
    unsigned char a = s[i + k], b = s[t < n ? t : t - n];
    if (a == b)
    {
      ++k;
      continue;
    }
    // i 输了，i 到 i+k 都不可能最小。j 之前也已淘汰，取较大者。
    // j 输了同理，跳过 k+1 个。
    if (a > b)
    {
      i = max(i + k + 1, j);
      j = i + 1;
    }
    else j += k + 1;
    k = 0;
  }
  return i;
}
#endif
