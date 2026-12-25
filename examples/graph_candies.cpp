// 糖果。读 n m 和 m 个条件 (k,a,b)，k 为 1..5 分别要求 a =、<、>=、>、<= b。
// 每人至少一颗，求最少总数，矛盾时输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 每条约束 x[v] >= x[u] + w，w 非负，求每个变量的最小值。
inline optional<vector<int>> least_assignment(int n, const vector<array<int, 3>>& edges,
                                              int base = 0)
{
  // 链式前向星，head[v] 串起所有以 v 为大的一方的约束。
  int m = ssize(edges), tim = 0, cnt = 0;
  vector<int> head(n + 1, -1), nxt(m);
  for (int i = 0; i < m; ++i)
  {
    int v = edges[i][1];
    nxt[i] = head[v];
    head[v] = i;
  }
  // 第一步：从大的一方往小的一方走，用 Tarjan 求强连通分量。
  // id[u] 是分量号，stk 是栈，order 按出栈的先后记点。
  // cur[u] 是 u 下一条要看的约束，fa[u] 是 DFS 树上的父亲。
  vector<int> dfn(n + 1), low(n + 1), id(n + 1), fa(n + 1), stk, order;
  auto cur = head;
  auto enter = [&](int u)
  {
    dfn[u] = low[u] = ++tim;
    stk.push_back(u);
  };
  for (int s = 1; s <= n; ++s)
  {
    if (dfn[s]) continue;
    enter(s);
    // 用循环代替递归，链很长也不会爆栈。u 是当前所在的点。
    int u = s;
    while (u)
    {
      int i = cur[u];
      if (i >= 0)
      {
        cur[u] = nxt[i];
        int v = edges[i][0];
        if (!dfn[v])
        {
          fa[v] = u;
          enter(v);
          u = v;
        }
        else if (!id[v]) low[u] = min(low[u], dfn[v]);
        continue;
      }
      // u 的约束看完了。u 是分量里最先访问的点，就整组出栈。
      if (low[u] == dfn[u])
      {
        ++cnt;
        while (!id[u])
        {
          int v = stk.back();
          stk.pop_back();
          id[v] = cnt;
          order.push_back(v);
        }
      }
      // 退回父亲。
      int p = fa[u];
      low[p] = min(low[p], low[u]);
      u = p;
    }
  }
  // 第二步：同组的变量都相等，f[c] 是第 c 组的值。
  // 被依赖的组先出栈，编号更小，所以按 order 算一遍就行。
  vector<int> f(cnt + 1, base), x(n + 1);
  for (int v : order)
    for (int i = head[v]; i >= 0; i = nxt[i])
    {
      int u = edges[i][0], w = edges[i][2];
      // 换题改这里：同组内 w 为正就矛盾，不同组就取最大值。
      if (id[u] != id[v]) f[id[v]] = max(f[id[v]], f[id[u]] + w);
      else if (w > 0) return nullopt;
    }
  for (int v = 1; v <= n; ++v) x[v] = f[id[v]];
  return x;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;
  vector<array<int, 3>> edges;
  while (m--)
  {
    int k, a, b;
    cin >> k >> a >> b;
    if (k == 1 || k == 2 || k == 5) edges.push_back({a, b, k == 2});
    if (k == 1 || k == 3 || k == 4) edges.push_back({b, a, k == 4});
  }
  auto x = least_assignment(n, edges, 1);
  if (!x) cout << "-1\n";
  else cout << accumulate(x->begin() + 1, x->end(), 0LL) << '\n';
}
