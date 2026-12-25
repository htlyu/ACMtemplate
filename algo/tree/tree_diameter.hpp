#ifndef ACM_TREE_TREE_DIAMETER
#define ACM_TREE_TREE_DIAMETER
// 树的直径（最长的一条路径）和中心，边权可以为负。
struct TreeDiameter
{
  // length 是直径长度，path 是路径上的点，从一头排到另一头。
  // center 是到最远点的距离最小的点，这个距离就是 radius。
  int length = 0, radius = inf;
  vector<int> path, center;

  TreeDiameter(int n, const vector<array<int, 3>>& edges)
  {
    // other 是所有邻居编号的异或，val 是所有邻边边权的异或。
    // 只剩一个邻居时，它们就是那个邻居和那条边。
    vector<int> deg(n + 1), other(n + 1), val(n + 1);
    for (auto [u, v, w] : edges)
    {
      ++deg[u];
      ++deg[v];
      other[u] ^= v;
      other[v] ^= u;
      val[u] ^= w;
      val[v] ^= w;
    }
    // down[u] 是从 u 往下走的最长路，可以不走。son[u] 是第一步去哪，
    // 不走为 0。直径在 mid 处拐弯，两边的第一个点是 a 和 b，没有为 0。
    vector<int> down(n + 1), son(n + 1);
    int mid = 1, a = 0, b = 0;
    // 不断剪掉叶子 u，剩下的唯一邻居 p 当它的父亲。
    // 剪完后 p 也成了叶子，就接着剪 p。
    for (int i = 1; i <= n; ++i)
      for (int u = i; deg[u] == 1;)
      {
        int p = other[u], w = val[u];
        deg[u] = 0;
        --deg[p];
        other[p] ^= u;
        val[p] ^= w;
        // 换题改这里：d 是从 p 走进 u 的最长路，和 p 之前的最长路拼。
        int d = down[u] + w;
        if (down[p] + d > length)
        {
          length = down[p] + d;
          mid = p, a = son[p], b = u;
        }
        if (d > down[p]) down[p] = d, son[p] = u;
        u = p;
      }
    // 从 mid 往两边走出整条路径。a 这边是倒着的，翻转过来。
    for (; a; a = son[a]) path.push_back(a);
    ranges::reverse(path);
    path.push_back(mid);
    for (; b; b = son[b]) path.push_back(b);
    // 路径上的点，离直径两头分别是 down[u] 和 length - down[u]。
    for (int u : path)
    {
      int r = max(down[u], length - down[u]);
      if (r < radius) radius = r, center.clear();
      if (r == radius) center.push_back(u);
    }
  }
};
#endif
