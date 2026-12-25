#ifndef ACM_GRAPH_BIPARTITE_COLORING_FAST
#define ACM_GRAPH_BIPARTITE_COLORING_FAST
namespace fast
{
// 给每个点涂 1 或 2，使每条边两端颜色不同。做不到返回空。
inline optional<vector<int>> bipartite_coloring(int n, const vector<array<int, 2>>& edges)
{
  // 合并阶段，p[x] 大于 n：x 是组的代表，p[x] - n 是组的大小。
  // 否则 p[x] 的绝对值是上级，正号表示与上级同色，负号表示异色。
  vector<int> p(n + 1, n + 1);
  // i 是填颜色时的当前点。小于 i 的点，p 里已经是最终颜色。
  int i = 0;
  // 返回带符号的代表：正号表示 x 与代表同色，负号表示异色。
  auto find = [&](auto&& self, int x) -> int
  {
    int u = abs(x);
    if (u < i || p[u] > n) return x;
    p[u] = self(self, p[u]);
    return x < 0 ? -p[u] : p[u];
  };
  for (auto [u, v] : edges)
  {
    int a = find(find, u), b = find(find, v);
    // 代表和符号都相同，说明两端必须同色，与这条边矛盾。
    if (a == b) return nullopt;
    if (a == -b) continue;
    // x、y 是两组的代表。让 x 是较小的组，挂到 y 下面。
    // 符号要保证 u、v 异色。
    int x = abs(a), y = abs(b);
    if (p[x] > p[y]) swap(x, y);
    p[y] += p[x] - n;
    p[x] = (a < 0) == (b < 0) ? -y : y;
  }
  p[0] = 0;
  // 按编号从小到大，把 p 里的上级关系原地换成颜色。
  for (i = 1; i <= n; ++i)
  {
    int x = find(find, i);
    if (abs(x) >= i)
    {
      // 这组第一次出现：让原代表改认 i 当上级，i 涂 1。
      p[abs(x)] = x < 0 ? -i : i;
      p[i] = 1;
    }
    else p[i] = x < 0 ? 3 - p[-x] : p[x];
  }
  return p;
}
} // namespace fast
#endif
