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
  // 以 r 为根时的父亲，以及从 r 开始的 DFS 顺序。
  vector<int> parent, order;
  // sub[u] 是以 r 为根时 u 子树的哈希，all[u] 是以 u 为根的整树哈希。
  // up[u] 是去掉 u 子树后，以 u 的父亲为根，剩下那部分的哈希。
  vector<u64> sub, up, all;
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
      : parent(g.size()), sub(g.size(), 1), up(g.size()), all(g.size())
  {
    if (g.size() <= 1) return;
    // 颜色可能取自另一棵树的哈希，旋转后再加，避免和孩子贡献直接互换。
    if (!color.empty())
      for (int i = 1; i < ssize(g); ++i) sub[i] = rotl(mix(color[i]), 31);
    // 用栈代替递归，取出点的顺序就是 DFS 顺序。
    order.reserve(g.size() - 1);
    vector<int> stk{r};
    while (!stk.empty())
    {
      int u = stk.back();
      stk.pop_back();
      order.push_back(u);
      for (int v : g[u])
        if (v != parent[u]) parent[v] = u, stk.push_back(v);
    }
    // 倒着走，孩子先算完，再加到父亲上。
    int n = order.size();
    for (int i = n - 1; i; --i) sub[parent[order[i]]] += mix(sub[order[i]]);
    // 换根：父亲的整树去掉 u 这一支，剩下的当作 u 的新孩子。
    all[r] = sub[r];
    for (int i = 1; i < n; ++i)
    {
      int u = order[i];
      up[u] = all[parent[u]] - mix(sub[u]);
      all[u] = sub[u] + mix(up[u]);
    }
  }
  // 返回数组的第 u 项：以 u 为根时，所有子树共有几种形状。
  vector<int> distinct_subtrees() const
  {
    int n = order.size();
    vector<int> ans(n + 1);
    if (!n) return ans;
    // 哈希表，每格是（形状的哈希，当前出现几次），哈希为 0 是空格。
    // 格数取 2 的幂，这样 h & mask 就是 h 除以格数的余数。
    int mask = bit_ceil(4ULL * n) - 1;
    vector<pair<u64, int>> table(mask + 1);
    // 找到形状 h 的那一格，返回它的次数，可以直接修改。
    int zero = 0;
    auto count = [&](u64 h) -> int&
    {
      if (!h) return zero;
      // 位置被别的形状占了，就往后挪一格。
      int j = h & mask;
      while (table[j].first && table[j].first != h) j = (j + 1) & mask;
      table[j].first = h;
      return table[j].second;
    };
    // kinds 是当前的种数。整棵树最大，自成一种，不进表，先算 1。
    int kinds = 1;
    // 换题改这里：多一棵、少一棵形状为 h 的子树时，怎么更新结果。
    auto add = [&](u64 h)
    {
      int& times = count(h);
      ++times;
      if (times == 1) ++kinds;
    };
    auto del = [&](u64 h)
    {
      int& times = count(h);
      --times;
      if (times == 0) --kinds;
    };
    for (int i = 1; i < n; ++i) add(sub[order[i]]);
    ans[order[0]] = kinds;
    // root 是当前的根。根跨过一条边，只有这条边下面的子树会变。
    int root = order[0];
    for (int i = 1; i < n; ++i)
    {
      int u = order[i];
      // 先让根一步步退回 u 的父亲。
      for (; root != parent[u]; root = parent[root]) del(up[root]), add(sub[root]);
      // 再让根从父亲走到 u。
      del(sub[u]);
      add(up[u]);
      root = u;
      ans[u] = kinds;
    }
    return ans;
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
