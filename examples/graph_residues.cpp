// 读 n l r 和 n 个非负整数。统计 [l,r] 中能写成这些数的非负整数组合的数。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

// 给若干面值，每种可用任意多次，统计区间内能凑出多少个数。
struct ResiduePaths
{
  // q 是最小的正面值，g 是所有面值的最大公约数。
  int q = 0, g = 0;
  // 余数是 i*g 的数里，能凑出的最小值是 level[i]*q + i*g。
  vector<int> level;
  explicit ResiduePaths(const vector<int>& a)
  {
    for (int x : a)
      if (x)
      {
        if (!q || x < q) q = x;
        g = gcd(g, x);
      }
    if (!q) return;
    // 能凑出的数都是 g 的倍数，所以除以 q 只有 m 种余数。
    int m = q / g, d = m;
    level.assign(m, inf);
    level[0] = 0;
    for (int x : a)
    {
      // 加一个 x：余数编号前进 r，商增加 w，编号绕回开头时商再加 1。
      int r = x % q / g, w = x / q;
      // 已能用不超过 x 的代价凑出同样余数，这个面值没用。
      if (level[r] <= w) continue;
      // 不断加 r 会把余数分成 k 个环，每个环长 m/k。
      int k = gcd(m, r);
      // 只有编号是 d 倍数的环里，才有已经能凑出的余数。
      d = gcd(d, r);
      for (int i = 0; i < k; i += d)
      {
        // 从 i 出发绕环走，left 是第一圈还剩几步。
        int u = i, left = m / k;
        for (;;)
        {
          // t 是走到下一个编号时的商，u 随后改成那个编号。
          int t = level[u] + w;
          u += r;
          if (u >= m) u -= m, ++t;
          // 走满一圈后还要继续，直到某一步不能变小为止。
          if (--left <= 0 && level[u] <= t) break;
          level[u] = min(level[u], t);
        }
      }
    }
  }
  // 余数恰为 i 的可凑数中的最小值，凑不出返回 inf。
  int minimum(int i) const { return i % g ? inf : level[i / g] * q + i; }
  // 统计 l 到 r 中能凑出的数，l 是负数时从 0 算起。
  int count(int l, int r) const
  {
    l = max(0LL, l);
    if (l > r) return 0;
    // 面值全是 0，只能凑出 0。
    if (!q) return l == 0;
    // a、b 是 l、r 除以 q 的商。
    int a = l / q, b = r / q, ans = 0;
    // 编号小于 p 的余数比 l 的余数小，商要从 a+1 开始。
    // 编号不超过 s 的余数，商可以取到 b。
    int p = (l % q + g - 1) / g, s = r % q / g;
    for (int i = 0; i < ssize(level); ++i)
    {
      // 这个余数可取的商是 lo 到 hi-1。
      int lo = max(level[i], a + (i < p)), hi = b + (i <= s);
      if (lo < hi) ans += hi - lo;
    }
    return ans;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, l, r;
  cin >> n >> l >> r;
  vector<int> a(n);
  for (int& x : a) cin >> x;
  cout << ResiduePaths(a).count(l, r) << '\n';
}
