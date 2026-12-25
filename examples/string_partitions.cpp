// 读字符串，依次交替取最左、最右字符拼成新串。
// 输出新串划分为若干非空偶回文串的方案数模 1000000007。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 把 s 切成若干段非空偶数长回文，返回切法数对 mod 的余数。
inline int even_palindrome_partitions(string_view s, int mod)
{
  // 每两个字符算一格，共 m 格。
  int n = s.size(), m = n / 2;
  if (n % 2) return 0;
  // a[i] 是以 s[i-1] 和 s[i] 之间为中心，向两边最多能扩几位。
  // 用 32 位存，省内存。
  vector<int32_t> a(n + 1);
  // mid 是伸得最远的回文的中心，r 是它的右端。
  for (int i = 1, mid = 0, r = 0; i < n; ++i)
  {
    // 先抄对称位置的答案，但最多信到 r，再逐位往外扩。
    int k = i < r ? min<int>(a[2 * mid - i], r - i) : 0;
    while (k < i && i + k < n && s[i - k - 1] == s[i + k]) ++k;
    a[i] = k;
    if (i + k > r)
    {
      mid = i;
      r = i + k;
    }
  }
  // 下面的长度都以格计。长度等差的回文后缀分成一组：
  // d 是组内相邻长度的差，len 是下一组最长的长度，0 表示没有，
  // next 表示下一组的信息存在 t[next]。
  struct Group
  {
    int d, len, next;
  };
  vector<Group> t(m + 1);
  // dp[i] 是前 i 格的切法数，sum[l] 是左端在 l 的那组的 dp 和。
  vector<int> dp(m + 1), sum(m + 1);
  dp[0] = 1 % mod;
  auto add = [&](int x, int y) { return x + y >= mod ? x + y - mod : x + y; };
  for (int i = 1, x = 0, y = 0; i <= m; ++i)
  {
    // x、y 是最靠左的两个仍能扩到末尾的中心，对应最长和次长的
    // 偶回文后缀。扩不到的中心以后也用不上，所以只会右移。
    while (x + a[x] < 2 * i) ++x;
    if (x == 2 * i) continue;
    y = max(y, x + 1);
    while (y + a[y] < 2 * i) ++y;
    // p、q 是最长和次长的长度。次长的也出现在 v 格处的末尾。
    int p = 2 * i - x, q = 2 * i - y, d = y - x, v = i - d;
    // 在 v 处找到 q 所在的组。差也是 d 就并入，否则 p 单独成组。
    while (q && t[v].len >= q) v = t[v].next;
    t[i] = q && t[v].d == d ? t[v] : Group{d, q, v};
    // 逐组累加，p 是当前组最长的长度，low 是组内最短的长度。
    for (int u = i; p;)
    {
      auto& g = t[u];
      int low = g.len + g.d;
      int& z = sum[i - p];
      // z 里已有上次同一左端时的和，只需补上组内最短回文的 dp。
      // 若组内只有一个回文，旧值无关，从 0 开始。
      z = add(dp[i - low], p > low ? z : 0);
      dp[i] = add(dp[i], z);
      u = g.next;
      p = g.len;
    }
  }
  return dp[m];
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  string s, t;
  cin >> s;
  for (int i = 0, j = ssize(s) - 1; i <= j; ++i, --j)
  {
    t.push_back(s[i]);
    if (i < j) t.push_back(s[j]);
  }
  cout << even_palindrome_partitions(t, 1000000007) << '\n';
}
