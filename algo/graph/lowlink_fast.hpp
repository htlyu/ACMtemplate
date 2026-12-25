#ifndef ACM_GRAPH_LOWLINK_FAST
#define ACM_GRAPH_LOWLINK_FAST
namespace fast
{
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
    // st 是点栈，dfn[u] 是 u 入栈时的位置，pending 是边栈。
    // low[u] 是从 u 的子树出发，至多走一条非树边能到的最小 dfn。
    // 非树边指 DFS 没有靠它走到新点的边。
    vector<int> head(n + 1), dfn(n + 1), low(n + 1), st, pending{0};
    // 建邻接链表。orientation[i] 先借来存两个端点各自的下一条边。
    for (int i = ssize(edges); i; --i)
    {
      auto [u, v] = edges[i - 1];
      if (u == v) orientation[i] = {u, v};
      else orientation[i] = {exchange(head[u], i), exchange(head[v], i)};
    }
    // 第一次到达 u。component[u] 先借来存走到 u 的边在边栈的下标。
    auto enter = [&](int u)
    {
      st.push_back(u);
      dfn[u] = low[u] = st.size();
      component[u] = ssize(pending) - 1;
      return u;
    };
    for (int s = 1; s <= n; ++s)
    {
      if (dfn[s]) continue;
      roots.push_back(s);
      int u = enter(s), children = 0;
      while (u)
      {
        int id = head[u];
        if (id)
        {
          auto [a, b] = edges[id - 1];
          // v 是另一端。k 为 0 或 1，表示 u 写在边的前面或后面。
          int k = u == b, v = a ^ b ^ u;
          auto& ends = orientation[id];
          // 取走这条边，在 u 这一侧记 -1，表示已读过。
          head[u] = exchange(ends[k], -1);
          // v 那一侧先读过这条边，就定向为 v 到 u。
          if (ends[!k] < 0)
          {
            ends = {v, u};
            continue;
          }
          pending.push_back(id);
          if (dfn[v]) low[u] = min(low[u], dfn[v]);
          else u = enter(v);
          continue;
        }
        // u 的边已读完，准备退回父亲 p。e 是从 p 走到 u 的边。
        int l = component[u], e = pending[l], p = orientation[e][0];
        // 子树连不到 u 的上方，栈里从 u 到栈顶就是一个边双。
        if (low[u] == dfn[u])
        {
          ++count;
          while (ssize(st) >= dfn[u])
          {
            component[st.back()] = count;
            st.pop_back();
          }
        }
        if (!p) break;
        low[p] = min(low[p], low[u]);
        // 子树绕不过 p，边栈里从 e 到栈顶就是一个点双。
        // 起点 s 没有上方，至少有两棵这样的子树才是割点。
        if (low[u] >= dfn[p])
        {
          if (p == s) ++children;
          cut[p] = p != s || children > 1;
          bridge[e] = low[u] > dfn[p];
          blocks.emplace_back(pending.begin() + l, pending.end());
          pending.resize(l);
        }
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
    {
      int b = n + i;
      // 首条边的起点是块里最靠上的点，其余点都是某条边的终点。
      link(orientation[blocks[i].front()][0], b);
      for (int id : blocks[i])
      {
        int u = orientation[id][1];
        // 刚连过 b 的点不重复连。
        if (g[u].empty() || g[u].back() != b) link(u, b);
      }
    }
    if (join)
      for (int u : roots) link(u, ssize(g) - 1);
    return g;
  }
};
} // namespace fast
#endif
