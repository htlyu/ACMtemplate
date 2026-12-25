#ifndef ACM_TREE_PRIM
#define ACM_TREE_PRIM
// 求稠密图（边很多）最小生成树的总权值，不连通时返回空。
inline optional<int> prim(const vector<vector<int>>& g)
{
  int n = ssize(g) - 1, u = 1;
  // u 是刚加入树的点。a 的 2 到 k 项是还没加入的点，
  // 每项存点号，以及它连到树上最便宜的边权。
  vector<pair<int, int>> a(n + 1);
  for (int i = 2; i <= n; ++i) a[i] = {i, inf};
  int sum = 0;
  for (int k = n; k > 1; --k)
  {
    // p 是本轮最便宜的点在 a 里的位置，w 是它的边权。
    int p = 0, w = inf;
    for (int i = 2; i <= k; ++i)
    {
      auto& [v, d] = a[i];
      // 树里只新增了 u，所以只需再看 u 连过来的边。
      d = min(d, g[u][v]);
      if (d < w) p = i, w = d;
    }
    if (!p) return nullopt;
    sum += w;
    // 选中的点加入树，用最后一项填补它空出的位置。
    u = a[p].first;
    a[p] = a[k];
  }
  return sum;
}
#endif
