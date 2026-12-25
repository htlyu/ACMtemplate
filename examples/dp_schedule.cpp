// 读 n、启动时间 s 与 n 对 (耗时, 非负费用系数)。按顺序分批完成任务。
// 每批的完成时刻乘以本批费用系数之和，求最小总费用。
// 时间、启动时间允许有符号。保证答案和计算过程都在 long long 内。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

// 斜率优化：不断加点 (x,y)，x 不减，查询 y-k*x 的最小值。
struct LowerHull
{
  // 换题改这里：要知道最优的是哪个点，就再加一个成员 id。
  struct Point
  {
    int x, y;
  };
  // 从 q[head] 起是还有用的点，从左到右，相邻两点的斜率越来越大。
  vector<Point> q;
  int head = 0;
  // 点 p 在斜率为 k 时的值。
  static int calc(Point p, int k) { return p.y - k * p.x; }
  // a、b、c 从左到右。斜率 ab 不小于斜率 bc 时，b 永远用不上。
  static bool bad(Point a, Point b, Point c)
  {
    // y 的差可到 1e18，再乘 x 的差会超过 long long，用 i128。
    return i128(b.y - a.y) * (c.x - b.x) >= i128(c.y - b.y) * (b.x - a.x);
  }
  // 在末尾加点，先弹掉不再有用的旧点。
  void add(int x, int y)
  {
    // 横坐标相同，只留 y 较小的点。
    if (head < ssize(q) && q.back().x == x)
    {
      if (q.back().y <= y) return;
      q.pop_back();
    }
    while (ssize(q) - head >= 2 && bad(q[ssize(q) - 2], q.back(), {x, y})) q.pop_back();
    q.push_back({x, y});
  }
  // k 可以任意顺序：二分找第一个比右边邻居更优的点。
  int query(int k) const
  {
    int l = head, r = ssize(q) - 1;
    while (l < r)
    {
      int m = (l + r) / 2;
      if (calc(q[m], k) >= calc(q[m + 1], k)) l = m + 1;
      else r = m;
    }
    return calc(q[l], k);
  }
  // k 只增不减时用它。队头不如下一个点，以后也不会更好，直接丢掉。
  int query_increasing(int k)
  {
    while (head + 1 < ssize(q) && calc(q[head], k) >= calc(q[head + 1], k)) ++head;
    return calc(q[head], k);
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, s;
  cin >> n >> s;
  vector<pair<int, int>> a(n);
  int total = 0;
  for (auto& [t, c] : a)
  {
    cin >> t >> c;
    total += c;
  }
  LowerHull hull;
  int time = 0, cost = 0, f = 0;
  for (auto [t, c] : a)
  {
    hull.add(cost, f);
    time += t;
    cost += c;
    f = hull.query(time + s) + time * cost + s * total;
  }
  cout << f << '\n';
}
