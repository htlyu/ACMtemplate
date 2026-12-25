#ifndef ACM_DP_DIGIT_DP
#define ACM_DP_DIGIT_DP
// 数位 DP：[l, r] 里有几个数满足条件。
// 例题：相邻两位数字至少相差 2，前导零不算数字。
struct DigitDp
{
  // 换题改这一段。B 是进制，L 是 r + 1 最多几位，S 是状态个数。
  // 状态 0 到 9 是上一位的数字，10 是还没写过非零数字。
  static const int B = 10, L = 19, S = 11, start = 10;
  // 在状态 s 后面写数字 d，返回新状态，不允许这样写就返回 -1。
  int step(int s, int d)
  {
    // 前面全是零：再写零还是老样子，写别的才算第一位。
    if (s == start) return d ? d : start;
    return abs(s - d) >= 2 ? d : -1;
  }
  // 写完停在状态 s，这个数算几个，不合格返回 0。
  // 本题的 s 都不小于 0，写得完就合格，所以总是 1。
  int good(int s) { return s >= 0; }

  // f[k][s]：现在是状态 s，后面 k 位随便写，有几种写法合格。
  int f[L][S] = {};
  DigitDp()
  {
    for (int s = 0; s < S; ++s) f[0][s] = good(s);
    for (int k = 1; k < L; ++k)
      for (int s = 0; s < S; ++s) f[k][s] = fill(k, s, B);
  }
  // 状态 s 后面还有 k 位，第一位只能写小于 up 的数字，有几种写法。
  int fill(int k, int s, int up)
  {
    int res = 0;
    for (int d = 0; d < up; ++d)
    {
      int t = step(s, d);
      if (t >= 0) res += f[k - 1][t];
    }
    return res;
  }
  // 0 到 n - 1 里合格的个数。
  int below(int n)
  {
    // a 从低位到高位存 n 的每一位。
    int a[L], m = 0, s = start, res = 0;
    for (; n; n /= B) a[m++] = n % B;
    // 高位照抄 n，在这一位第一次写得更小，后面 m 位就能随便写。
    for (; m && s >= 0; --m)
    {
      res += fill(m, s, a[m - 1]);
      s = step(s, a[m - 1]);
    }
    return res;
  }
  int count(int l, int r) { return below(r + 1) - below(l); }
};
#endif
