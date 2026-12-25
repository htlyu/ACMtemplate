#ifndef ACM_DATA_STRUCTURE_ROLLBACK_DSU_FAST
#define ACM_DATA_STRUCTURE_ROLLBACK_DSU_FAST
namespace fast
{
// 可撤销并查集：能合并，也能按原路退回以前的状态。
struct RollbackDsu
{
  // p[x] 为负：x 是组的代表，-p[x] 是组的大小。
  // p[x] 为正：p[x] 是 x 的上级。
  vector<int> p;
  // 每次成功合并记一条：被并掉的代表，和它原来的 p 值。
  vector<pair<int, int>> st;
  // 连通的点对数，(x, y) 和 (y, x) 算一对，(x, x) 也算一对。
  int pairs;

  RollbackDsu(int n) : p(n + 1, -1), pairs(n) { st.reserve(n); }
  // 这里不能把沿途的点直接挂到代表名下，否则撤销时改不回来。
  int find(int x) const { return p[x] < 0 ? x : find(p[x]); }
  int size(int x) const { return -p[find(x)]; }
  bool same(int x, int y) const { return find(x) == find(y); }
  // 当前成功合并了几次，把它当作存档编号。
  int snapshot() const { return st.size(); }
  bool unite(int x, int y)
  {
    x = find(x);
    y = find(y);
    if (x == y) return false;
    // 存的是负数，值更大说明组更小。让 x 是较大的组。
    if (p[x] > p[y]) swap(x, y);
    // 两个负数相乘，正好是两组大小之积，即新连通的点对数。
    pairs += p[x] * p[y];
    p[x] += p[y];
    // z 是 y 组大小的相反数，撤销时要写回去。
    int z = p[y];
    p[y] = x;
    st.emplace_back(y, z);
    return true;
  }
  // 从最近一次合并开始倒着撤销，直到只剩 t 次。
  void rollback(int t)
  {
    while (snapshot() > t)
    {
      auto [y, z] = st.back();
      st.pop_back();
      // x 是当时吞并 y 的代表，y 恢复成代表。
      int x = p[y];
      p[y] = z;
      // 先还原 x 的大小，再扣掉那次新增的点对数。
      p[x] -= z;
      pairs -= p[x] * z;
    }
  }
};
} // namespace fast
#endif
