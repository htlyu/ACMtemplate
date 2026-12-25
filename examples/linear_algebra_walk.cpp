// 读 n、m 与 m 条无向带权边 (u,v,w)，0 ≤ w < 2⁶³。输出 1 到 n
// 可重复走边的最大异或和，不可达输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

// 从 source 走到 target，点和边可重复走，求最大异或和。
inline optional<u64> max_xor_walk(int n, const vector<array<int, 3>>& edges, int source,
                                  int target)
{
  // 邻接表：u 的邻居放在 to[st[u]] 到 to[st[u+1]-1]，存 {点, 边权}。
  // 先数每个点有几条边，加成前缀和，再从每段末尾往前填。
  vector<int> st(n + 2);
  for (auto [u, v, w] : edges)
  {
    ++st[u];
    ++st[v];
  }
  for (int i = 1; i <= n + 1; ++i) st[i] += st[i - 1];
  vector<pair<int, int>> to(2 * edges.size());
  for (auto [u, v, w] : edges)
  {
    to[--st[u]] = {v, w};
    to[--st[v]] = {u, w};
  }
  // 从起点 BFS，d[u] 是搜索树上起点到 u 的路径异或和。
  vector<u64> d(n + 1);
  vector<char> vis(n + 1);
  vector<int> que{source};
  vis[source] = 1;
  for (int k = 0; k < ssize(que); ++k)
  {
    int u = que[k];
    for (int i = st[u]; i < st[u + 1]; ++i)
    {
      auto [v, w] = to[i];
      if (vis[v]) continue;
      vis[v] = 1;
      d[v] = d[u] ^ w;
      que.push_back(v);
    }
  }
  // 两点不连通就走不到。
  if (!vis[target]) return nullopt;
  // 线性基：b[i] 是最高位的 1 在第 i 位的数，0 表示还没有。
  array<u64, 64> b{};
  for (auto [u, v, w] : edges)
  {
    if (!vis[u]) continue;
    // 这条边加上树上的路围成环，x 是环的异或和。树边得到 0。
    u64 x = d[u] ^ d[v] ^ w;
    // x 的第 i 位是 1 时，异或 b[i] 才会变小，所以取 min。
    for (int i = bit_width(x) - 1; i >= 0; --i) x = min(x, x ^ b[i]);
    if (x) b[bit_width(x) - 1] = x;
  }
  // 换题改这里：先取树上的路，再从高位到低位，变大就异或。
  u64 ans = d[target];
  for (int i = 63; i >= 0; --i) ans = max(ans, ans ^ b[i]);
  return ans;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, m;
  cin >> n >> m;
  vector<array<int, 3>> edges(m);
  for (auto& [u, v, w] : edges) cin >> u >> v >> w;
  if (auto x = max_xor_walk(n, edges, 1, n)) cout << *x << '\n';
  else cout << "-1\n";
}
