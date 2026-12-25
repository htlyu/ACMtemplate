#ifndef ACM_GRAPH_BLOCK_CUT_PATHS_FAST
#define ACM_GRAPH_BLOCK_CUT_PATHS_FAST
namespace fast
{
// 圆方树：每个点双建一个方点，原来的点叫圆点。查两点间的路径。
struct BlockCutPaths
{
  int n;
  // 建好后，id[u] 是圆点 u 的父方点，0 表示没有。
  // tree 是求最小值的线段树，pos[u] 是 u 的叶子位置。
  // 方点 x 的孩子占叶子 end[x] 到 end[x+1]-1。
  vector<int> id, pos, tree, end;
  // 重链：一路跟着子树最大的孩子（重儿子）走连成的链。
  // chain[x] 存方点 x 所在重链的链顶编号，以及 x 的父圆点。
  vector<array<int, 2>> chain;
  BlockCutPaths(const vector<int>& a, const vector<array<int, 2>>& edges)
      : n(ssize(a) - 1), id(n + 1), pos(n + 1), tree(2 * n + 1)
  {
    vector<int> head(n + 1);
    for (auto [u, v] : edges) ++head[u], ++head[v];
    for (int i = 1; i <= n; ++i) head[i] += head[i - 1] + 1;
    // 各点的邻居连续存放，每段末尾留一个 0 表示结束。
    vector<int> adj(head[n] + 1);
    for (auto [u, v] : edges) adj[--head[u]] = v, adj[--head[v]] = u;
    // 建树时借 tree 存三样东西：1 到 m 是各方点的父圆点，
    // t 到 n-1 是分界栈，n+1 到 n+l 是还没分进点双的点。
    // 这时 pos[u] 是 u 在点栈的位置，id[u] 是 DFS 父亲。
    int m = 0, l = 0, t = n;
    for (int s = 1; s <= n; ++s)
      for (int u = pos[s] ? 0 : s; u;)
      {
        // 第一次来到 u，把它放进点栈。
        if (!pos[u])
        {
          pos[u] = ++l;
          tree[n + l] = u;
        }
        int v = adj[head[u]++];
        if (v && pos[v])
        {
          // v 已访问：到 v 有回路，比 v 更深的分界都作废。
          while (tree[t] > pos[v]) ++t;
        }
        else if (v)
        {
          // v 未访问：把 u 的位置压入分界栈，走向 v。
          tree[--t] = pos[u];
          id[v] = u;
          u = v;
        }
        if (v) continue;
        // u 的边看完了，v 改为 u 的父亲。
        v = id[u];
        // 退回 v 时分界还在，点栈里从 u 到栈顶的点和 v 成一个点双。
        if (v && tree[t] == pos[v])
        {
          tree[++m] = v;
          ++t;
          while (l >= pos[u]) id[tree[n + l--]] = m;
        }
        u = v;
      }

    vector<int>().swap(adj);
    head.assign(m + 1, 0);
    end.resize(m + 2);
    // 孩子编号比父亲小，顺序扫一遍就能求子树大小，暂存在 end。
    // 比前面的兄弟加起来还大，就改选它做重儿子，记在 head。
    for (int i = 1; i <= m; ++i)
    {
      int p = id[tree[i]];
      ++end[i];
      if (p && end[i] > end[p]) head[p] = i;
      end[p] += end[i];
    }
    // 给方点重新编号，同一条重链的编号连续。top 是链顶的新编号。
    // exchange 取出重儿子 head[j]，同时把 head[j] 改成新编号。
    chain.resize(m + 1);
    for (int i = m, k = 0; i; --i)
      for (int top = k + 1, j = i; j && end[j]; j = exchange(head[j], k))
      {
        chain[++k] = {top, tree[j]};
        end[j] = 0;
      }
    // 把父方点相同的圆点排在一起，放进线段树的叶子。
    end[0] = n;
    for (int& x : id) x = head[x];
    for (int i = 1; i <= n; ++i) ++end[id[i]];
    partial_sum(end.begin(), end.end(), end.begin());
    for (int i = 1; i <= n; ++i) pos[i] = --end[id[i]];
    for (int i = 1; i <= n; ++i) tree[pos[i]] = a[i];
    for (int i = n - 1; i > 0; --i) tree[i] = min(tree[2 * i], tree[2 * i + 1]);
  }
  // 把路径上的方点分成几段编号 [l, r)，逐段调用 visit(l, r)。
  // 返回最高的圆点：两边汇合在圆点时是它，汇合在方点时是方点的父亲。
  // 不连通返回 0。
  int path(int u, int v, auto visit) const
  {
    for (;;)
    {
      if (id[u] > id[v]) swap(u, v);
      int x = id[u], y = id[v], t = chain[y][0];
      // 两边已在同一条重链上，处理最后一段。
      // 跳完后 u 等于 v，说明汇合在圆点 u，方点 x 不在路径上。
      if (x >= t)
      {
        if (x < y) v = chain[x + 1][1];
        visit(x + (u == v), y + 1);
        return u == v ? u : chain[x][1];
      }
      // 不在同一条链，编号大的一边跳过整段链。
      visit(t, y + 1);
      v = chain[t][1];
    }
  }
  // 必经点个数等于路径上的方点数加 1。
  int mandatory(int u, int v) const
  {
    int d = 1;
    return path(u, v, [&](int l, int r) { d += r - l; }) ? d : 0;
  }
  // 把 u 的点权改成 w，往上更新，值没变就提前停。
  void set(int u, int w)
  {
    for (int i = pos[u]; i && tree[i] != w; i /= 2)
    {
      tree[i] = w;
      w = min(w, tree[i ^ 1]);
    }
  }
  optional<int> minimum(int u, int v) const
  {
    int ans = inf;
    int a = path(u, v,
                 [&](int l, int r)
                 {
                   for (l = end[l], r = end[r]; l < r; l /= 2, r /= 2)
                   {
                     if (l & 1) ans = min(ans, tree[l++]);
                     if (r & 1) ans = min(ans, tree[--r]);
                   }
                 });
    if (!a) return nullopt;
    // 最高圆点不在前面查过的组里，单独补上。
    return min(ans, tree[pos[a]]);
  }
};
} // namespace fast
#endif
