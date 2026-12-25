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
