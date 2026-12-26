#ifndef ACM_DATA_STRUCTURE_DOMINANCE_CHAIN
#define ACM_DATA_STRUCTURE_DOMINANCE_CHAIN
// 选一串点，四个坐标都不下降，求权值和的最大值。
// 每个点依次是 x、y、z、t、权值。
inline optional<int> dominance_chain(vector<array<int, 5>> p)
{
  if (p.empty()) return nullopt;
  // 按 x 排序，x 相同再看 y、z、t。能接在前面的点一定排在前面。
  ranges::sort(p);
  int n = p.size();
  // ts 用来把 t 换成名次 1 到 n，数值相同名次也相同。
  vector<int> ts(n);
  for (int i = 0; i < n; i++) ts[i] = p[i][3];
  ranges::sort(ts);
  // id 是按 x 排好后的下标。a 一直按 id 排，q 用来重排，tmp 归并用。
  struct Node
  {
    int y, z, t, id;
  };
  vector<Node> a(n), q(n), tmp(n);
  for (int i = 0; i < n; i++)
  {
    int t = ranges::lower_bound(ts, p[i][3]) - ts.begin() + 1;
    a[i] = {p[i][1], p[i][2], t, i};
  }
  // dp[i] 先存点 i 前面能接上的最大权值和，0 表示前面不接点。
  // 轮到点 i 时再加上自己的权值，变成以它结尾的最大权值和。
  // bit 是求前缀最大值的树状数组。
  vector<int> dp(n), bit(n + 1);
  // 换题改这里：add 和 ask 决定怎么合并多个前驱。
  auto add = [&](int t, int v)
  {
    // 祖先覆盖这格，一定不比这格小。
    for (; t <= n && bit[t] < v; t += t & -t) bit[t] = v;
  };
  auto ask = [&](int t)
  {
    int s = 0;
    for (; t; t -= t & -t) s = max(s, bit[t]);
    return s;
  };
  auto clear = [&](int t)
  {
    // 所有更新结束后才清空。碰到清过的格子，其上方也已清过。
    for (; t <= n && bit[t]; t += t & -t) bit[t] = 0;
  };
  // 第二层分治。q 的 [l, r) 进来时按 y 排好，出去时按 z 排好。
  // 只用 id < mid 的点去更新 id >= mid 的点，所以 x 不用再管。
  auto cross = [&](auto&& self, int l, int r, int mid) -> void
  {
    if (r - l == 1) return;
    int m = (l + r) / 2, i = l;
    self(self, l, m, mid);
    self(self, m, r, mid);
    // 前半段的 y 不大于后半段。两段都按 z 排好，用双指针扫：
    // z 不超过 q[j] 的点先进树状数组，再查 t 不超过它的最大 dp。
    for (int j = m; j < r; j++)
    {
      int u = q[j].id;
      if (u < mid) continue;
      for (; i < m && q[i].z <= q[j].z; i++)
        if (q[i].id < mid) add(q[i].t, dp[q[i].id]);
      dp[u] = max(dp[u], ask(q[j].t));
    }
    // 只清掉刚才写过的格子，不必重置整个数组。
    while (i-- > l)
      if (q[i].id < mid) clear(q[i].t);
    // 按 z 归并，交给上一层用。
    ranges::merge(q.begin() + l, q.begin() + m, q.begin() + m, q.begin() + r,
                  tmp.begin() + l, {}, &Node::z, &Node::z);
    copy(tmp.begin() + l, tmp.begin() + r, q.begin() + l);
  };
  // 第一层分治：算出下标 [l, r) 内的 dp。
  auto solve = [&](auto&& self, int l, int r) -> void
  {
    if (r - l == 1)
    {
      // 前面的点都已转移完，这时才加上自己的权值。
      dp[l] += p[l][4];
      return;
    }
    int mid = (l + r) / 2;
    // 顺序不能换：先算完左半，再更新右半，最后算右半。
    self(self, l, mid);
    // 必须用稳定排序：y 相同时，左半的点要留在前面。
    copy(a.begin() + l, a.begin() + r, q.begin() + l);
    ranges::stable_sort(q.begin() + l, q.begin() + r, {}, &Node::y);
    cross(cross, l, r, mid);
    self(self, mid, r);
  };
  solve(solve, 0, n);
  return ranges::max(dp);
}
#endif
