#ifndef ACM_TREE_CENTROID_TREE
#define ACM_TREE_CENTROID_TREE
// 点分树：改一个点的点权，或求离某点不超过 k 条边的点权和。
struct CentroidTree
{
  // 每个点参加的每个小组记一条。
  // l 是小组在 bit 里的开头，d 是这个点到小组重心的距离。
  // 用 32 位存，省内存也更快。
  struct Item
  {
    int32_t l, d;
  };
  // 每个点在 at 里占 row 格，小组按从大到小排，l 为 0 表示没有了。
  // 每层两组，最后一层只有整块，空出的一格留给结尾的 0。
  int row;
  vector<Item> at;
  // 所有小组的树状数组首尾相接。bit[l] 存长度 len，bit[l+1..l+len] 是内容。
  // 距离 d 记在第 d+1 个位置。开头空一格，让 l 不会是 0。
  vector<int> bit{0};

  // 省略 a 时所有点权从 0 开始。
  CentroidTree(const vector<vector<int>>& g, const vector<int>& a = {})
      : row(2 * bit_width(g.size()) + 2), at(ssize(g) * row)
  {
    int n = ssize(g) - 1;
    // fa 是本轮的父亲，siz 是子树大小，vis 标记已经删掉的重心。
    vector<int32_t> fa(n + 1), siz(n + 1), q;
    vector<char> vis(n + 1);
    // 从 s 按距离分层，给每组直接建树状数组。分支组还要选下一个重心。
    auto build = [&](int s, int d, int k) -> int
    {
      int l = ssize(bit);
      bit.push_back(0);
      if (d) bit.push_back(0); // 分支没有距离 0 的点。
      fa[s] = 0;
      q.assign(1, s);
      for (int i = 0; i < ssize(q); ++d)
      {
        int sum = bit.back(), end = ssize(q);
        for (; i < end; ++i)
        {
          int u = q[i];
          siz[u] = 1;
          if (!a.empty()) sum += a[u];
          at[u * row + k] = {(int32_t)l, (int32_t)d};
          for (int v : g[u])
            if (v != fa[u] && !vis[v])
            {
              fa[v] = u;
              q.push_back(v);
            }
        }
        bit.push_back(sum);
      }
      // 从后往前用前缀差取出每个树状数组节点覆盖的和。
      for (int i = d; i; --i) bit[l + i] -= bit[l + (i & (i - 1))];
      bit[l] = d;
      if (!(k & 1)) return s;
      // 倒着累加子树大小，第一个占到一半的点就是重心。
      int i = ssize(q) - 1;
      while (siz[q[i]] * 2 < ssize(q))
      {
        siz[fa[q[i]]] += siz[q[i]];
        --i;
      }
      return q[i];
    };
    // 处理以 c 为重心的块，从第 k 格开始记。块每次减半，递归很浅。
    auto solve = [&](auto&& self, int c, int k) -> void
    {
      // 整块建一组。删掉 c 后，每个分支再各建一组，距离仍算到 c。
      build(c, 0, k);
      vis[c] = 1;
      for (int s : g[c])
        if (!vis[s]) self(self, build(s, 1, k + 1), k + 2);
    };
    // 第一块任选点 1。
    solve(solve, 1, 0);
  }
  // 点 u 的点权加上 x。p 依次指向 u 的每一条记录，l 为 0 就到头了。
  void add(int u, int x)
  {
    for (auto p = &at[u * row]; p->l; ++p)
    {
      int len = bit[p->l];
      for (int i = p->d + 1; i <= len; i += i & -i) bit[p->l + i] += x;
    }
  }
  // 到 u 的距离不超过 k 的点权和，包括 u 自己。
  int query(int u, int k) const
  {
    int s = 0;
    for (auto p = &at[u * row]; p->l; ++p)
    {
      // t 是这一组里到重心不超过 k-d 的点权和。
      int t = 0;
      for (int i = min(k - p->d + 1, bit[p->l]); i > 0; i -= i & -i) t += bit[p->l + i];
      // 小组依次是 整块、分支、整块、分支……整块。
      // 整块要加，分支要减。每步写成 t-s，最后正好是这个结果。
      s = t - s;
    }
    return s;
  }
};
#endif
