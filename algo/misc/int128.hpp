#ifndef ACM_MISC_INT128
#define ACM_MISC_INT128
// 把 128 位整数变成十进制字符串，负数也可以。
inline string to_decimal(i128 x)
{
  const int b = 1e18;
  // 从 s 的末尾往前填，s[p] 是已填部分的第一个字符。
  char s[60];
  int p = 60;
  // long long 还装不下，就切下最低 18 位。余数可能是负数，取绝对值。
  // 加 b 能保住前导零，开头多出来的 1 落在 s[p-1]，不会用到。
  while (x != (int)x)
  {
    to_chars(s + p - 19, s + p, b + abs((int)(x % b)));
    x /= b;
    p -= 18;
  }
  // 最高段连同负号写在 s 的开头，再把填好的部分搬来接在后面。
  char* end = to_chars(s, s + 20, (int)x).ptr;
  return string(s, copy(s + p, s + 60, end));
}
#endif
