#ifndef ACM_MISC_RANDOM_DATA
#define ACM_MISC_RANDOM_DATA
// 随机数据生成器：同一个种子，每次运行得到同样的数据。
struct RandomData
{
  mt19937_64 rng;
  explicit RandomData(u64 seed) : rng(seed) {}
  // l 到 r 之间的随机整数，两端都能取到。
  int integer(int l, int r) { return uniform_int_distribution<int>(l, r)(rng); }
  // 长度 n 的数组，有效下标 1 到 n。
  vector<int> sequence(int n, int l, int r)
  {
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = integer(l, r);
    return a;
  }
  // n 个点的树，返回 n-1 条边。
  vector<array<int, 2>> tree(int n)
  {
    vector<array<int, 2>> e(n);
    // 先借用每条边的第一项存点，打乱后就是加入树的顺序。
    for (int i = 0; i < n; ++i) e[i][0] = i + 1;
    ranges::shuffle(e, rng);
    // 每个点从排在它前面的点里随便选一个连上。
    for (int i = 1; i < n; ++i) e[i][1] = e[integer(0, i - 1)][0];
    // 排第一的点是根，它没有往前的边，删掉这一项。
    e.erase(e.begin());
    return e;
  }
  // n 个点 m 条边，没有自环和重边。connected 表示要求连通。
  vector<array<int, 2>> graph(int n, int m, bool connected = false)
  {
    // total 是最多能有多少条边。
    int total = n * (n - 1) / 2;
    vector<array<int, 2>> e;
    // 要求连通就先放一棵树，之后只需补边。
    if (connected) e = tree(n);
    e.reserve(m);
    for (auto& [u, v] : e)
      if (u > v) swap(u, v);
    // 边很多时随机抽容易抽到重复的，改为从没用过的边里挑。
    // 把所有可能的边按 (u,v) 从小到大编号，used 标记已选。
    if (m * 4 > total)
    {
      // 第一项小于 u 的边共 (u-1)*(2n-u)/2 条，编号排在 u 的边前面。
      vector<char> used(total);
      for (auto [u, v] : e) used[(u - 1) * (2 * n - u) / 2 + v - u - 1] = 1;
      // rest 收集没用过的边号，打乱后从末尾取，补够 m 条。
      vector<int> rest;
      rest.reserve(total - e.size());
      for (int i = 0; i < ssize(used); ++i)
        if (!used[i]) rest.push_back(i);
      ranges::shuffle(rest, rng);
      for (int i = e.size(); i < m; ++i) used[rest.back()] = 1, rest.pop_back();
      e.clear();
      // 按同样的顺序数一遍，把选中的边号变回边。
      int k = 0;
      for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
          if (used[k++]) e.push_back({i, j});
    }
    else
    {
      // 边较少时，缺几条就随机抽几条，去掉重复后再补，直到够数。
      ranges::sort(e);
      while (ssize(e) < m)
      {
        int k = e.size();
        for (int i = k; i < m; ++i)
        {
          int u = integer(1, n), v = integer(1, n);
          if (u != v) e.push_back({min(u, v), max(u, v)});
        }
        // 前 k 条本来有序，只排新边再合并，重复的边就会相邻。
        sort(e.begin() + k, e.end());
        inplace_merge(e.begin(), e.begin() + k, e.end());
        e.erase(unique(e.begin(), e.end()), e.end());
      }
    }
    ranges::shuffle(e, rng);
    return e;
  }
  // 给每条边配一个 l 到 r 的随机边权，得到 u、v、w。
  vector<array<int, 3>> weighted(const vector<array<int, 2>>& edges, int l, int r)
  {
    vector<array<int, 3>> a;
    a.reserve(edges.size());
    for (auto [u, v] : edges) a.push_back({u, v, integer(l, r)});
    return a;
  }
};
#endif
