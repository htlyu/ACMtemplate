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

#ifndef ACM_GEOMETRY_CONVEX_HULL
#define ACM_GEOMETRY_CONVEX_HULL
// 求凸包顶点：从最左（同列取最下）的点出发，逆时针排列，不重复。
// keep 为 true 时，边中间的点也留下。
template <class T> vector<Point<T>> convex_hull(vector<Point<T>> p, bool keep = false)
{
  if (p.empty()) return p;
  // 取左下、右下、右上、左上四个方向最远的点，围成四边形。
  Point<T> e[4] = {p[0], p[0], p[0], p[0]};
  for (Point<T> q : p)
  {
    Point<T> d{-1, -1};
    for (Point<T>& x : e)
    {
      if (dot(q - x, d) > 0) x = q;
      d = d.rot90();
    }
  }
  // 严格在四边形里面的点不可能是答案，排序前先删掉。
  erase_if(p,
           [&](Point<T> q)
           {
             bool in = true;
             for (int i = 0; i < 4; ++i) in &= sgn(cross(e[i], e[(i + 1) % 4], q)) > 0;
             return in;
           });
  sort(p.begin(), p.end());
  p.erase(unique(p.begin(), p.end()), p.end());
  // 小数误差会让同一列的点横坐标差一点点，这样的一列重新按 y 排。
  for (auto l = p.begin(), r = l; l != p.end(); l = r)
  {
    while (r != p.end() && !sgn(r->x - l->x)) ++r;
    sort(l, r, [](Point<T> a, Point<T> b) { return a.y < b.y; });
  }

  // h 的前 k 个是目前的凸包，至少要留下 low 个。
  // 转向不超过 bad 就删中间那点：0 连直走也删，-1 只删右转。
  int n = p.size(), k = 0, low = 1, bad = keep ? -1 : 0;
  vector<Point<T>> h(2 * n);
  // 第一遍从左到右走出下半圈，第二遍从右到左走出上半圈。
  for (int t = 0; t < 2; ++t)
  {
    for (Point<T> q : p)
    {
      // 最后两点到 q 没有向左转，中间那点就不是顶点，删掉。
      while (k > low && sgn(cross(h[k - 2], h[k - 1], q)) <= bad) --k;
      h[k++] = q;
    }
    // 这一圈的终点就是下一圈的起点，先去掉，免得重复。
    // low 保证不会删到上一圈里的点。
    low = k;
    --k;
    reverse(p.begin(), p.end());
  }
  // 只有一个点时 k 是 0；共线又全保留时，回程重复了一遍。
  h.resize(clamp(k, 1LL, n));
  return h;
}

// 以下函数的 h 都是 convex_hull(p) 的结果，keep 必须为 false。

// p 在凸包外返回 0，在内部返回 1，在边或顶点上返回 2。
template <class T> int in_hull(const vector<Point<T>>& h, Point<T> p)
{
  int n = h.size();
  if (n < 3) return on_seg(h[0], h[n - 1], p) ? 2 : 0;
  // 从 h[0] 看，p 必须夹在第一条边和最后一条边之间。
  int s = sgn(cross(h[0], h[1], p)), t = sgn(cross(h[0], h[n - 1], p));
  if (s < 0 || t > 0) return 0;
  // 从 h[0] 连出的线把凸包切成三角形，二分找 p 落在哪一个。
  auto left = [&](Point<T> q) { return sgn(cross(h[0], q, p)) >= 0; };
  auto it = partition_point(h.begin() + 1, h.end() - 1, left);
  int u = sgn(cross(it[-1], it[0], p));
  if (u < 0) return 0;
  // 三个叉积有一个是 0，就说明 p 在边上。
  return s && t && u ? 1 : 2;
}

// 在圈上二分，求最好的点的编号。better(i, j)：点 i 是否比点 j 好。
// 要求绕圈走时，好坏只上升一段、再下降一段。
int hull_best(int n, auto better)
{
  int l = 0, r = n;
  bool up = better(1 % n, 0);
  while (r - l > 1)
  {
    int m = (l + r) / 2;
    // m 不如 0 时看起步方向；否则看 m 处还在不在上升。
    if (better(0, m) ? up : better(m, (m + 1) % n)) r = m;
    else l = m;
  }
  return better(l, r % n) ? l : r % n;
}
// 沿方向 d 最远的顶点编号。
template <class T> int hull_extreme(const vector<Point<T>>& h, Point<T> d)
{
  return hull_best(h.size(), [&](int i, int j) { return dot(h[i] - h[j], d) > 0; });
}
// 从凸包外的点 p 引两条切线，返回切点编号 {a, b}。
// 站在 p 看过去，整个凸包在 a 的左边、b 的右边。
// 用 sgn 是因为小数共线时，误差会让两个点都觉得自己更好。
template <class T> pair<int, int> hull_tangent(const vector<Point<T>>& h, Point<T> p)
{
  int n = h.size();
  return {hull_best(n, [&](int i, int j) { return sgn(cross(p, h[i], h[j])) > 0; }),
          hull_best(n, [&](int i, int j) { return sgn(cross(p, h[i], h[j])) < 0; })};
}
#endif

#ifndef ACM_GEOMETRY_ROTATING_CALIPERS
#define ACM_GEOMETRY_ROTATING_CALIPERS
// 用两把平行的尺子夹着凸包转一圈，一次求出下面几个答案。
// p 是 convex_hull(点集) 的结果。
template <class T> struct RotatingCalipers
{
  // 距离最远的两个点。
  Point<T> a, b;
  // 最小宽度；最小外接矩形的面积和四个角，角按逆时针排列。
  double width = 0, area = 0;
  array<Point<double>, 4> rect;

  RotatingCalipers(vector<Point<T>> p)
  {
    int n = p.size(), k[3] = {};
    a = b = p[0];
    rect.fill({p[0].x * 1.0, p[0].y * 1.0});
    if (n == 1) return;
    // 把凸包再接一遍，绕圈走时编号一直变大，不用取模。
    for (int i = 0; i <= n; ++i) p.push_back(p[i]);
    for (int i = 0; i < n; ++i)
    {
      // 把边 uv 当成矩形的底边，凸包在它左侧。
      Point<T> u = p[i], v = p[i + 1], d = v - u, e = d;
      // 依次找最靠右、最靠上、最靠左的点，e 是正在比较的方向。
      // 底边转动时这三个点只会向前走，所以接着上次的位置找。
      // 最多走一圈回到 u。小数有误差时，这个上限能防止越界。
      int from = i + 1, old = k[1];
      for (int& j : k)
      {
        j = max(j, from);
        while (j < i + n && dot(e, p[j + 1] - p[j]) > 0) ++j;
        from = j;
        e = e.rot90();
      }
      Point<T> r = p[k[0]], t = p[k[1]], l = p[k[2]];

      // 最高点这次走过的点都和 u 比一遍，对边平行时才不会漏掉对角线。
      for (int j = old; j <= k[1]; ++j)
        if ((u - p[j]).len2() > (a - b).len2()) a = u, b = p[j];
      double h = line_dist(u, v, t), w = dot(d, r - l) / d.len();
      if (!i || h < width) width = h;
      // 换题改这里：求周长最小的矩形，把 w * h 换成 w + h。
      double now = w * h;
      if (!i || now < area)
      {
        area = now;
        // 左右两点落到底边所在直线、顶边所在直线上的垂足就是四个角。
        rect = {proj(u, v, l), proj(u, v, r), proj(t, t + d, r), proj(t, t + d, l)};
      }
    }
  }
};
#endif
