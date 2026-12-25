#ifndef ACM_DATA_STRUCTURE_RECTANGLE_SUM
#define ACM_DATA_STRUCTURE_RECTANGLE_SUM
// 离线求多个矩形内的点权和，边界上的点也算。p 要排序，所以复制一份。
inline vector<int> rectangle_sum(vector<array<int, 3>> p, const vector<array<int, 4>>& q)
{
  // 一次小询问：横坐标不超过 x、纵坐标排名在 l+1 到 r 的点权和。
  // 结果乘 sign（1 或 -1）后加进第 id 个答案。
  struct Query
  {
    int x, l, r, id, sign;
  };
  int n = p.size(), m = q.size();
  // 纵坐标离散化：点按 y 排序，ys 记下全部 y，再把点的 y 换成排名。
  ranges::sort(p, {}, [](auto& t) { return t[1]; });
  vector<int> ys(n);
  for (int i = 0; i < n; i++)
  {
    ys[i] = p[i][1];
    p[i][1] = i + 1;
  }
  // 每个矩形拆成两次小询问：x2 及以左的减去 x1-1 及以左的。
  vector<Query> a;
  a.reserve(2 * m);
  for (int i = 0; i < m; i++)
  {
    auto [x1, y1, x2, y2] = q[i];
    int l = ranges::lower_bound(ys, y1) - ys.begin();
    int r = ranges::upper_bound(ys, y2) - ys.begin();
    a.push_back({x1 - 1, l, r, i, -1});
    a.push_back({x2, l, r, i, 1});
  }
  ranges::sort(p);
  ranges::sort(a, {}, &Query::x);
  // 按纵坐标排名建树状数组。换题改这里：add 是加点，sum 是前缀和。
  vector<int> bit(n + 1), ans(m);
  auto add = [&](int i, int v)
  {
    for (; i <= n; i += i & -i) bit[i] += v;
  };
  auto sum = [&](int i)
  {
    int s = 0;
    for (; i; i -= i & -i) s += bit[i];
    return s;
  };
  // 从左到右扫描。先加入横坐标不超过 x 的点，再回答询问。
  int j = 0;
  for (auto [x, l, r, id, sign] : a)
  {
    for (; j < n && p[j][0] <= x; j++) add(p[j][1], p[j][2]);
    ans[id] += sign * (sum(r) - sum(l));
  }
  return ans;
}
#endif
