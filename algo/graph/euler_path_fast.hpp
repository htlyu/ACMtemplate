#ifndef ACM_GRAPH_EULER_PATH_FAST
#define ACM_GRAPH_EULER_PATH_FAST
namespace fast
{
// 一笔画：每条边恰好走一次，求走法。
struct EulerPath
{
  // 依次经过的点和边。边号为负表示从输入的终点走向起点。
  vector<int> vertices, edges;
};
inline optional<EulerPath> euler_path(int n, const vector<array<int, 2>>& edges,
                                      bool directed = false, bool circuit = false)
{
  int m = ssize(edges);
  // 没有边：只经过点 1。连点也没有时，两个表都是空的。
  if (!m) return EulerPath{vector<int>(n > 0, 1), {}};
  EulerPath a{vector<int>(m + 1), vector<int>(m)};
  // head[u] 是 u 的第一条还没试过的边，0 表示没有。
  // deg 是出边数减入边数，无向图只用它的奇偶。
  vector<int> head(n + 1), deg(n + 1), rev(directed ? 0 : m + 1);
  // next(e) 是同一起点的下一条边，-e 表示无向边 e 的反方向。
  // 正向边的 next 先借 a.vertices 存，最后再填真正的点。
  auto next = [&](int e) -> int& { return e > 0 ? a.vertices[e] : rev[-e]; };
  for (int i = 1; i <= m; ++i)
  {
    auto [u, v] = edges[i - 1];
    next(i) = exchange(head[u], i);
    if (!directed) next(-i) = exchange(head[v], -i);
    ++deg[u];
    --deg[v];
  }
  // 检查度数并选起点。odd 累计多出来的出边，或奇数度点的个数。
  int u = edges[0][0], odd = 0;
  for (int v = 1; v <= n; ++v)
  {
    int extra = directed ? max<int>(0, deg[v]) : deg[v] & 1;
    if (extra) u = v;
    odd += extra;
  }
  if (odd > (circuit ? 0 : 2 - directed)) return nullopt;
  // a.edges 前 k 格是还没退回的路，从 r 起是已排好的答案。
  int k = 0, r = m;
  while (k || head[u])
  {
    int e = head[u];
    if (e)
    {
      // 取出一条边，把它的 next 改成 m+1，表示已走过。
      head[u] = exchange(next(e), m + 1);
      // 无向边的另一个方向走过了，就跳过。
      if (!directed && next(-e) == m + 1) continue;
      a.edges[k++] = e;
      u = edges[abs(e) - 1][e > 0];
    }
    else
    {
      // 没路可走，退回一步，退掉的边从后往前填进答案。
      e = a.edges[--k];
      a.edges[--r] = e;
      u = edges[abs(e) - 1][e < 0];
    }
  }
  // 没填满，说明有的边从起点走不到。
  if (r) return nullopt;
  // 现在 u 是起点，r 是 0，接着当下标用。逐条填上每条边走到的点。
  a.vertices[0] = u;
  for (int e : a.edges) a.vertices[++r] = edges[abs(e) - 1][e > 0];
  return a;
}
} // namespace fast
#endif
