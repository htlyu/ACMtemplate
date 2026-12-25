// 读 n、点权和 n-1 条无向边。任选根，输出各点到根的距离加权和的最大值。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 对每个点 u，求各点到 u 的距离乘点权之和。
inline vector<int> reroot_distances(const vector<vector<int>>& g,
                                    const vector<int>& w = {})
{
  int n = ssize(g) - 1;
  vector<int> ans(n + 1);
  if (!n) return ans;
  // fa 存父亲，order 按从根到叶的顺序存点，根是 1。
  // 用 32 位存点号，省内存也更快。
  vector<int32_t> fa(n + 1), order;
  order.reserve(n);
  order.push_back(1);
  for (int i = 0; i < ssize(order); i++)
  {
    int u = order[i];
    for (int v : g[u])
      if (v != fa[u])
      {
        fa[v] = u;
        order.push_back(v);
      }
  }
  // siz[u]：u 子树的权值和，先放自己的权值，再从叶往根累加。
  vector<int> siz = w.empty() ? vector<int>(n + 1, 1) : w;
  for (int i = n - 1; i; i--)
  {
    int u = order[i];
    siz[fa[u]] += siz[u];
    // 换题改这里：u 子树的点去根都要经过 u 上方的边，边长是 1。
    ans[1] += siz[u];
  }
  for (int i = 1; i < n; i++)
  {
    int u = order[i];
    // 换题改这里：中心从父亲移到 u，子树里的点近 1，其余的点远 1。
    ans[u] = ans[fa[u]] - siz[u] + (siz[1] - siz[u]);
  }
  return ans;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  cin >> n;
  vector<int> w(n + 1);
  for (int i = 1; i <= n; ++i) cin >> w[i];
  vector<vector<int>> g(n + 1);
  for (int i = 1; i < n; ++i)
  {
    int u, v;
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  auto ans = reroot_distances(g, w);
  cout << *max_element(ans.begin() + 1, ans.end()) << '\n';
}
