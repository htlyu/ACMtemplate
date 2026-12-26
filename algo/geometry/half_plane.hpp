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

#ifndef ACM_GEOMETRY_HALF_PLANE
#define ACM_GEOMETRY_HALF_PLANE
// 半平面：站在 a 看向 b，左手边那一整侧，直线本身也算。
template <class T> struct HalfPlane
{
  Point<T> a, b;
};

// 求所有半平面的公共部分，返回逆时针的顶点，没有公共部分返回空。
// 只在横纵坐标都不超过 box 的正方形里求。
template <class T> vector<Point<double>> half_plane(vector<HalfPlane<T>> h, int box = 1e9)
{
  // 加上正方形的四条边，结果就不会伸到无穷远。
  Point<T> c{T(-box), T(-box)};
  for (int i = 0; i < 4; ++i)
  {
    h.push_back({c, c.rot90()});
    c = c.rot90();
  }
  // 夹角小于 eps 就算同向。整数没有误差，这里会自动变成 0。
  const T eps = 1e-10;
  // 从这里起 b 改存方向，也就是从 a 到原来的 b 的向量。
  for (auto& [a, b] : h)
  {
    b = b - a;
    // 小数方向本该朝正右、却因误差略微朝下时扶正，否则会排到最后。
    if (abs(b.y) <= eps * b.x) b.y = 0;
  }
  // 排序需要严格弱序。同向判定的容差留到排序之后处理。
  stable_sort(h.begin(), h.end(), [](auto& u, auto& v) { return angle_less(u.b, v.b); });

  // u、v 的交点在 w 的哪边：正数在里面，0 在线上，负数在外面。
  // 已通分，不用除法。整数乘积约 6e37，要用 i128；小数乘 1 不变。
  auto side = [](auto& u, auto& v, auto& w)
  {
    return i128(1) * cross(w.b, u.a - w.a) * cross(u.b, v.b) +
           i128(1) * cross(w.b, u.b) * cross(v.a - u.a, v.b);
  };
  // h 的 [l, r] 这一段当双端队列用，存目前围成边界的线。
  int l = 0, r = -1;
  for (auto w : h)
  {
    // 方向相同只留靠里的一条。
    if (r >= 0 && cross(h[r].b, w.b) <= eps * dot(h[r].b, w.b))
    {
      if (cross(h[r].b, w.a - h[r].a) <= 0) continue;
      --r;
    }
    // 队尾或队头的交点被 w 切掉，那条线就没用了。
    // 删掉队头后 w 要接上第二条线，所以还要求从 w 到它是左转。
    while (l < r && side(h[r - 1], h[r], w) < 0) --r;
    while (l < r && cross(w.b, h[l + 1].b) > 0 && side(h[l], h[l + 1], w) < 0) ++l;
    // 相邻两条转了 180 度或更多，说明中间被切空，没有公共部分。
    if (l <= r && cross(h[r].b, w.b) <= 0) return {};
    h[++r] = w;
  }
  // 首尾要接起来：队尾多余的线用队头再切一次。
  while (l < r && side(h[r - 1], h[r], h[l]) < 0) --r;
  if (cross(h[r].b, h[l].b) <= 0) return {};

  vector<Point<double>> p;
  int m = r - l + 1;
  for (int i = 0; i < m; ++i)
  {
    auto &u = h[l + i], &v = h[l + (i + 1) % m], &w = h[l + (i + 2) % m];
    // 三线共点时相邻两个交点相同，只留后一个。全都相同就留一个。
    if (side(u, v, w) != 0 || (i == m - 1 && p.empty()))
      p.push_back(line_cross(u.a, u.a + u.b, v.a, v.a + v.b));
  }
  return p;
}
#endif
