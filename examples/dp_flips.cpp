// 读 n、k 和 k 个按时间排列的可翻面闭区间，两面各煎 n 单位时间。
// 输出 Full 与最少翻面数。无法均分时间时输出 Hungry。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 总时长 2n，只能在 windows 里翻面，求两面各受热 n 的最少翻面数。
inline optional<int> min_flips(int n, const vector<pair<int, int>>& windows)
{
  if (!n) return 0;
  // early 是可能与当前时段配对、一共翻两次的那个较早时段。
  // common 是所有可翻时刻的公约数，last 是上一个时段的结尾。
  int early = 0, common = 0, last = 0;
  for (auto [l, r] : windows)
  {
    // 两个时段隔得太久，朝下那面一定超过 n。
    if (l - last > n) return nullopt;
    // 在时刻 n 翻一次就够。
    if (l <= n && n <= r) return 1;
    // 翻两次：两个时刻正好相差 n。
    if (l > n)
    {
      while (windows[early].second < l - n) ++early;
      if (windows[early].first <= r - n) return 2;
    }
    // 时段长于一个时刻，就含相邻两个整数，公约数是 1。
    common = l == r ? gcd(common, l) : 1;
    last = r;
  }
  // 最后一段太长，或 n 不是 common 的倍数，都凑不出来。
  if (last < n || n % common) return nullopt;
  int k = windows.size();
  // 四次翻面 t0<t1<t2<t3 要求 (t3-t0)-(t2-t1)=n。
  // 三次就是 t0=0 的情形，用 j=-1 表示。
  // [a,b] 放 t0，[c,d] 放 t3，[l,r] 放 t1，windows[p] 放 t2。
  // 时段少（k² ≤ n）时才顺带查四次，多了反而慢。
  int end = k * k <= n ? k : 0;
  for (int j = -1; j < end; ++j)
  {
    auto [a, b] = j < 0 ? pair{0LL, 0LL} : windows[j];
    for (auto [c, d] : windows)
      if (c - b > n)
      {
        int p = 0;
        for (auto [l, r] : windows)
        {
          if (r - a >= n) break;
          while (windows[p].first <= d - n || windows[p].second - l < c - b - n) ++p;
          if (windows[p].first - r <= d - a - n) return 3 + (j >= 0);
        }
      }
  }
  // f[j]：朝上那面已受热 j 时的最少翻面数，none 表示做不到。
  // 朝上的那面不受热，所以翻面前 j 不变。
  // g[x]：f[x-d] 到 f[x] 的最小值，d 是时段的跨度。
  // 翻面数很小，用 32 位存，更快也省内存。
  const int32_t none = 1e9;
  vector<int32_t> f(n + 1, none), g(n + 1);
  f[0] = 0;
  for (auto [l, r] : windows)
  {
    // 只看 s 到 t，更小的下标表示另一面已经超过 n。
    int d = r - l, s = max(0LL, l - n), t = min(n, r);
    if (d <= 2)
    {
      // 短时段逐个时刻试：在时刻 z 翻面，x 与 z-x 互换。
      for (int z = l; z <= r; ++z)
        for (int x = max(0LL, z - n); 2 * x < z; ++x)
        {
          f[x] = min(f[x], f[z - x] + 1);
          f[z - x] = min(f[z - x], f[x] + 1);
        }
    }
    else
    {
      // g[x] 是 d+1 个连续 f 的最小值。把下标切成长 d+1 的块，
      // 这一段最多跨两块，取左块后缀最小和右块前缀最小即可。
      // 最左边的块可以短一些。pre、suf 是前缀、后缀最小值。
      for (int b = t; b >= s; b -= d + 1)
      {
        int a = max(s, b - d);
        int32_t pre = none, suf = none;
        for (int i = a; i <= b; i++)
        {
          pre = min(pre, f[i]);
          g[i] = pre;
        }
        if (b < t)
          for (int i = b; i > b - d; i--)
          {
            suf = min(suf, f[max(s, i)]);
            g[i + d] = min(g[i + d], suf);
          }
      }
      // 一个时段内只需翻零次、两次或一次，三者取最小。
      for (int i = max(0LL, r - n); i <= t; i++)
        f[i] = min({f[i], g[i] + 2, g[r - i] + 1});
    }
    // 前面已排除三次以内，出现四次就是最优。
    if (f[n] == 4) return 4;
  }
  if (f[n] == none) return nullopt;
  return f[n];
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, k;
  cin >> n >> k;
  vector<pair<int, int>> intervals(k);
  for (auto& [l, r] : intervals) cin >> l >> r;
  if (auto ans = min_flips(n, intervals)) cout << "Full\n" << *ans << '\n';
  else cout << "Hungry\n";
}
