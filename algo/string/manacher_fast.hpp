#ifndef ACM_STRING_MANACHER_FAST
#define ACM_STRING_MANACHER_FAST
namespace fast
{
// 求每个中心的最长回文，之后能立刻判断任意一段是否回文。
struct Manacher
{
  // len[l+r] 是中心与 [l,r) 相同的最长回文长度。
  vector<int> len;
  explicit Manacher(string_view s) : len(2 * s.size() + 1)
  {
    // 坐标都放大到两倍：中心为 i、长度为 k 的回文，左端是 i-k，
    // 右端是 i+k。mid 是伸得最远的回文的中心，r 是它的右端。
    int m = 2 * s.size();
    for (int i = 1, mid = 0, r = 0; i < m; ++i)
    {
      // i 在这个回文内就抄对称位置的长度，但最多信到右端 r。
      // 否则从头算：i 是奇数时中心是一个字符，长度从 1 开始。
      int k = i < r ? min(len[2 * mid - i], r - i) : i % 2;
      // 两边紧挨着的字符相同，长度就加 2。
      while (k < i && i + k < m && s[(i - k) / 2 - 1] == s[(i + k) / 2]) k += 2;
      len[i] = k;
      if (i + k > r)
      {
        mid = i;
        r = i + k;
      }
    }
  }
  bool palindrome(int l, int r) const { return len[l + r] >= r - l; }
};
} // namespace fast
#endif
