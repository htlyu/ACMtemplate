#ifndef ACM_DP_TREE_KNAPSACK
#define ACM_DP_TREE_KNAPSACK
// 树上背包：选一个点就必须选它的父亲，求恰好选若干点的最大权和。
inline vector<int> tree_knapsack(const vector<vector<int>>& g, const vector<int>& w,
                                 int k, int root = 1)
{
  int n = ssize(g) - 1;
  k = min(k, n);
  if (!k) return {0};
  // order 按从根到叶的顺序存点，倒着处理就是先孩子后父亲。
  vector<int> fa(n + 1), dep(n + 1), order;
  order.reserve(n);
  order.push_back(root);
  dep[root] = 1;
  for (int i = 0; i < ssize(order); i++)
  {
    int u = order[i];
    // 选深度为 d 的点至少要选 d 个点，比 k 还深的点不用管。
    if (dep[u] == k) break;
    for (int v : g[u])
      if (v != fa[u])
      {
        fa[v] = u;
        dep[v] = dep[u] + 1;
        order.push_back(v);
      }
  }
  // f[u][s]：在 u 的子树里恰好选 s 个点的最大权和，s 为正时必选 u。
  vector<vector<int>> f(n + 1);
  for (int u : order) f[u] = {0, w[u]};
  // 把孩子 v 的表 b 并进父亲的表 a，c 是合并后的新表。
  vector<int> c;
  for (int t = ssize(order) - 1; t; t--)
  {
    int v = order[t];
    auto &a = f[fa[v]], &b = f[v];
    // x 和 y 是父亲这边、孩子那边最多能选几个。
    int x = ssize(a) - 1, y = ssize(b) - 1;
    c = a;
    c.resize(min(k, x + y) + 1, -inf);
    // 孩子那边选 j 个，父亲这边选 i 个。i 从 1 开始，因为父亲必选。
    for (int j = 1; j <= y; j++)
      for (int i = 1; i <= min(x, k - j); i++)
      {
        // 换题改这里：两边合起来怎样更新答案。
        c[i + j] = max(c[i + j], a[i] + b[j]);
      }
    a = c;
    // 孩子的表用完就释放，总内存只有 O(n)。
    b = vector<int>();
  }
  return f[root];
}
#endif
