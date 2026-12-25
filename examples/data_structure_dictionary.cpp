// 同义词与反义词（CF766D）。读 n,m,q、n 个单词和 m 个断言，输出是否接受。
// 1 表示同义，2 表示反义。随后 q 次询问每对词的关系，未知输出 3。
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

  int n, m, q;
  cin >> n >> m >> q;
  RelationDsu d(n, 2);
  map<string, int> id;
  string a, b;
  for (int i = 1; i <= n; ++i)
  {
    cin >> a;
    id[a] = i;
  }
  while (m--)
  {
    int t;
    cin >> t >> a >> b;
    cout << (d.unite(id.at(a), id.at(b), t - 1) ? "YES" : "NO") << '\n';
  }
  while (q--)
  {
    cin >> a >> b;
    int r = d.relation(id.at(a), id.at(b));
    cout << (r == -1 ? 3 : r + 1) << '\n';
  }
}
