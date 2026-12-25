// 食物链（洛谷 P2024）。输入 n,k 和 k 句 t x y，t=1 同类、t=2 前者吃后者。
// 编号越界或与此前真话矛盾即为假，输出假话数。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 带差值的并查集：每个元素记住自己与上级相差多少（模 k）。
struct RelationDsu
{
  int k;
  // p 为负表示代表，-p 是组的大小，否则 p 是上级。
  // d 是自己减上级的差。
  struct Node
  {
    int p = -1, d = 0;
  };
  vector<Node> t;
  RelationDsu(int n, int k) : k(k), t(n + 1) {}

  // 模 k 的减法，结果在 0 到 k-1。
  int sub(int x, int y) const { return x - y + (x < y ? k : 0); }
  // 返回代表，以及 x 减代表的差。
  pair<int, int> find(int x)
  {
    auto& [p, d] = t[x];
    if (p < 0) return {x, 0};
    auto [r, v] = find(p);
    // 直接挂到代表名下。两段差相加，满 k 就减掉一个 k。
    p = r;
    d = sub(d + v, k);
    return {p, d};
  }
  // 返回 x 减 y 模 k 的结果，还不知道时返回 -1。
  int relation(int x, int y)
  {
    auto [a, u] = find(x);
    auto [b, v] = find(y);
    return a == b ? sub(u, v) : -1;
  }
  // 加入条件 x 减 y 等于 w，矛盾时返回 false。
  bool unite(int x, int y, int w)
  {
    auto [a, u] = find(x);
    auto [b, v] = find(y);
    // a、b 是两个代表，w 改成 a 减 b 应有的差。
    // 如果是同一个代表，w 必须是 0，否则矛盾。
    w = sub(w, sub(u, v));
    if (a == b) return !w;
    // 让 a 是较小的组，挂到 b 名下。交换方向后差要取负。
    if (t[a].p < t[b].p) swap(a, b), w = sub(0, w);
    t[b].p += t[a].p;
    t[a] = {b, w};
    return true;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, k, wrong = 0;
  cin >> n >> k;
  RelationDsu d(n, 3);
  while (k--)
  {
    int t, x, y;
    cin >> t >> x >> y;
    if (x < 1 || x > n || y < 1 || y > n || !d.unite(x, y, t - 1)) ++wrong;
  }
  cout << wrong << '\n';
}
