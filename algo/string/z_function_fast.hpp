#ifndef ACM_STRING_Z_FUNCTION_FAST
#define ACM_STRING_Z_FUNCTION_FAST
namespace fast
{
// z[i]：从 s[i] 开始，与模式串 p 的开头最多有几个字符相同。
vector<int> z_function(string_view s, string_view p)
{
  int n = s.size(), m = p.size();
  vector<int> z(n);
  if (p.empty()) return z;
  // b 是目前匹配最长的起点，s 从 b 起可当作模式串开头的副本。
  // s[l..r) 是一段已知与模式串开头相同的区间。
  for (int i = 0, b = 0, l = 0, r = 0; i < n; ++i)
  {
    if (s[i] != p[0]) continue;
    // 从 i 起和模式串开头，都至少连着 k 个首字符。
    int k = 1;
    while (k < min(m, n - i) && s[i + k] == p[0] && p[k] == p[0]) ++k;
    // 文本里连着的更多时，靠前的起点都恰好匹配 k 个。
    for (; i + k < n && s[i + k] == p[0]; ++i) z[i] = k;
    // i 对应副本里的 b+i-l，借用那里的答案，再继续往后比。
    int j = i + k < r ? min(r - i, z[b + i - l]) : k;
    // s 和 p 是同一处内存时，第 0 位不用比就知道全相同。
    if (!i && s.data() == p.data()) j = min(m, n);
    while (j < m && i + j < n && s[i + j] == p[j]) ++j;
    // 刷新最长纪录就换副本并清空区间，否则只更新区间。
    if (j > z[b]) b = i, r = 0;
    else if (i + j > r) l = i, r = i + j;
    z[i] = j;
    // 这一串里剩下的起点，依次匹配 k-1, k-2, ..., 1 个。
    while (--k) z[++i] = k;
  }
  return z;
}

// 不传 p 时和 s 自己比。
vector<int> z_function(string_view s)
{
  return z_function(s, s);
}
} // namespace fast
#endif
