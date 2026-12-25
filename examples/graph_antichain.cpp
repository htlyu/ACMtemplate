// 读 n m 和 m 条 DAG 有向边。输出最大反链大小和两行长度 n 的 01 串，
// 分别表示一组最优方案和所有最优方案的并集。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 求强连通分量（能互相走到的一组点），不用递归。
// next(u) 每次给出 u 的一个邻点，给完返回 0。
auto scc_ids(int n, auto next)
{
  // id 为 0：没访问。负数：能回到的最早的访问号。正数：分量号。
  // p 先存父亲，点走完后改存栈里的下一个点。
  // 用 32 位存，省内存也更快。
  vector<int32_t> p(n + 1), id(n + 1);
  // t 是下一个访问号，从 -n 递增，所以始终是负数。top 是栈顶。
  int t = -n, cnt = 0, top = 0;
  for (int s = 1; s <= n; ++s)
  {
    // u 是当前点，v 是它的下一个邻点。u 退回 0 就结束这一轮。
    for (int u = 0, v = s;; v = next(u))
    {
      if (!v)
      {
        // u 的邻点走完了，记为 v，准备退回它的父亲。
        v = u;
        u = abs(p[v]);
        // 父亲记成负数，说明 v 能回到更早的点，先进栈等着。
        if (p[v] < 0) p[v] = exchange(top, v);
        else
        {
          // v 是根。栈顶那些 id 不小于 id[v] 的点与它同组。
          ++cnt;
          while (top && id[top] >= id[v])
          {
            id[top] = cnt;
            top = p[top];
          }
          id[v] = cnt;
        }
      }
      if (!id[v])
      {
        // 第一次见到 v，走进去。
        p[v] = u;
        u = v;
        id[u] = t++;
      }
      else if (id[v] < id[u])
      {
        // v 能回到更早的点，u 也能。用负号记下，重复设置也不变。
        p[u] = -abs(p[u]);
        id[u] = id[v];
      }
      if (!u) break;
    }
  }
  return pair{cnt, vector<int>(id.begin(), id.end())};
}

// 有向无环图里最多选几个点，使任意两点都互相走不到。
struct Antichain
{
  int width = 0;
  // chosen 是一组最优选法，possible 标记能出现在某组最优选法里的点。
  vector<char> chosen, possible;
  Antichain(int n, const vector<array<int, 2>>& edges) : chosen(n + 1), possible(n + 1)
  {
    // t 是汇点的编号，求匹配时用不到。
    int t = n + 1;
    vector<vector<int>> g(t + 1);
    for (auto [u, v] : edges) g[u].push_back(v);
    // 链上前一个点叫上家，后一个叫下家。
    // up[v]、down[v] 是 v 的上家和下家，0 表示没有。
    // p[v] 是来路：改配对时，把点 p[v] 原来的上家换给 v。
    // p[v] 为 -1 表示还没搜到 v。
    vector<int> up(n + 1), down(n + 1), p(n + 1, -1), q;
    for (int i = 1; i <= n; ++i)
    {
      // 给 i 找下家。用虚点 0 当起点，假装它的上家是 i。
      up[0] = i;
      q.assign(1, 0);
      int y = 0;
      for (int k = 0; k < ssize(q) && !y; ++k)
      {
        int u = q[k];
        // a = up[u]：抢走 u，让 u 的上家另找下家。
        // a = u：不抢 u，只是路过，继续往 u 能到的点走。
        for (int a : {up[u], u})
          for (int v : g[a])
            if (p[v] < 0)
            {
              p[v] = a == u ? p[u] : u;
              q.push_back(v);
              if (!up[v])
              {
                y = v;
                break;
              }
            }
      }
      // i 找不到下家。搜到的点以后也不会有空位，所以标记不清除。
      if (!y)
      {
        ++width;
        chosen[i] = 1;
        continue;
      }
      // 沿来路倒着改：点 y 换成 p[y] 原来的上家。
      while (y) up[y] = up[p[y]], y = p[y];
      for (int v : q) p[v] = -1;
    }

    // 把每个点拆成出点和入点，最小割把它们分到源侧或汇侧。
    // 出点在源侧、入点在汇侧的点被选中。搜到过的入点固定在源侧。
    // possible 先存入点能否在汇侧，chosen 先存出点是否在源侧。
    for (int i = 1; i <= n; ++i) possible[i] = p[i] < 0;
    // v 的入点和上家的出点总在同侧，合成一点，用上家编号。
    // 没有上家的入点并入汇点 t。
    for (int i = 1; i <= n; ++i)
      if (up[i])
      {
        down[up[i]] = i;
        chosen[up[i]] = !possible[i];
      }
      else up[i] = t;
    // 下面依次给出残量图的边。t 连向所有点，rest 是还没给出的个数。
    // 其中连向没有下家的点的边是多加的，不影响结果。
    // u 先连原图邻点 v 合并后的编号 up[v]，再连自己的下家。
    int rest = n;
    auto id = scc_ids(t,
                      [&](int u)
                      {
                        if (u == t) return rest ? rest-- : 0LL;
                        if (g[u].empty()) return exchange(down[u], 0);
                        int v = g[u].back();
                        g[u].pop_back();
                        return up[v];
                      })
                  .second;
    for (int i = 1; i <= n; ++i)
    {
      // 出点和入点互相能到，就永远同侧，这个点不可能被选。
      possible[i] &= id[i] != id[up[i]];
      chosen[i] &= possible[i];
    }
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;
  vector<array<int, 2>> edges(m);
  for (auto& [u, v] : edges) cin >> u >> v;
  Antichain a(n, edges);
  cout << a.width << '\n';
  for (auto* mask : {&a.chosen, &a.possible})
  {
    for (int i = 1; i <= n; ++i) cout << (mask->at(i) ? '1' : '0');
    cout << '\n';
  }
}
