#ifndef ACM_DATA_STRUCTURE_ROLLBACK_DSU
#define ACM_DATA_STRUCTURE_ROLLBACK_DSU
// 可撤销并查集：能合并，也能按原路退回以前的状态。
struct RollbackDsu
{
  // fa[x] 是 x 的上级，代表的上级是自己。
  // siz[x] 是组的大小，只有 x 是代表时才准。
  vector<int> fa, siz;
  // 每次成功合并记下被并掉的代表。
  vector<int> stk;
  // 连通的点对数，(x, y) 和 (y, x) 算一对，(x, x) 也算一对。
  int pairs;

  RollbackDsu(int n) : fa(n + 1), siz(n + 1, 1), pairs(n)
  {
    iota(fa.begin(), fa.end(), 0LL);
    stk.reserve(n);
  }
  // 这里不能把沿途的点直接挂到代表名下，否则撤销时改不回来。
  int find(int x) const
  {
    while (x != fa[x]) x = fa[x];
    return x;
  }
  int size(int x) const { return siz[find(x)]; }
  bool same(int x, int y) const { return find(x) == find(y); }
  // 当前成功合并了几次，把它当作存档编号。
  int snapshot() const { return stk.size(); }
  bool unite(int x, int y)
  {
    x = find(x);
    y = find(y);
    if (x == y) return false;
    // 小组并进大组，让 x 是较大的组。
    if (siz[x] < siz[y]) swap(x, y);
    fa[y] = x;
    // 换题改这里：把 y 组的信息并进 x 组。
    pairs += siz[x] * siz[y];
    siz[x] += siz[y];
    stk.push_back(y);
    return true;
  }
  // 从最近一次合并开始倒着撤销，直到只剩 t 次。
  void rollback(int t)
  {
    while (snapshot() > t)
    {
      int y = stk.back(), x = fa[y];
      stk.pop_back();
      // 换题改这里：和 unite 里的几行反着来，顺序也倒过来。
      siz[x] -= siz[y];
      pairs -= siz[x] * siz[y];
      fa[y] = y;
    }
  }
};
#endif
