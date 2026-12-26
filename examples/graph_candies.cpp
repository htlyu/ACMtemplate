// 糖果。读 n m 和 m 个条件 (k,a,b)，k 为 1..5 分别要求 a =、<、>=、>、<= b。
// 每人至少一颗，求最少总数，矛盾时输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 每条约束 x[v] >= x[u] + w，w 非负，求每个变量的最小值。
inline optional<vector<int>> least_assignment(int n, const vector<array<int, 3>>& edges,
                                              int base = 0)
{
  // low 为 0：没访问。负数：还没定值。1：已定值。
  // 负数里偶数是自己的访问号，奇数表示能回到更早的点。
  int m = ssize(edges), t = -2 * n - 2, top = 0;
  // h[v] 是以 v 为大的一方的约束链表，也是 DFS 的进度。
  // p 先存父亲，点走完后改存栈里的下一个点。
  vector<int> h(n + 1, -1), nxt(m), low(n + 1), p(n + 1), x(n + 1, base);
  for (int i = 0; i < m; ++i) nxt[i] = exchange(h[edges[i][1]], i);
  for (int s = 1; s <= n; ++s)
  {
    if (low[s]) continue;
    int u = s;
    while (u)
    {
      if (!low[u])
      {
        t += 2;
        low[u] = t;
      }
      // i 是 u 下一条要看的约束，用引用，改它就是改 h[u]。
      int& i = h[u];
      if (i < 0)
      {
        // u 的约束看完了，记为 v，退回父亲。
        int v = u;
        u = p[v];
        // 能回到更早的点，值还可能变大，先进栈等着。
        if (low[v] & 1) p[v] = exchange(top, v);
        else
        {
          // v 是这一组最先访问的点，同组的变量都取它的值。
          while (top && low[top] >= low[v])
          {
            x[top] = x[v];
            low[top] = 1;
            top = p[top];
          }
          low[v] = 1;
        }
        continue;
      }
      // 此处 u 是大的一方，v 是小的一方，和约束里的字母相反。
      int v = edges[i][0], w = edges[i][2];
      if (!low[v])
      {
        // v 没算过，先去算。这条约束回来后会再看一次。
        p[v] = u;
        u = v;
        continue;
      }
      i = nxt[i];
      // v 没定值说明与 u 在同一个环上，w 为正就矛盾。
      if (w && low[v] < 0) return nullopt;
      // 把末位变成 1，表示值来自别的点。已定值的 low 不影响结果。
      low[u] = min(low[u], low[v] | 1);
      x[u] = max(x[u], x[v] + w);
    }
  }
  x[0] = 0;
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
