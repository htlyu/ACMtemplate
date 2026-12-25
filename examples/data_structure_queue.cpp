// 银河英雄传说（洛谷 P1196）。初始 30000 个单点队列，读操作数和操作。
// M x y 将 x 所在队列接到 y 所在队列后，C x y 输出相隔人数，异队为 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 带权并查集：整队拼接，查询两人中间隔着几个人。
struct QueueDsu
{
  // 代表：p 是负的队伍人数，d 是自己的队内位置，队首为 0。
  // 其余人：p 是上级，d 是自己的位置减去上级的位置。
  struct Node
  {
    int p = -1, d = 0;
  };
  vector<Node> t;
  QueueDsu(int n) : t(n + 1) {}

  // 返回代表，以及 x 的位置减去代表的位置。
  pair<int, int> find(int x)
  {
    auto& [p, d] = t[x];
    if (p < 0) return {x, 0};
    auto [r, v] = find(p);
    // 直接挂到代表名下，差值也改成相对代表的。
    p = r;
    d += v;
    return {p, d};
  }
  // x 所在的整队接到 y 所在的整队后面。
  bool append(int x, int y)
  {
    x = find(x).first;
    y = find(y).first;
    if (x == y) return false;
    // x 队每人后移 y 队的人数。p 是负数，减它就是加人数。
    // 其余人记的是差值，所以只改代表。
    t[x].d -= t[y].p;
    // 让 y 是人数多的队的代表，再把 x 挂到 y 下面。
    if (t[x].p < t[y].p) swap(x, y);
    t[y].p += t[x].p;
    t[x] = {y, t[x].d - t[y].d};
    return true;
  }
  // 返回两人中间隔着几个人，不同队返回 -1。
  int between(int x, int y)
  {
    auto [a, i] = find(x);
    auto [b, j] = find(y);
    // 同队时代表的位置会抵消，直接用两个差值相减。
    return a == b ? max(0LL, abs(i - j) - 1) : -1;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int q;
  cin >> q;
  QueueDsu d(30000);
  while (q--)
  {
    char op;
    int x, y;
    cin >> op >> x >> y;
    if (op == 'M') d.append(x, y);
    else cout << d.between(x, y) << '\n';
  }
}
