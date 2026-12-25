#ifndef ACM_GRAPH_MATCHING
#define ACM_GRAPH_MATCHING
// 二分图最大匹配：左右两侧配对，每个点最多用一次。
struct BipartiteMatching
{
  // size 是匹配对数，left 和 right 存对方的编号，0 表示没配上。
  int size = 0;
  vector<int> left, right;
  BipartiteMatching(int n, int m, const vector<array<int, 2>>& edges)
      : left(n + 1), right(m + 1)
  {
    // start 先数每个左点有几条边，rows 是有边的左点。
    vector<int> start(n + 2), rows;
    for (auto [u, v] : edges)
    {
      if (!start[u]) rows.push_back(u);
      ++start[u];
      // 先贪心：两端都空着就直接配上。
      if (!left[u] && !right[v]) left[u] = v, right[v] = u, ++size;
    }
    // 匹配数的上限。达到上限就不用再找。
    int bound = min<int>(m, rows.size());
    if (size == bound) return;
    // 把边按左点排好：u 能配的右点是 to[start[u]] 到 to[start[u+1]-1]。
    partial_sum(start.begin(), start.end(), start.begin());
    vector<int> to(edges.size()), d(n + 1), q;
    for (auto [u, v] : edges) to[--start[u]] = v;
    // 每轮先 BFS 分层，再沿层找一批能多配一对的路。
    while (size < bound)
    {
      // d[u] 是左点 u 的层号，用负数记：没配上的左点是 -1，
      // 往后 -2、-3，0 是没到过。q 是 BFS 的队列。
      // 没配上的右点满足 right[v]=0，所以 d[0] 表示走到了空右点。
      // 只重置有边的左点，点多边少时更快。
      q.clear();
      d[0] = 0;
      for (int u : rows)
      {
        d[u] = left[u] ? 0 : -1;
        if (!left[u]) q.push_back(u);
      }
      for (int j = 0; j < ssize(q) && !d[0]; ++j)
      {
        int u = q[j];
        for (int i = start[u]; i < start[u + 1]; ++i)
        {
          // w 是这个右点现在的搭档。
          int w = right[to[i]];
          if (!d[w]) d[w] = d[u] - 1, q.push_back(w);
        }
      }
      // 走不到空右点，已经是最大匹配。
      if (!d[0]) break;
      // 从每个空左点出发 DFS，q 改当栈用，栈里是路上的左点。
      // 左点进栈时，d 从层号换成下一条要试的边。
      // 它不再是负数，和任何层号都不相等，所以不会重复走。
      for (int s : rows)
        if (!left[s])
        {
          q.assign(1, s), d[s] = start[s];
          while (!q.empty())
          {
            int u = q.back(), i = d[u];
            ++d[u];
            // u 的边都试完了，退回上一个左点。
            if (i == start[u + 1]) q.pop_back();
            else
            {
              // w 是 v 的搭档，0 表示 v 还空着。
              // 栈里有几个左点，u 就在第几层。只往下一层走。
              int v = to[i], w = right[v];
              if (d[w] != -ssize(q) - 1) continue;
              if (w) q.push_back(w), d[w] = start[w];
              else
              {
                // 找到空右点，多配一对。从栈顶往回，
                // 每个左点改配新的 v，让出旧的给上一个左点。
                ++size;
                for (int x : q | views::reverse) right[v] = x, swap(left[x], v);
                q.clear();
              }
            }
          }
        }
    }
  }
};
#endif

#ifndef ACM_GRAPH_DAG_COVER
#define ACM_GRAPH_DAG_COVER
// 用最少的路径盖住有向无环图的所有点，每个点只在一条路径里。
inline vector<vector<int>> path_cover(int n, const vector<array<int, 2>>& edges)
{
  // 左边的 u 配右边的 v，表示路径上 u 的下一个点是 v。
  BipartiteMatching f(n, n, edges);
  vector<vector<int>> paths;
  paths.reserve(n - f.size);
  // 没有前一个点的 i 就是路径起点，顺着匹配一直往后走。
  for (int i = 1; i <= n; ++i)
    if (!f.right[i])
    {
      auto& path = paths.emplace_back();
      for (int u = i; u; u = f.left[u]) path.push_back(u);
    }
  return paths;
}
#endif
