#ifndef ACM_DATA_STRUCTURE_OFFLINE_RECTANGLE_SUM
#define ACM_DATA_STRUCTURE_OFFLINE_RECTANGLE_SUM
// 先做完所有矩形加，再回答所有矩形求和。
inline vector<int> offline_rectangle_sum(const vector<array<int, 5>>& updates,
                                         const vector<array<int, 4>>& queries)
{
  // ys 存修改用到的纵坐标，排序去重后用来离散化。
  vector<int> ys;
  ys.reserve(2 * updates.size());
  for (auto& t : updates)
  {
    ys.push_back(t[1] - 1);
    ys.push_back(t[3]);
  }
  ranges::sort(ys);
  ys.erase(unique(ys.begin(), ys.end()), ys.end());
  // 不超过 y 的纵坐标有几个，也就是 y 在树状数组里的位置。
  auto rank = [&](int y) { return ranges::upper_bound(ys, y) - ys.begin(); };
  // 矩形的一条竖边：横坐标 x，纵向从 y1 到 y2，l 和 r 是它们的位置。
  // 左边和下边都已减 1。修改的 v 是要加的数，询问的 v 是 1 或 -1。
  // id 是询问编号，修改用不到。
  struct Edge
  {
    int x, y1, y2, l, r, v, id;
  };
  vector<Edge> add, ask;
  add.reserve(2 * updates.size());
  ask.reserve(2 * queries.size());
  for (auto [x1, y1, x2, y2, v] : updates)
  {
    int l = rank(y1 - 1), r = rank(y2);
    add.push_back({x1 - 1, y1 - 1, y2, l, r, v, 0});
    add.push_back({x2, y1 - 1, y2, l, r, -v, 0});
  }
  for (int i = 0; i < ssize(queries); i++)
  {
    auto [x1, y1, x2, y2] = queries[i];
    int l = rank(y1 - 1), r = rank(y2);
    ask.push_back({x1 - 1, y1 - 1, y2, l, r, -1, i});
    ask.push_back({x2, y1 - 1, y2, l, r, 1, i});
  }
  ranges::sort(add, {}, &Edge::x);
  ranges::sort(ask, {}, &Edge::x);
  // 每格存 v、v*x、v*y、v*x*y 四个和。
  // 坐标和 v 都到 1e9 时，v*x*y 有 1e27，超过 long long，所以用 i128。
  int n = ys.size();
  vector<array<i128, 4>> bit(n + 1);
  // 在 (x,y) 放一个 v：横、纵坐标都比它大的格子全部加 v。
  // i 是 y 在树状数组里的位置。
  auto put = [&](int x, int y, int i, int v)
  {
    i128 vx = (i128)v * x, vy = (i128)v * y, vxy = vx * y;
    for (; i <= n; i += i & -i)
    {
      auto& [s, sx, sy, sxy] = bit[i];
      s += v;
      sx += vx;
      sy += vy;
      sxy += vxy;
    }
  };
  // 点 (X,Y) 及其左下方所有格子的和，i 是 Y 在树状数组里的位置。
  // 把每个 v*(X-x)*(Y-y) 乘开再相加，就是最后一行的式子。
  auto calc = [&](int X, int Y, int i)
  {
    i128 s = 0, sx = 0, sy = 0, sxy = 0;
    for (; i; i -= i & -i)
    {
      auto& [a, b, c, d] = bit[i];
      s += a;
      sx += b;
      sy += c;
      sxy += d;
    }
    return (s * X - sx) * Y - sy * X + sxy;
  };
  // 从左到右扫描。先放好横坐标不超过 x 的修改，再回答询问。
  // 单个前缀和可能超过 long long，相减完才装得下，所以 sum 用 i128。
  vector<i128> sum(queries.size());
  int j = 0;
  for (auto [x, y1, y2, l, r, sign, id] : ask)
  {
    for (; j < ssize(add) && add[j].x <= x; j++)
    {
      auto& e = add[j];
      put(e.x, e.y1, e.l, e.v);
      put(e.x, e.y2, e.r, -e.v);
    }
    sum[id] += sign * (calc(x, y2, r) - calc(x, y1, l));
  }
  // 换题改这里：答案要取模，就在返回前把 sum 的每一项取模。
  return vector<int>(sum.begin(), sum.end());
}
#endif
