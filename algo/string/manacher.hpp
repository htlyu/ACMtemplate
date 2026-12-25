#ifndef ACM_STRING_MANACHER
#define ACM_STRING_MANACHER
// 求每个中心的最长回文，之后能立刻判断任意一段是否回文。
struct Manacher
{
  // len[l+r] 是中心与 [l,r) 相同的最长回文长度。
  vector<int> len;
  explicit Manacher(string_view s)
  {
    // 在字符之间和首尾都插 #，例如 aba 变成 #a#b#a#。
    int n = s.size(), m = 2 * n + 1;
    string t(m, '#');
    for (int i = 0; i < n; ++i) t[2 * i + 1] = s[i];
    len.resize(m);
    // mid 是伸得最远的回文的中心，r 是它最右边的下标。
    for (int i = 0, mid = 0, r = 0; i < m; ++i)
    {
      // i 在这个回文内就抄对称位置的答案，但最多信到右端 r。
      int k = i < r ? min(len[2 * mid - i], r - i) : 0;
      // k 是向两边各伸出几格，正好等于原串里回文的长度。
      while (i - k > 0 && i + k + 1 < m && t[i - k - 1] == t[i + k + 1]) ++k;
      len[i] = k;
      // 这个回文伸得更远，换成它。
      if (i + k > r)
      {
        mid = i;
        r = i + k;
      }
    }
  }
  bool palindrome(int l, int r) const { return len[l + r] >= r - l; }
};
#endif
