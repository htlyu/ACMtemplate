#ifndef ACM_GEOMETRY_POINT
#define ACM_GEOMETRY_POINT
// 点，也当向量用（从原点指向这个点的箭头）。T 填 int 或 double。
template <class T> struct Point
{
  T x = 0, y = 0;
  // 自动得到 ==、< 等比较：先比 x，再比 y。
  auto operator<=>(const Point&) const = default;
  Point operator+(Point b) const { return {x + b.x, y + b.y}; }
  Point operator-(Point b) const { return {x - b.x, y - b.y}; }
  // 整数点只能乘整数，乘小数会先丢掉 k 的小数部分。
  Point operator*(T k) const { return {x * k, y * k}; }
  Point operator/(T k) const { return {x / k, y / k}; }
  // 逆时针转 90 度。
  Point rot90() const { return {-y, x}; }
  T len2() const { return x * x + y * y; }
  auto len() const { return sqrt(len2()); }
};

// 符号：负数 -1，零 0，正数 1。绝对值不超过 eps 的小数当成零。
int sgn(auto x, double eps = 1e-9)
{
  return (x > eps) - (x < -eps);
}

template <class T> T dot(Point<T> a, Point<T> b)
{
  return a.x * b.x + a.y * b.y;
}
template <class T> T cross(Point<T> a, Point<T> b)
{
  return a.x * b.y - a.y * b.x;
}
// 站在 a 看向 b：结果为正说明 p 在左边，为负在右边，零则共线。
template <class T> T cross(Point<T> a, Point<T> b, Point<T> p)
{
  return cross(b - a, p - a);
}

// 从 a 向 b 走全程的 t 倍，返回到达的点。整数点也得到小数点。
template <class T, class F> Point<F> point_at(Point<T> a, Point<T> b, F t)
{
  return {a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t};
}
// p 到直线 ab 的垂足。乘 1.0 是为了把整数除法变成小数除法。
template <class T> auto proj(Point<T> a, Point<T> b, Point<T> p)
{
  return point_at(a, b, dot(b - a, p - a) * 1.0 / (b - a).len2());
}
template <class T> auto line_dist(Point<T> a, Point<T> b, Point<T> p)
{
  return abs(cross(a, b, p)) / (b - a).len();
}
template <class T> auto seg_dist(Point<T> a, Point<T> b, Point<T> p)
{
  // 垂足落在 a 外侧或 b 外侧时，最近点就是那个端点。
  if (dot(b - a, p - a) <= 0) return (p - a).len();
  if (dot(a - b, p - b) <= 0) return (p - b).len();
  return line_dist(a, b, p);
}
// p 是否在线段 ab 上，含端点。点积不为正说明 a、b 不在 p 的同一侧。
template <class T> bool on_seg(Point<T> a, Point<T> b, Point<T> p)
{
  return !sgn(cross(a, b, p)) && sgn(dot(a - p, b - p)) <= 0;
}

// 直线 ab 与 cd 的交点。两线平行时没有唯一交点，先判断再调用。
// 交点写成 a + (b - a) * t，它到 c 的向量与 d - c 叉积为 0，解出 t。
template <class T> auto line_cross(Point<T> a, Point<T> b, Point<T> c, Point<T> d)
{
  return point_at(a, b, cross(c - a, d - c) * 1.0 / cross(b - a, d - c));
}
// 线段 ab 与 cd：0 不相交，1 在两条的内部交叉，2 碰到端点或有重叠。
template <class T> int seg_cross(Point<T> a, Point<T> b, Point<T> c, Point<T> d)
{
  // 两条线段的横坐标范围或纵坐标范围不重叠，就不可能相交。
  auto apart = [](T l, T r, T u, T v)
  { return sgn(max(min(l, r), min(u, v)) - min(max(l, r), max(u, v))) > 0; };
  if (apart(a.x, b.x, c.x, d.x) || apart(a.y, b.y, c.y, d.y)) return 0;
  // 为正：对方两个端点在同侧；为负：在两侧；为零：有端点在直线上。
  int s = sgn(cross(a, b, c)) * sgn(cross(a, b, d));
  int t = sgn(cross(c, d, a)) * sgn(cross(c, d, b));
  if (s > 0 || t > 0) return 0;
  return s && t ? 1 : 2;
}

// 按极角排序的比较函数：从 x 轴正方向起，逆时针由小到大。
const auto angle_less = [](auto a, auto b)
{
  // 角度在 [0, 180) 度的算上半边，排在前面。
  auto lower = [](auto p) { return p.y < 0 || (p.y == 0 && p.x < 0); };
  if (lower(a) != lower(b)) return lower(b);
  // 同在半边时夹角小于 180 度，叉积为正就是 a 的角度小。
  // 浮点乘积舍入后相等时，用融合乘加取回各自的舍入残差。
  auto x = a.x * b.y, y = a.y * b.x;
  if constexpr (is_floating_point_v<decltype(x)>)
    if (x == y) return fma(a.x, b.y, -x) > fma(a.y, b.x, -y);
  return x > y;
};
#endif

#ifndef ACM_GEOMETRY_DELAUNAY
#define ACM_GEOMETRY_DELAUNAY
// Delaunay 三角剖分：把点连成一张三角形网，每个三角形的外接圆内没有别的点。
struct Delaunay
{
  using P = Point<int>;
  // 一条线存成 e 和 e^1 两条方向相反的有向边。to 是终点，-1 表示没在用。
  // nx、pv 是同一起点的边里，逆时针、顺时针转到的下一条。
  // 用 32 位存，省内存也更快。
  struct Edge
  {
    int32_t to = -1, nx, pv;
  };
  // p 存去重后的坐标和原编号，spare 存空闲的边号。
  vector<pair<P, int>> p;
  vector<Edge> g;
  vector<int32_t> spare;
  // 答案：剖分里的边，写成原编号。
  vector<pair<int, int>> edges;

  explicit Delaunay(const vector<P>& a)
  {
    for (P x : a) p.push_back({x, ssize(p)});
    sort(p.begin(), p.end());
    // 重合的点只留一个，其余的用长度为 0 的边连上去。
    int k = 0;
    for (auto x : p)
      if (k && x.first == p[k - 1].first) edges.push_back({p[k - 1].second, x.second});
      else p[k++] = x;
    p.resize(k);
    // k 个点的平面图不到 3k 条线，删掉的边号会重复使用，所以够用。
    g.resize(6 * k);
    for (int e = 6 * k; e; e -= 2) spare.push_back(e - 2);
    if (k > 1) build(0, k);
    for (int e = 0; e < 6 * k; e += 2)
      if (g[e].to >= 0) edges.push_back({p[g[e ^ 1].to].second, p[g[e].to].second});
  }

  // 列出所有三角形，三个顶点逆时针。
  vector<array<int, 3>> triangles()
  {
    vector<array<int, 3>> res;
    for (int e = 0; e < ssize(g); ++e)
    {
      if (g[e].to < 0) continue;
      int f = turn(e), u = g[e ^ 1].to, v = g[e].to, w = g[f].to;
      // 走三步回到起点才是三角形。u 最小保证只记一次，叉积排除最外圈。
      if (u < v && u < w && g[turn(f)].to == u && cross(at(e ^ 1), at(e), at(f)) > 0)
        res.push_back({p[u].second, p[v].second, p[w].second});
    }
    return res;
  }

  // 以下是内部函数。at(e) 是 e 的终点坐标，at(e^1) 就是起点坐标。
  P at(int e) { return p[g[e].to].first; }
  // 沿着 e 左边那块区域的边界走，返回 e 的下一条边。
  int turn(int e) { return g[e ^ 1].pv; }
  // 把 e 插到 x 的逆时针下一个位置，两条边起点相同。
  void link(int e, int x)
  {
    int y = g[x].nx;
    g[e].pv = x, g[e].nx = y;
    g[x].nx = g[y].pv = e;
  }
  // 新建一条从 u 到 v 的线，暂时不和别的边相连。
  int add(int u, int v)
  {
    int e = spare.back();
    spare.pop_back();
    g[e].to = v, g[e ^ 1].to = u;
    for (int x : {e, e ^ 1}) g[x].nx = g[x].pv = x;
    return e;
  }
  // 从 a 的终点向 b 的起点连边。a、b 要在同一块区域的边界上。
  int join(int a, int b)
  {
    int e = add(g[a].to, g[b ^ 1].to);
    link(e, turn(a));
    link(e ^ 1, b);
    return e;
  }
  void del(int e)
  {
    for (int x : {e, e ^ 1})
    {
      auto [to, nx, pv] = g[x];
      g[pv].nx = nx, g[nx].pv = pv, g[x].to = -1;
    }
    spare.push_back(min(e, e ^ 1));
  }
  // a、b、c 逆时针，d 是否严格在它们的外接圆里面。
  static bool inside(P a, P b, P c, P d)
  {
    a = a - d, b = b - d, c = c - d;
    // 长度平方再乘叉积，坐标 10 亿时约 1e37，要用 i128。
    i128 x = a.len2(), y = b.len2(), z = c.len2();
    return x * cross(b, c) + y * cross(c, a) + z * cross(a, b) > 0;
  }

  // 剖分 p[l] 到 p[r-1] 这些点，返回最外圈的一条边，外面在它的左边。
  int build(int l, int r)
  {
    auto s = p.begin();
    if (r - l < 4)
    {
      // 两个点连一条线，三个点依次连，不共线再封口。
      sort(s + l, s + r);
      int a = add(l, l + 1);
      if (r - l == 2) return a;
      int b = add(l + 1, l + 2), c = cross(s[l].first, s[l + 1].first, s[l + 2].first);
      link(b, a ^ 1);
      if (c) join(b, a);
      // 三点逆时针时，a 的左边是三角形里面，所以换成反方向的边。
      return c > 0 ? a ^ 1 : a;
    }

    // 沿较长的一边对半切。竖着更长时，相当于把图转 90 度再左右切。
    P lo = s[l].first, hi = lo;
    for (int i = l; i < r; ++i)
    {
      auto [x, y] = s[i].first;
      lo = {min(lo.x, x), min(lo.y, y)}, hi = {max(hi.x, x), max(hi.y, y)};
    }
    bool tall = hi.y - lo.y > hi.x - lo.x;
    auto less = [&](P a, P b) { return tall ? a.rot90() < b.rot90() : a < b; };
    int m = (l + r) / 2;
    nth_element(s + l, s + m, s + r,
                [&](auto& a, auto& b) { return less(a.first, b.first); });
    int left = build(l, m), right = build(m, r);

    // 沿外圈走，让 left 从左半最右的点出发，right 从右半最左的点出发。
    while (less(at(left ^ 1), at(left))) left = turn(left);
    while (less(at(left ^ 1), at(g[left].nx))) left = g[left].nx ^ 1;
    while (less(at(right), at(right ^ 1))) right = turn(right);
    while (less(at(g[right].nx), at(right ^ 1))) right = g[right].nx ^ 1;
    right = g[right].nx;
    // 两边轮流往下挪，找到托住两半的最低连线（下公切线）。
    while (1)
      if (cross(at(left ^ 1), at(left), at(right ^ 1)) > 0) left = turn(left);
      else if (cross(at(right ^ 1), at(right), at(left ^ 1)) < 0) right = g[right ^ 1].nx;
      else break;

    // e 是当前最高的连线，从右半的 a 指向左半的 b，逐条往上缝。
    int e = join(right ^ 1, left);
    while (1)
    {
      // x、y 是左右两边的候选边，终点在 e 上方才能用。
      P a = at(e ^ 1), b = at(e);
      int x = g[e ^ 1].nx, y = g[e].pv;
      bool x_ok = cross(a, b, at(x)) < 0, y_ok = cross(a, b, at(y)) < 0;
      // 候选点的外接圆里有同侧的下一个点，这条旧边就不合格，删掉。
      for (int t = g[x].nx; x_ok && inside(b, a, at(x), at(t)); t = g[x].nx)
        del(x), x = t;
      for (int t = g[y].pv; y_ok && inside(b, a, at(y), at(t)); t = g[y].pv)
        del(y), y = t;
      if (!x_ok && !y_ok) return e ^ 1;
      // 两边都有候选时，选外接圆里不含另一个的。
      if (!x_ok || (y_ok && inside(b, a, at(x), at(y)))) e = join(y, e ^ 1);
      else e = join(e ^ 1, x ^ 1);
    }
  }
};
#endif
