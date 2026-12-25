#ifndef ACM_GRAPH_BIPARTITE_COLORING
#define ACM_GRAPH_BIPARTITE_COLORING
// 给每个点涂 1 或 2，使每条边两端颜色不同。做不到返回空。
inline optional<vector<int>> bipartite_coloring(int n, const vector<array<int, 2>>& edges)
{
  // 所有邻居挨着存：u 的邻居是 to[start[u]] 到 to[start[u+1]-1]。
  // 先数每个点有几个邻居，累加后倒着填，填完 start[u] 正好是开头。
  // 用 32 位存，省内存也更快。
  vector<int32_t> start(n + 2), to(2 * edges.size());
  for (auto [u, v] : edges) ++start[u], ++start[v];
  for (int u = 1; u <= n + 1; ++u) start[u] += start[u - 1];
  for (auto [u, v] : edges)
  {
    to[--start[u]] = v;
    to[--start[v]] = u;
  }

  // color 为 0 表示还没涂。q 是 BFS 的队列。
  vector<int> color(n + 1), q;
  q.reserve(n);
  for (int s = 1; s <= n; ++s)
  {
    if (color[s]) continue;
    // s 是一个新连通块里编号最小的点，涂 1，再往外扩展。
    color[s] = 1;
    q = {s};
    for (int i = 0; i < ssize(q); ++i)
    {
      int u = q[i];
      for (int j = start[u]; j < start[u + 1]; ++j)
      {
        int v = to[j];
        // 换题改这里：邻居没涂就涂另一种颜色，涂过就检查是否矛盾。
        if (!color[v])
        {
          color[v] = 3 - color[u];
          q.push_back(v);
        }
        else if (color[v] == color[u]) return nullopt;
      }
    }
    // 换题改这里：此时 q 里恰好是这个连通块的所有点。
  }
  return color;
}
#endif
