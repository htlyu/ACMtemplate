#ifndef ACM_TREE_PRUFER
#define ACM_TREE_PRUFER
// 无根树转 Prufer 序列：每次剪掉编号最小的叶子，记下它的邻居。
inline vector<int> prufer_encode(int n, const vector<array<int, 2>>& edges)
{
  // other 是所有邻居编号的异或，只剩一个邻居时它就是那个邻居。
  vector<int> deg(n + 1), other(n + 1), code{0};
  code.reserve(n);
  for (auto [u, v] : edges)
  {
    ++deg[u];
    ++deg[v];
    other[u] ^= v;
    other[v] ^= u;
  }
  // i 从小到大找叶子。剪掉 u 后 p 若成了叶子，且编号比 i 小，
  // 它就是当前最小的叶子，马上接着剪。编号更大的等 i 走到再剪。
  for (int i = 1; i < n; ++i)
    for (int u = i; u <= i && deg[u] == 1;)
    {
      int p = other[u];
      code.push_back(p);
      deg[u] = 0;
      --deg[p];
      other[p] ^= u;
      u = p;
    }
  // 剪最后一条边时记下的一定是 n，不属于序列。
  if (n > 1) code.pop_back();
  return code;
}
// Prufer 序列转回树，返回 n-1 条边。
inline vector<array<int, 2>> prufer_decode(int n, const vector<int>& code)
{
  // 只数有效项，视作末尾还补了一个 n，0 次就是叶子。
  vector<int> left(n + 1);
  for (int i = 1; i <= n - 2; ++i) ++left[code[i]];
  ++left[n];
  vector<array<int, 2>> edges;
  edges.reserve(n);
  // 剪叶子的顺序和上面一样，第 k 个剪掉的叶子连向 code[k]。
  int k = 0;
  for (int i = 1; i < n; ++i)
    for (int u = i; u <= i && left[u] == 0;)
    {
      int p = ++k == n - 1 ? n : code[k];
      edges.push_back({u, p});
      --left[p];
      u = p;
    }
  return edges;
}
#endif
