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

#ifndef ACM_GEOMETRY_ANGLE_SWEEP
#define ACM_GEOMETRY_ANGLE_SWEEP
// 站在 o 看其他点，按方向逆时针排好，再用两个指针转一圈来数点。
struct AngleSweep
{
  // v[i] 是从 o 指向某个点的箭头，按极角从小到大。
  vector<Point<int>> v;

  AngleSweep(const vector<Point<int>>& p, Point<int> o)
  {
    for (auto a : p)
      if (a != o) v.push_back(a - o);
    sort(v.begin(), v.end(), angle_less);
  }

  // 从 a 逆时针转到 b 的角度属于哪一档，角度越大档越大：
  // 0 同向，1 锐角，2 直角，3 钝角，4 反向（180 度），5 超过 180 度。
  static int kind(Point<int> a, Point<int> b)
  {
    int s = cross(a, b), c = dot(a, b);
    if (s < 0) return 5;
    if (!s) return c > 0 ? 0 : 4;
    return 2 - sgn(c);
  }

  // c[i]：从 v[i] 起逆时针转，档位不超过 t 的有几个，含 v[i] 自己。
  // 与 v[i] 同向的只数排在它后面的，这样每一对只在一处数到。
  vector<int> window(int t) const
  {
    int n = v.size();
    vector<int> c(n);
    // i 往前走时 j 不会后退。j 到 n 以后接着从 v[0] 数。
    for (int i = 0, j = 0; i < n; ++i)
    {
      for (;; ++j)
      {
        int k = kind(v[i], v[j < n ? j : j - n]);
        // 第二个条件：已经转满一圈，又回到了 v[i] 的方向。
        if (k > t || (j >= n && !k)) break;
      }
      c[i] = j - i;
    }
    return c;
  }
};

// 过 o 画一条直线，某一侧（含线上）最多有几个点。t 传 3 时线上的不算。
int angle_sweep_side(const vector<Point<int>>& p, Point<int> o, int t = 4)
{
  int best = 0;
  for (int c : AngleSweep(p, o).window(t)) best = max(best, c);
  return best;
}

// 任选三个点，返回能组成的锐角、直角、钝角三角形各有几个。
array<int, 3> angle_sweep_triangles(const vector<Point<int>>& p)
{
  // s[t]：在所有顶点处，档位不超过 t 的角有几个，相减得到恰好一档的。
  int s[4] = {};
  for (auto o : p)
  {
    AngleSweep w(p, o);
    for (int t = 0; t < 4; ++t)
      for (int c : w.window(t)) s[t] += c;
  }
  // 直角、钝角三角形各只有一个直角、钝角。每个三角形共有三个角。
  int right = s[2] - s[1], obtuse = s[3] - s[2];
  return {(s[3] - s[0]) / 3 - right - obtuse, right, obtuse};
}
#endif
