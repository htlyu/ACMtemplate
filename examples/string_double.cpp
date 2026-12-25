// 读 n 和小写字符串，输出由两个相同的非空偶回文串拼成的最长子串长度。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 最长双倍回文 PP 的长度，P 是长度为偶数的非空回文串。
inline int longest_double_palindrome(string_view s)
{
  // best 是目前最长的 P 的长度，也就是 PP 的一半。
  int n = s.size(), best = 0;
  // a[i] 是半径：以 s[i-1] 和 s[i] 之间为中心，向两边最多扩几位。
  vector<int> a(n);
  // r 是已找到的回文到达的最右边界，mid 是那个回文的中心。
  // 中心 i 最多扩 n-i 位，超不过 best 就不用再找。
  for (int i = 1, mid = 0, r = 0; i + best < n; ++i)
  {
    // i 在边界内时，抄对称位置的半径，但不能超出边界。
    int k = i < r ? min(a[2 * mid - i], r - i) : 0;
    while (i > k && i + k < n && s[i - k - 1] == s[i + k])
    {
      ++k;
      // 当前长 2k，左半中心在 i-k/2。左半也是回文就得到一个 PP。
      if (k % 2 == 0 && a[i - k / 2] >= k / 2) best = max(best, k);
    }
    a[i] = k;
    if (i + k > r)
    {
      mid = i;
      r = i + k;
    }
  }
  return 2 * best;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  string s;
  cin >> n >> s;
  cout << longest_double_palindrome(s) << '\n';
}
