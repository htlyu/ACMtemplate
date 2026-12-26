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

#ifndef ACM_DATA_STRUCTURE_OFFLINE_CONNECTIVITY
#define ACM_DATA_STRUCTURE_OFFLINE_CONNECTIVITY
// 时间分治：每条边只在一段时刻存在，依次得到每个时刻的连通情况。
struct OfflineConnectivity
{
  int n, times;
  // 每条边存 {开始时刻, 结束时刻, 端点, 端点}。
  vector<array<int, 4>> edges;

  OfflineConnectivity(int n, int t) : n(n), times(t) {}
  void add(int l, int r, int x, int y)
  {
    if (l <= r) edges.push_back({l, r, x, y});
  }
  // 按时刻 1 到 times 依次调用 visit(时刻, 并查集)。
  void run(auto visit) const { run(RollbackDsu(n), ref(visit), n - 1); }
  // 自定义状态提供 snapshot、unite、rollback，存档号非负。
  // 只有普通连通性在成功合并 n-1 次后可以忽略余边。
  void run(auto&& d, auto visit, int stop = -1) const
  {
    // 处理时刻 L 到 R，e 里是可能用到的边的下标。
    auto solve = [&](auto&& self, int L, int R, const vector<int>& e) -> void
    {
      // 先存档，这一段处理完要退回来。
      int s = d.snapshot();
      // part 存只盖住一部分时刻的边，留给左右两半再判断。
      vector<int> part;
      part.reserve(e.size());
      for (int i : e)
      {
        auto [l, r, x, y] = edges[i];
        // 换题改这里：这条边在整段时刻都存在，把它加进来。
        if (l <= L && R <= r) d.unite(x, y);
        else if (l <= R && L <= r) part.push_back(i);
      }
      // 没有剩下的边，这一段每个时刻的连通情况就都一样。
      // snapshot 是成功合并的次数，到了 n - 1 说明全连通，也不用再分。
      if (part.empty() || d.snapshot() == stop)
        for (int i = L; i <= R; ++i) visit(i, as_const(d));
      else
      {
        int mid = (L + R) / 2;
        self(self, L, mid, part);
        self(self, mid + 1, R, part);
      }
      // 撤销本段加的边，免得影响别的时刻。
      d.rollback(s);
    };
    vector<int> all(edges.size());
    iota(all.begin(), all.end(), 0LL);
    solve(solve, 1, times, all);
  }
};
#endif
