#ifndef ACM_GRAPH_LOWLINK
#define ACM_GRAPH_LOWLINK
// 无向图找桥、割点、边双、点双。可有重边和自环，自环不进点双。
struct Lowlink
{
  int n, count = 0;
  // component[u] 是 u 的边双编号，roots 是每个连通块的 DFS 起点。
  vector<int> component, roots;
  vector<char> bridge, cut;
  // orientation[i] 是第 i 条边定向后的起点和终点。
  vector<array<int, 2>> orientation;
  // blocks[i] 是第 i 个点双的边号，i 从 1 开始，0 号留空。
  vector<vector<int>> blocks{{}};

  Lowlink(int n, const vector<array<int, 2>>& edges)
      : n(n), component(n + 1), bridge(edges.size() + 1), cut(n + 1),
        orientation(edges.size() + 1)
  {
    // 链式前向星。i 号边拆成 2i 和 2i+1 两个方向，除以 2 就是边号。
    int m = edges.size(), tim = 0;
    vector<int> head(n + 1), nxt(2 * m + 2), to(2 * m + 2);
    auto add = [&](int h, int u, int v)
    {
      to[h] = v;
      nxt[h] = head[u];
      head[u] = h;
    };
    // 倒着加边，遍历时就按边号从小到大。自环不影响结果，不加。
    for (int i = m; i; --i)
    {
      auto [u, v] = edges[i - 1];
      if (u == v) orientation[i] = {u, v};
      else add(2 * i, u, v), add(2 * i + 1, v, u);
    }
    // dfn[u] 是第几个访问到 u，pre[u] 是走到 u 的边号，起点为 0。
    // low[u] 是从 u 的子树出发，至多走一条非树边能到的最小 dfn。
    // 非树边指 DFS 没有靠它走到新点的边。stk 是点栈，es 是边栈。
    vector<int> dfn(n + 1), low(n + 1), pre(n + 1), stk, es;
    auto enter = [&](int u, int e)
    {
      dfn[u] = low[u] = ++tim;
      pre[u] = e;
      stk.push_back(u);
    };
    // 用循环代替递归，链很长也不会爆栈。u 是当前所在的点。
    for (int s = 1; s <= n; ++s)
    {
      if (dfn[s]) continue;
      roots.push_back(s);
      enter(s, 0);
      int u = s, children = 0;
      while (u)
      {
        // 还有边没看，取出一条，head[u] 移到下一条。
        int h = head[u];
        if (h)
        {
          head[u] = nxt[h];
          int i = h / 2, v = to[h];
          // 每条边只走一次，已定向说明从另一端走过了。
          if (orientation[i][0]) continue;
          orientation[i] = {u, v};
          es.push_back(i);
          if (dfn[v]) low[u] = min(low[u], dfn[v]);
          else
          {
            enter(v, i);
            u = v;
          }
          continue;
        }
        // u 的边看完了，沿边 e 退回父亲 p。起点的 p 是 0。
        int e = pre[u], p = orientation[e][0];
        // 换题改这里：子树到不了 u 上方，点栈弹到 u 为止是一个边双。
        if (low[u] == dfn[u])
        {
          ++count;
          for (int x = 0; x != u;)
          {
            x = stk.back();
            stk.pop_back();
            component[x] = count;
          }
        }
        // 换题改这里：子树绕不过 p，边栈从 e 到栈顶是一个点双。
        if (p && low[u] >= dfn[p])
        {
          // 起点上方没有点，至少两棵这样的子树才是割点。
          if (p != s || ++children > 1) cut[p] = 1;
          bridge[e] = low[u] > dfn[p];
          int l = ssize(es) - 1;
          while (es[l] != e) --l;
          blocks.emplace_back(es.begin() + l, es.end());
          es.resize(l);
        }
        low[p] = min(low[p], low[u]);
        u = p;
      }
    }
  }

  // 圆方树：1 到 n 是原来的点，n+i 代表 blocks[i]，与块内各点相连。
  // join 为真时，再加一个最大编号的点，连向每个连通块的起点。
  vector<vector<int>> block_tree(bool join = false) const
  {
    vector<vector<int>> g(n + blocks.size() + join);
    auto link = [&](int u, int v)
    {
      g[u].push_back(v);
      g[v].push_back(u);
    };
    for (int i = 1; i < ssize(blocks); ++i)
      for (int id : blocks[i])
        for (int u : orientation[id])
          // 块内的点会出现在多条边上，刚连过 n+i 就跳过。
          if (g[u].empty() || g[u].back() != n + i) link(u, n + i);
    if (join)
      for (int u : roots) link(u, ssize(g) - 1);
    return g;
  }
};
#endif
