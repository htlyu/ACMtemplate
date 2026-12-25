// 读 T 组 a,b,c，求 ax+by=c，a、b 为正。无整数解输出 -1。
// 有正整数解时输出数量与 x、y 的最小值和最大值，否则输出 x、y 各自的最小正值。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 满足 a * x + b * y = gcd 的一组结果。
struct Bezout
{
  int gcd, x, y;
};
// 扩展欧几里得：求最大公因数，同时求出 x、y。
inline Bezout exgcd(int a, int b)
{
  // b 为 0 时最大公因数就是 a。a 是负数就取反，让 gcd 不为负。
  if (!b) return a < 0 ? Bezout{-a, -1, 0} : Bezout{a, 1, 0};
  // 下一层：b * x + (a % b) * y = d。a % b 就是 a - a / b * b。
  auto [d, x, y] = exgcd(b, a % b);
  return {d, y, x - a / b * y};
}

// count 是正整数解的组数，其余是 x、y 各自的最小和最大值。
struct PositiveSolutions
{
  int count, min_x, min_y, max_x, max_y;
};
// 解 a * x + b * y = c。没有整数解返回空。
// 有整数解却没有正整数解：count 为 0，最小值取各自最小的正数。
inline optional<PositiveSolutions> positive_solutions(int a, int b, int c)
{
  auto e = exgcd(a, b);
  int g = e.gcd;
  if (c % g) return nullopt;
  // 先约掉公因数，再求最小的正数 x 和对应的 y。
  a /= g, b /= g, c /= g;
  // 只关心 x 除以 b 的余数，所以 c 先取余，乘积就不会太大。
  int x = e.x * (c % b) % b;
  if (x <= 0) x += b;
  int y = (c - a * x) / b;
  // x 最小时 y 最大。此时 y 仍不是正数，就没有正整数解。
  if (y <= 0) return PositiveSolutions{0, x, y % a + a, 0, 0};
  // x 每加 b，y 就减 a。k 是保持 y 为正时最多能走几步。
  int k = (y - 1) / a;
  return PositiveSolutions{k + 1, x, y - a * k, x + b * k, y};
}

// 主程序
void solve()
{
  int a, b, c;
  cin >> a >> b >> c;
  auto result = positive_solutions(a, b, c);
  if (!result)
  {
    cout << "-1\n";
    return;
  }
  auto [count, x, y, xmax, ymax] = *result;
  if (count) cout << count << ' ';
  cout << x << ' ' << y;
  if (count) cout << ' ' << xmax << ' ' << ymax;
  cout << '\n';
}

signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t;
  cin >> t;
  while (t--) solve();
}
