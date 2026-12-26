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

#ifndef ACM_GEOMETRY_SEGMENT_INTERSECTION
#define ACM_GEOMETRY_SEGMENT_INTERSECTION
// 找一对相交的线段，返回两个编号（从 0 开始），没有就返回 {-1, -1}。
// touch 为 true 时碰到就算；为 false 时只算在两条线段内部交叉的。
pair<int, int> segment_intersection(vector<array<Point<int>, 2>> s, bool touch = true)
{
  // 线段 i 和 j 算不算相交。换题改这里。
  auto hit = [&](int i, int j)
  {
    int k = seg_cross(s[i][0], s[i][1], s[j][0], s[j][1]);
    return touch ? k > 0 : k == 1;
  };
  // 线段 i 是否在 j 下方。让 i 是先开始的那条，看 j 的左端点在它哪一侧。
  auto below = [&](int i, int j)
  {
    bool first = s[i][0] < s[j][0];
    if (!first) swap(i, j);
    int d = cross(s[i][0], s[i][1], s[j][0]);
    // 左端点正好在 i 上，就改看右端点。
    if (!d) d = cross(s[i][0], s[i][1], s[j][1]);
    return first ? d > 0 : d < 0;
  };

  int n = s.size();
  // 每条线段两件事：在左端点加入，在右端点删除。先左后右、先下后上处理。
  // 同一个点上，touch 为 true 时先加后删，为 false 时先删后加。
  // 这个先后不能换，否则会漏掉相交的线段。
  // 三项依次是：点、同一点上的先后（false 在前）、线段编号。
  vector<tuple<Point<int>, bool, int>> e;
  for (int i = 0; i < n; ++i)
  {
    auto& [l, r] = s[i];
    if (r < l) swap(l, r);
    // 缩成一个点的线段没有内部。
    if (!touch && l == r) continue;
    e.push_back({l, !touch, i});
    e.push_back({r, touch, i});
  }
  sort(e.begin(), e.end());

  // t 从下到上存着扫描线正穿过的线段，at[i] 是线段 i 在 t 里的位置。
  multiset<int, decltype(below)> t(below);
  vector<decltype(t.begin())> at(n);
  // 位置 x 上的线段和紧挨着它的下面一条是否相交。
  auto bad = [&](auto x) { return x != t.begin() && x != t.end() && hit(*prev(x), *x); };
  for (auto [p, late, i] : e)
  {
    // 上面存事件时，左端点的 late 是 !touch，所以不等于 touch 就是加入。
    bool add = late != touch;
    if (add) at[i] = t.insert(i);
    // up 是 i 上面的一条。删掉 i 以后，它原来的上下两条变成相邻的，要查。
    // 加入 i 时，和它相邻的上面一条、下面一条都要查。
    auto up = add ? next(at[i]) : t.erase(at[i]);
    if (bad(up)) return {*prev(up), *up};
    if (add && bad(at[i])) return {*prev(at[i]), i};
  }
  return {-1, -1};
}
#endif
