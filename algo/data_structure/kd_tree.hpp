#ifndef ACM_DATA_STRUCTURE_KD_TREE
#define ACM_DATA_STRUCTURE_KD_TREE
// KD 树：D 维空间里的点，查矩形内的点权和、离某处最近的 k 个点。
template <int D> struct KdTree
{
  // 不超过 B 个点就不再分，查询时逐个看更快。
  static const int B = 16;
  // 一个节点管一批点。每一维的坐标都在 lo 到 hi 之间，s 是点权和。
  struct Node
  {
    array<int, D> lo, hi;
    int s;
  };
  // a 每项先放 D 个坐标，再放点权和编号。建树会打乱顺序，
  // 所以用 at[i] 记住编号 i 的点在哪个叶子、现在排在第几个。
  vector<array<int, D + 2>> a;
  vector<array<int, 2>> at;
  vector<Node> t;

  explicit KdTree(const vector<array<int, D + 1>>& p)
      : a(p.size()), at(p.size()), t(4 * p.size() / B + 4)
  {
    int n = p.size();
    for (int i = 0; i < n; ++i)
    {
      ranges::copy(p[i], a[i].begin());
      a[i][D + 1] = i;
    }
    build(1, 0, n, 0);
  }
  // 节点 u 管 a[l] 到 a[r-1]，按第 d 维分给孩子 2u 和 2u+1。
  void build(int u, int l, int r, int d)
  {
    auto& [lo, hi, s] = t[u];
    lo.fill(inf);
    hi.fill(-inf);
    s = 0;
    for (int i = l; i < r; ++i)
    {
      s += a[i][D];
      for (int j = 0; j < D; ++j)
      {
        lo[j] = min(lo[j], a[i][j]);
        hi[j] = max(hi[j], a[i][j]);
      }
    }
    if (r - l <= B)
    {
      for (int i = l; i < r; ++i) at[a[i][D + 1]] = {u, i};
      return;
    }
    // 只把较小的一半放到左边，不用整段排序。
    int m = (l + r) / 2;
    nth_element(a.begin() + l, a.begin() + m, a.begin() + r,
                [&](auto& x, auto& y) { return x[d] < y[d]; });
    build(2 * u, l, m, (d + 1) % D);
    build(2 * u + 1, m, r, (d + 1) % D);
  }

  // 编号 i 的点权加 w。从它所在的叶子走到根，沿途都加。
  void add(int i, int w)
  {
    auto [u, p] = at[i];
    a[p][D] += w;
    for (; u; u /= 2) t[u].s += w;
  }

  // q 先放 D 个下界，再放 D 个上界。边界上的点也算。
  int sum(const array<int, 2 * D>& q) const { return sum(q, 1, 0, a.size()); }
  int sum(const array<int, 2 * D>& q, int u, int l, int r) const
  {
    auto& [lo, hi, s] = t[u];
    // all 表示盒子全在矩形里，这时整批的和直接可用。
    bool all = true;
    for (int j = 0; j < D; ++j)
    {
      if (hi[j] < q[j] || q[j + D] < lo[j]) return 0;
      all &= q[j] <= lo[j] && hi[j] <= q[j + D];
    }
    if (all) return s;
    if (r - l <= B)
    {
      int res = 0;
      for (int i = l; i < r; ++i)
      {
        // 用 & 和乘法代替 if，少了跳转，求和快将近一倍。
        bool ok = true;
        for (int j = 0; j < D; ++j) ok &= (q[j] <= a[i][j]) & (a[i][j] <= q[j + D]);
        res += ok * a[i][D];
      }
      return res;
    }
    int m = (l + r) / 2;
    return sum(q, 2 * u, l, m) + sum(q, 2 * u + 1, m, r);
  }

  // 离 q 最近的 k 个点，由近到远，每项是（距离平方，编号）。
  vector<pair<int, int>> nearest(const array<int, D>& q, int k) const
  {
    // q 到盒子的最短距离的平方。换距离只改这里。
    // x 是第 j 维上差多少，q 在盒子的范围内就是 0。
    auto dist = [&](auto& lo, auto& hi)
    {
      int s = 0;
      for (int j = 0; j < D; ++j)
      {
        int x = max({lo[j] - q[j], q[j] - hi[j], 0LL});
        s += x * x;
      }
      return s;
    };
    // 大根堆，存目前最好的 k 个，h[0] 是其中最差的。
    vector<pair<int, int>> h;
    // e 是 q 到节点 u 的盒子的距离平方。
    auto dfs = [&](auto&& self, int u, int l, int r, int e) -> void
    {
      // 盒子里最近的位置都比第 k 名远，整批跳过。
      if (ssize(h) == k && e > h[0].first) return;
      if (r - l <= B)
      {
        for (int i = l; i < r; ++i)
        {
          // 一个点就是上下界相同的盒子，所以 a[i] 传两遍。
          pair<int, int> c{dist(a[i], a[i]), a[i][D + 1]};
          if (ssize(h) == k)
          {
            if (c > h[0]) continue;
            ranges::pop_heap(h);
            h.pop_back();
          }
          h.push_back(c);
          ranges::push_heap(h);
        }
        return;
      }
      int m = (l + r) / 2, v = 2 * u;
      int x = dist(t[v].lo, t[v].hi), y = dist(t[v + 1].lo, t[v + 1].hi);
      // 先进较近的孩子，早点找到好答案，另一边就更容易跳过。
      if (x <= y)
      {
        self(self, v, l, m, x);
        self(self, v + 1, m, r, y);
      }
      else
      {
        self(self, v + 1, m, r, y);
        self(self, v, l, m, x);
      }
    };
    dfs(dfs, 1, 0, a.size(), 0);
    ranges::sort_heap(h);
    return h;
  }
};
#endif
