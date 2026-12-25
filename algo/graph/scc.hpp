#ifndef ACM_GRAPH_SCC_IDS
#define ACM_GRAPH_SCC_IDS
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
#endif

#ifndef ACM_GRAPH_SCC
#define ACM_GRAPH_SCC
// 把有向图按能否互相走到分组，再把每组当成一个点建新图。
struct Scc
{
  // count 是组数，id[u] 是 u 的组号，从 1 开始。
  int count;
  vector<int> id;

  // pos[u] 记录 u 的邻点取到第几个，取完返回 0。
  explicit Scc(const vector<vector<int>>& g)
      : Scc(ssize(g) - 1, [&g, pos = vector<int>(g.size())](int u) mutable
            { return pos[u] < ssize(g[u]) ? g[u][pos[u]++] : 0LL; })
  {
  }
  // 不建邻接表，自己提供逐个给出邻点的函数 next。
  Scc(int n, auto next) { tie(count, id) = scc_ids(n, move(next)); }

  // 新图只留跨组的边，组内的边丢掉，重复的边不去重。
  vector<vector<int>> condensation(const vector<vector<int>>& g) const
  {
    vector<vector<int>> dag(count + 1);
    for (int u = 1; u < ssize(g); ++u)
      for (int v : g[u])
        if (id[u] != id[v]) dag[id[u]].push_back(id[v]);
    return dag;
  }
};
#endif
