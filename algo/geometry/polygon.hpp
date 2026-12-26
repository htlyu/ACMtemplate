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

#ifndef ACM_GEOMETRY_POLYGON
#define ACM_GEOMETRY_POLYGON
// 面积的 2 倍，不会出现小数。顶点逆时针给出时为正，顺时针为负。
template <class T> T polygon_area2(const vector<Point<T>>& p)
{
  conditional_t<is_integral_v<T>, i128, T> s = 0;
  // 从 p[0] 连出的线把多边形切成三角形，叉积是三角形面积的 2 倍。
  for (int i = 2; i < ssize(p); ++i) s += cross(p[0], p[i - 1], p[i]);
  return s;
}

// 重心：一块均匀的薄板，用一根手指能顶住的那个点。
template <class T> Point<double> polygon_centroid(const vector<Point<T>>& p)
{
  // c 是各三角形的加权和，s 是分量的总和。
  using W = conditional_t<is_integral_v<T>, i128, double>;
  Point<W> c;
  W s = 0;
  for (int i = 2; i < ssize(p); ++i)
  {
    // 坐标都先减 p[0]，数更小，更准。w 是这个三角形占的分量。
    Point<T> a = p[i - 1] - p[0], b = p[i] - p[0];
    W w = cross(a, b);
    c.x += (a.x + b.x) * w;
    c.y += (a.y + b.y) * w;
    s += w;
  }
  // 三角形重心是三个顶点的平均，所以要除以 3，最后把 p[0] 加回来。
  // 整数点先把原点移回去，避免最后一次加法也发生抵消。
  auto coord = [&](W x, T origin)
  {
    if constexpr (is_integral_v<T>) return double(x + 3 * s * origin) / (3 * s);
    else return double(x / s / 3 + origin);
  };
  return {coord(c.x, p[0].x), coord(c.y, p[0].y)};
}

// q 在多边形外返回 0，在内部返回 1，在边或顶点上返回 2。
template <class T> int in_polygon(const vector<Point<T>>& p, Point<T> q)
{
  int in = 0;
  Point<T> a = p.back();
  for (Point<T> b : p)
  {
    if (on_seg(a, b, q)) return 2;
    // 从 q 向右射出一条线，每穿过一条边，里外就翻转一次。
    // 先看两端是否一上一下。再看这条边是否在 q 的右侧：
    // 边向上走时 q 要在它左边，向下走时 q 要在它右边。
    if ((a.y > q.y) != (b.y > q.y) && (cross(a, b, q) > 0) == (b.y > a.y)) in ^= 1;
    a = b;
  }
  return in;
}
#endif
