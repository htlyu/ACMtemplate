// 读 n,m 和 m 条带权无向边。输出最小生成树权值和，不连通输出 orz。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

// 求最小生成树的总权值，不连通时返回空。边是 (u,v,w)。
inline optional<int> boruvka(int n, const vector<array<int, 3>>& edges)
{
  // fa 是并查集。第 i 块向外最轻的边通向 to[i]，边权是 w[i]。
  vector<int> fa(n + 1), to(n + 1), w(n + 1);
  iota(fa.begin(), fa.end(), 0);
  auto find = [&](int x)
  {
    while (x != fa[x]) x = fa[x] = fa[fa[x]];
    return x;
  };
  // cnt 是当前块数，每轮至少减半。每轮开始时 fa[i] 就是 i 的代表。
  int sum = 0, cnt = n;
  while (cnt > 1)
  {
    // 换题改这里：给每块的代表 i 找向外最轻的边，填 w[i] 和 to[i]。
    ranges::fill(w, inf);
    for (auto [u, v, x] : edges)
    {
      u = fa[u], v = fa[v];
      if (u == v) continue;
      if (x < w[u]) w[u] = x, to[u] = v;
      if (x < w[v]) w[v] = x, to[v] = u;
    }
    // 沿选中的边合并。两块可能选了同一条边，已经同块就跳过。
    for (int i = 1; i <= n; i++)
    {
      // 有一块没有向外的边，整张图就不连通。
      if (fa[i] == i && w[i] == inf) return nullopt;
      // 其余没有 w 的点不是代表，不用管。
      if (w[i] == inf) continue;
      int u = find(i), v = find(to[i]);
      if (u == v) continue;
      fa[u] = v;
      sum += w[i];
      cnt--;
    }
    for (int i = 1; i <= n; i++) fa[i] = find(i);
  }
  return sum;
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
  auto cost = boruvka(n, edges);
  if (cost) cout << *cost << '\n';
  else cout << "orz\n";
}
