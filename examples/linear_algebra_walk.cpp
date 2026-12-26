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
  // 带权并查集。p 为负表示是代表，绝对值是组大小，否则是上级。
  // d[u] 是 u 到上级的路径异或和，find 之后就是到代表的。
  vector<int> p(n + 1, -1);
  vector<u64> d(n + 1);
  auto find = [&](auto&& self, int u) -> int
  {
    if (p[u] < 0) return u;
    int v = p[u];
    p[u] = self(self, v);
    d[u] ^= d[v];
    return p[u];
  };
  // 第一遍：能连起两组的边当树边。全图连通就提前停。
  for (auto [u, v, w] : edges)
  {
    int a = find(find, u), b = find(find, v);
    if (a == b) continue;
    // 人数存成负数，p 更小的组更大。让 a 是大组，b 接到 a 下面。
    if (p[a] > p[b]) swap(a, b);
    p[a] += p[b];
    p[b] = a;
    // 这样 u 沿树走到 v 的异或和正好是 w。
    d[b] = d[u] ^ d[v] ^ w;
    if (p[a] == -n) break;
  }
  // 两点不连通就走不到。
  int s = find(find, source);
  if (find(find, target) != s) return nullopt;
  // 让 d[u] 都变成到代表的异或和，并让代表的上级是自己。
  for (int u = 1; u <= n; ++u) find(find, u);
  p[s] = s;
  // 第二遍：一条边加上树上的路围成环，把环的异或和放进线性基。
  // 树边会得到 0。只看起点所在的连通块。
  vector<u64> row;
  for (auto [u, v, w] : edges)
    if (p[u] == s)
    {
      u64 x = d[u] ^ d[v] ^ w;
      if (!x) continue;
      // 异或后变小，说明消掉了 y 最高位上的那个 1。
      for (u64 y : row) x = min(x, x ^ y);
      if (x) row.push_back(x);
      // 存满 64 个数就什么都能异或出来，答案是全 1。
      if (row.size() == 64) return ~0ULL;
    }
  // 先取树上那条路，再逐个试着异或，变大就要。
  u64 ans = d[source] ^ d[target];
  for (u64 x : row) ans = max(ans, ans ^ x);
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
