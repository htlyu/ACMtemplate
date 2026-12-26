#ifndef ACM_DATA_STRUCTURE_ROLLBACK_DSU
#define ACM_DATA_STRUCTURE_ROLLBACK_DSU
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
