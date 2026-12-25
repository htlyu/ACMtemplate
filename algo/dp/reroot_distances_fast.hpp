#ifndef ACM_DP_REROOT_DISTANCES_FAST
#define ACM_DP_REROOT_DISTANCES_FAST
namespace fast
{
// 对每个点 u，求各点到 u 的距离乘点权之和。
inline vector<int> reroot_distances(const vector<vector<int>>& g,
                                    const vector<int>& w = {})
{
  if (g.size() <= 1) return {0};
  // q 按从根到叶的顺序存 (点, 父亲)，根是 1。
  // 用 32 位存，省内存也更快。
  vector<pair<int32_t, int32_t>> q;
  q.reserve(g.size());
  q.emplace_back(1, 0);
  for (int i = 0; i < ssize(q); i++)
  {
    auto [u, p] = q[i];
    for (int v : g[u])
      if (v != p) q.emplace_back(v, u);
  }
  // 从叶往根：a[u] 是 u 子树的权值和。sum 累加出根的答案。
  vector<int> a(g.size());
  int sum = 0;
  for (auto [u, p] : views::reverse(q))
  {
    a[u] += w.empty() ? 1 : w[u];
    // 父亲是 0 说明 u 是根，已经排在最后一个。
    if (!p) break;
    a[p] += a[u];
    sum += a[u];
  }
  // total 是全树权值和，a[1] 从此改存根的答案。
  int total = exchange(a[1], sum);
  // 从根往叶，跳过根。a[p] 已是答案，a[u] 还是子树权值和，
  // 算完就覆盖。
  for (auto [u, p] : q | views::drop(1)) a[u] = a[p] + total - 2 * a[u];
  return a;
}
} // namespace fast
#endif
