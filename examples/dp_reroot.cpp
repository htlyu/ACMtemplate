// 读 n、点权和 n-1 条无向边。任选根，输出各点到根的距离加权和的最大值。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

// 对每个点 u，求各点到 u 的距离乘点权之和。
// 邻接项是点号时边长为 1，带权时用含 to、weight 的边。
template <class Edge = int>
vector<int> reroot_distances(const vector<vector<Edge>>& g, const vector<int>& w = {})
{
  int n = ssize(g) - 1;
  if (!n) return {0};
  constexpr bool plain = is_integral_v<Edge>;
  vector<int> len(plain ? 0 : n + 1);
  auto cost = [&](int u) { return plain ? 1LL : len[u]; };
  // fa 存父亲，order 按从根到叶的顺序存点，根是 1。
  // 用 32 位存点号，省内存也更快。
  vector<int32_t> fa(n + 1), order;
  order.reserve(n);
  order.push_back(1);
  for (int i = 0; i < ssize(order); i++)
  {
    int u = order[i];
    for (auto e : g[u])
    {
      int v;
      if constexpr (plain) v = e;
      else v = e.to;
      if (v == fa[u]) continue;
      if constexpr (!plain) len[v] = e.weight;
      fa[v] = u;
      order.push_back(v);
    }
  }
  // ans 先存子树权和，再从根向下改写成答案。
  vector<int> ans = w.empty() ? vector<int>(n + 1, 1) : w;
  ans[0] = 0;
  i128 root = 0;
  for (int i = n - 1; i; i--)
  {
    int u = order[i];
    // 先宽加，C++20 缩回 64 位时保留同余值。读子树总和时它必须已能表示。
    ans[fa[u]] += i128(ans[u]);
    root += i128(ans[u]) * cost(u);
  }
  int total = exchange(ans[1], root);
  for (int i = 1; i < n; i++)
  {
    int u = order[i];
    // 经过父边，子树内距离减边长，子树外反过来。
    ans[u] = ans[fa[u]] + (total - i128(2) * ans[u]) * cost(u);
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
