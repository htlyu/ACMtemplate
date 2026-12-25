// 读 n、L 以及各站的位置与正收益 (x,b)。从 0 站开始，只能走向编号更大的站。
// 每趟路费为 sqrt(abs(x[i]-x[j]-L))，输出总路费与收益之比最小的到达路线。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 从 0 按编号递增走到 n，让总路费除以总收益最小。
inline pair<long double, vector<int>> min_ratio_route(const vector<int>& x,
                                                      const vector<int>& b, int len)
{
  int n = ssize(x) - 1;
  // f[i] 是走到 i 的最小（路费-试价*收益），low 是它的前缀最小值。
  vector<long double> f(n + 1), low(n + 1);
  // 换题改这里：从 j 走到 i 的路费。
  // 先转成小数再减，坐标特别大时也不会溢出。
  auto cost = [&](int j, int i) { return sqrtl(fabsl((long double)x[i] - x[j] - len)); };
  // high[j] 是 x[0..j] 的最大值，用来提前停止枚举。
  auto high = x;
  for (int j = 1; j < n; j++) high[j] = max(high[j - 1], high[j]);
  // 先用从 0 直达 n 的路线当答案。path 倒着存停靠点。
  long double best = cost(0, n) / b[n];
  // pre[i] 是走到 i 的最好走法里，i 的上一站。
  vector<int> path{n}, route, pre(n + 1);
  for (int step = 0; step < 256 && best > 0; step++)
  {
    // 试价比当前答案略低一点，减轻浮点误差在相减时的影响。
    // LDBL_EPSILON 是 long double 能分辨的最小相对差距。
    auto price = best * (1 - 8.L * (n + 1) * LDBL_EPSILON);
    for (int i = 1; i <= n; ++i)
    {
      f[i] = INFINITY;
      // 枚举上一站 j。low[j] 都不够小时，更前面的站也没用。
      for (int j = i - 1; j >= 0 && low[j] < f[i]; --j)
      {
        if (f[j] >= f[i]) continue;
        long double c = cost(j, i);
        // 再往前的站坐标都不超过 x[j]，路费只会不低于 c。
        // 加上最小的 f 仍不够好，就可以停。
        if (x[j] == high[j] && x[j] + len <= x[i] && low[j] + c >= f[i]) break;
        if (f[j] + c < f[i]) f[i] = f[j] + c, pre[i] = j;
      }
      f[i] -= price * b[i];
      low[i] = min(low[i - 1], f[i]);
    }
    // 顺着 pre 找回路线，用原来的路费和收益重新算比值。
    long double sum = 0, gain = 0;
    route.clear();
    for (int i = n; i; i = pre[i])
    {
      sum += cost(pre[i], i), gain += b[i];
      route.push_back(i);
    }
    // 没有变小就结束，否则记下新路线继续。
    if (sum / gain >= best) break;
    best = sum / gain;
    path.swap(route);
  }
  ranges::reverse(path);
  return {best, move(path)};
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, len;
  cin >> n >> len;
  vector<int> x(n + 1), b(n + 1);
  for (int i = 1; i <= n; ++i) cin >> x[i] >> b[i];
  auto [score, path] = min_ratio_route(x, b, len);
  for (int i = 0; i < ssize(path); ++i)
  {
    if (i) cout << ' ';
    cout << path[i];
  }
  cout << '\n';
}
