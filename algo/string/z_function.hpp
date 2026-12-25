#ifndef ACM_STRING_Z_FUNCTION
#define ACM_STRING_Z_FUNCTION
// z[i]：从 s[i] 开始，与 s 自己的开头最多有几个字符相同。
vector<int> z_function(string_view s)
{
  int n = s.size();
  vector<int> z(n);
  if (n) z[0] = n;
  // s[l..r) 是已知与开头相同的区间中，右端最靠后的一段。
  for (int i = 1, l = 0, r = 0; i < n; ++i)
  {
    // i 在区间内时，相当于开头的第 i-l 位，借用那里的答案。
    int k = i < r ? min(r - i, z[i - l]) : 0;
    // 剩下的逐个往后比。
    while (i + k < n && s[i + k] == s[k]) ++k;
    if (i + k > r) l = i, r = i + k;
    z[i] = k;
  }
  return z;
}

// 返回的第 i 项：从 s[i] 开始，与 t 的开头最多有几个字符相同。
vector<int> z_function(string_view s, string_view t)
{
  int n = s.size(), m = t.size();
  // z 是 t 和自己比的结果，ext 是 s 和 t 比的结果。
  auto z = z_function(t);
  vector<int> ext(n);
  // 做法和上面一样，只是 s[l..r) 对上的是 t 的开头。
  for (int i = 0, l = 0, r = 0; i < n; ++i)
  {
    int k = i < r ? min(r - i, z[i - l]) : 0;
    while (k < m && i + k < n && s[i + k] == t[k]) ++k;
    if (i + k > r) l = i, r = i + k;
    ext[i] = k;
  }
  return ext;
}
#endif
