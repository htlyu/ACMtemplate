#ifndef ACM_DATA_STRUCTURE_ROLLBACK_DSU_FAST
#define ACM_DATA_STRUCTURE_ROLLBACK_DSU_FAST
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

#ifndef ACM_DATA_STRUCTURE_OFFLINE_CONNECTIVITY_FAST
#define ACM_DATA_STRUCTURE_OFFLINE_CONNECTIVITY_FAST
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
    // 下面会打乱边的顺序，所以用一份副本。
    auto e = edges;
    // 处理时刻 L 到 R。可能还要用的边都在 e 的前 m 条里。
    auto solve = [&](auto&& self, int L, int R, int m) -> void
    {
      // s 是进来时的存档，k 是只盖住一部分时刻的边数。
      int s = d.snapshot(), k = 0;
      for (int i = 0; i < m; ++i)
      {
        auto [l, r, x, y] = e[i];
        // 整段时刻都存在就直接合并。
        // 只存在一部分就换到最前面，留给左右两半再判断。
        if (l <= L && R <= r) d.unite(x, y);
        else if (l <= R && L <= r)
        {
          swap(e[i], e[k]);
          ++k;
        }
      }
      // 左右两半都只需看前 k 条。左半只会打乱它们的顺序，不会弄丢。
      // 只有指定的终止存档可以跳过剩余边。
      // 不用再分时，这一段里每个时刻的连通情况都一样，逐个回答。
      if (k && d.snapshot() != stop)
      {
        int mid = (L + R) / 2;
        self(self, L, mid, k);
        self(self, mid + 1, R, k);
      }
      else
        for (int i = L; i <= R; ++i) visit(i, as_const(d));
      // 撤销本段加的边，免得影响别的时刻。
      d.rollback(s);
    };
    solve(solve, 1, times, e.size());
  }
};
#endif
