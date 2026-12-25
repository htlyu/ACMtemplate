#ifndef ACM_GRAPH_MIN_PLUS_ROW
#define ACM_GRAPH_MIN_PLUS_ROW
// 对每个 j，把 a[j] 更新为 a[j] 和 x + b[j] 中较小的。inf 表示走不到。
inline void min_plus_row(vector<int>& a, const vector<int>& b, int x)
{
  if (x == inf) return;
  // 走不到时候选值取 inf，不会改小 a[j]。这里不用 if 跳过，
  // 因为每个 j 都做同样的事，编译器能一次算几个 j，实测快三成。
  for (int j = 1; j < ssize(b); ++j) a[j] = min(a[j], b[j] == inf ? inf : x + b[j]);
}
#endif

#ifndef ACM_GRAPH_MIN_PLUS
#define ACM_GRAPH_MIN_PLUS
// 返回 min(c, a 接 b)：先按 a 走一段，再按 b 走一段的最小费用。
inline vector<vector<int>> min_plus(const vector<vector<int>>& a,
                                    const vector<vector<int>>& b,
                                    vector<vector<int>> c = {})
{
  if (a.empty() || b.empty()) return {};
  // 没给 c 就全填无穷大，表示还没有任何方案。
  if (c.empty()) c.assign(a.size(), vector<int>(b.back().size(), inf));
  // k 是两段路的接头点。从 k 出发哪也去不了时，整个跳过。
  for (int k = 1; k < ssize(b); ++k)
    if (ranges::min(b[k]) != inf)
      for (int i = 1; i < ssize(a); ++i) min_plus_row(c[i], b[k], a[i][k]);
  return c;
}
#endif
