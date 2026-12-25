#ifndef ACM_GRAPH_DOMINATOR_TREE
#define ACM_GRAPH_DOMINATOR_TREE
// 支配树：从 root 走到 v 的每条路都经过 u，就说 u 支配 v。
struct DominatorTree
{
  // idom[v] 是支配 v 的点里离 v 最近的（不含 v），也就是树上的父亲。
  // root 和走不到的点，idom 都是 0。
  // order[1] 起是 DFS 走到的点，父亲总在孩子前面。order[0] 不用。
  vector<int> idom, order{0};

  DominatorTree(const vector<vector<int>>& g, int root) : idom(g.size())
  {
    int n = g.size();
    // 下面除了 dfn，下标都是 DFS 访问号，根是 1 号。
    // dom 先存 DFS 树的父亲，最后改成支配树的父亲。
    // semi[i] 是只借道编号大于 i 的点就能到 i 的最小起点。
    // pos 是出边取到第几条。
    // dep 是支配树上的深度，jump 是往上跳一大步到哪。
    // 用 32 位存，省内存也更快。
    vector<int32_t> dfn(n), dom(n), pos(n), semi(n), dep(n), jump(n);
    // in 用链表存入边 {起点, 下一条}，head[i] 是 i 的第一条入边。
    // up[i] 是 {往上跳到哪, 从 i 到那里之前最小的 semi}。
    vector<int32_t> head(n);
    vector<pair<int32_t, int32_t>> in(1), up(n);
    auto visit = [&](int u, int p)
    {
      int i = dfn[u] = order.size();
      order.push_back(u);
      dom[i] = p;
      return i;
    };
    // 不用递归的 DFS，边走边记入边。
    for (int i = visit(root, 0); i;)
    {
      auto& to = g[order[i]];
      if (pos[i] == ssize(to))
      {
        i = dom[i];
        continue;
      }
      int v = to[pos[i]++], u = i;
      if (!dfn[v]) i = visit(v, i);
      // 把 u 到 v 这条边接到 v 的入边链表最前面。
      int j = dfn[v];
      in.push_back({u, head[j]});
      head[j] = in.size() - 1;
    }

    int k = order.size() - 1;
    // 倒着求 semi。看每条入边的起点 u，以及从 u 往上、编号大于 i 的点。
    for (int i = k; i > 1; --i)
    {
      int s = i;
      for (int e = head[i]; e; e = in[e].second)
      {
        int u = in[e].first;
        s = min(s, u);
        while (u > i)
        {
          // 边走边改成跳到爷爷，路会越来越短。
          auto& [p, low] = up[u];
          if (p > i)
          {
            low = min(low, up[p].second);
            p = up[p].first;
          }
          s = min<int>(s, low);
          u = p;
        }
      }
      semi[i] = s;
      up[i] = {dom[i], s};
    }
    // 从 DFS 父亲沿支配树往上，第一个编号不超过 semi 的就是答案。
    for (int i = 2; i <= k; ++i)
    {
      int p = dom[i];
      while (p > semi[i]) p = jump[p] >= semi[i] ? jump[p] : dom[p];
      dom[i] = p;
      idom[order[i]] = order[p];
      // 前两次跳得一样远就并成一次，否则只跳到父亲。
      int q = jump[p];
      dep[i] = dep[p] + 1;
      jump[i] = dep[p] - dep[q] == dep[q] - dep[jump[q]] ? jump[q] : p;
    }
  }
};
#endif
