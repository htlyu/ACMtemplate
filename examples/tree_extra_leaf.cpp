// 读 n 和两棵大小分别为 n、n+1 的无根树。输出第二棵树中删除后
// 与第一棵树同构的最小叶子编号，无解输出 -1。哈希判等有碰撞概率。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

// 树哈希：同形的有根树得到同一个数。
// 还能算出每个点当根时，子树共有几种形状。
struct TreeHash
{
  // 以 r 为根时的父亲，以及从 r 开始的 BFS 顺序。
  vector<int> parent, order;
  // sub[u] 是以 r 为根时 u 子树的哈希，all[u] 是以 u 为根的整树哈希。
  vector<u64> sub, all;
  // 把数打乱。seed 取自时间，防止别人针对性地造碰撞。
  static u64 mix(u64 x)
  {
    static const u64 seed = chrono::steady_clock::now().time_since_epoch().count();
    x += seed;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
  }
  // color 可省略，传入时与 g 同为一基。
  explicit TreeHash(const vector<vector<int>>& g, int r = 1,
                    const vector<int>& color = {})
      : parent(g.size()), sub(g.size(), 1), all(g.size())
  {
    if (g.size() <= 1) return;
    // 颜色可能取自另一棵树的哈希，旋转后再加，避免和孩子贡献直接互换。
    if (!color.empty())
      for (int i = 1; i < ssize(g); ++i) sub[i] = rotl(mix(color[i]), 31);
    order.reserve(g.size() - 1);
    order.push_back(r);
    for (int i = 0; i < ssize(order); ++i)
    {
      int u = order[i];
      for (int v : g[u])
        if (v != parent[u]) parent[v] = u, order.push_back(v);
    }
    // 倒序保证先算孩子。all[u] 先借来存 u 对父亲的贡献。
    for (int u : views::reverse(order))
      if (parent[u])
      {
        all[u] = mix(sub[u]);
        sub[parent[u]] += all[u];
      }
    // 从上往下换根：父亲的整树去掉 u 这一支，剩下的当作 u 的新孩子。
    for (int u : order)
    {
      int p = parent[u];
      all[u] = sub[u] + (p ? mix(all[p] - all[u]) : 0);
    }
  }
  // 去掉 u 子树后，父亲一侧的有根哈希。根没有父侧。
  u64 up(int u) const { return parent[u] ? all[parent[u]] - mix(sub[u]) : 0; }
  // 返回数组的第 u 项：以 u 为根时，所有子树共有几种形状。
  vector<int> distinct_subtrees() const
  {
    int n = order.size();
    if (!n) return {0};
    // a[u] 先存子树大小，处理完 u 后改存差分：u 子树内的根都加这个数。
    vector<int> a(n + 1, 1);
    a[0] = 0;
    int mask = bit_ceil(2ULL * n) - 1;
    // 哈希表，每种形状记一个代表点 v，这个形状就是 v 的子树。
    vector<int> id(mask + 1);
    for (int u : views::reverse(order))
    {
      int p = parent[u];
      if (!p) continue;
      a[p] += a[u];
      // 边 u-p 把树切成两半，点少的叫小侧。above 表示小侧在 p 这边。
      bool above = a[u] > n / 2;
      u64 h = above ? up(u) : sub[u];
      // 在表里找同形的小侧，位置被占就往后挪一格。
      int j = h & mask;
      while (id[j] && sub[id[j]] != h) j = (j + 1) & mask;
      int& v = id[j];
      a[u] = 0;
      // 形状重复：根落在小侧里时，答案多 1。
      // 小侧是 u 子树就给它加 1，否则全树加 1、u 子树减 1。
      // 根处不修正是 n：整棵树算一种，每条边算一种。重复要减 1，
      // 但小侧在 p 这边时，刚好和全树加 1 抵消，不用改。
      // p 侧的不用进表：同形的都在 u 子树里，倒序时已处理完。
      if (v)
      {
        a[v] = 1;
        a[u] = above ? -1 : 1;
        a[order[0]] -= !above;
      }
      else if (!above) v = u;
    }
    // 从根往下累加差分，得到每个根的答案。
    for (int u : order) a[u] += a[parent[u]];
    return a;
  }
};

// 主程序
vector<vector<int>> read_tree(int n)
{
  vector<vector<int>> g(n + 1);
  for (int i = 1; i < n; ++i)
  {
    int u, v;
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  return g;
}

signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;
  auto small = TreeHash(read_tree(n)).all;
  unordered_set<u64> values(small.begin() + 1, small.end());
  auto g = read_tree(n + 1);
  TreeHash big(g);
  for (int u = 1; u <= n + 1; ++u)
  {
    if (g[u].size() != 1) continue;
    int p = g[u].front();
    if (values.contains(big.all[p] - TreeHash::mix(1)))
    {
      cout << u << '\n';
      return 0;
    }
  }
  cout << -1 << '\n';
}
