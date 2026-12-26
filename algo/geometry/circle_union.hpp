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

#ifndef ACM_GEOMETRY_CIRCLE
#define ACM_GEOMETRY_CIRCLE
// 圆：o 是圆心，r 是半径。
struct Circle
{
  Point<double> o;
  double r = 0;
};

// 直线 ab 与圆的交点，按从 a 到 b 的方向排好。相切给 1 个，相离给空。
vector<Point<double>> circle_line(Circle c, Point<double> a, Point<double> b)
{
  // m 是圆心到直线的垂足，两个交点在它两侧，离它一样远。
  auto m = proj(a, b, c.o), v = b - a;
  double h = (m - c.o).len();
  int k = sgn(c.r - h);
  if (k < 0) return {};
  if (!k) return {m};
  // half 是从 m 走到交点的箭头。它的长度由勾股定理算出：
  // 长度的平方 = r² - h²，写成乘积更准。
  auto half = v * (sqrt((c.r - h) * (c.r + h)) / v.len());
  return {m - half, m + half};
}

// 两个圆的交点。两个时先给从 a 圆心看向 b 圆心右手边的，再给左边的。
vector<Point<double>> circle_cross(Circle a, Circle b)
{
  auto v = b.o - a.o;
  double d = v.len(), sum = a.r + b.r, diff = a.r - b.r;
  // 圆心距大于半径和是相离，小于半径差是内含，相等就是相切。
  int k = min(sgn(sum - d), sgn(d - abs(diff)));
  if (k < 0 || !sgn(d)) return {};
  // m 在圆心连线上，两个交点关于它对称。
  // 它的位置由勾股定理解出：a.r² - am² = b.r² - bm²。
  auto m = a.o + v * ((1 + sum * diff / d / d) / 2);
  if (!k) return {m};
  // 两圆心和一个交点围成三角形，海伦公式由三边求出面积的 4 倍。
  // 除以底边 d 得到高，half 是从 m 走到交点的箭头，长度就是高。
  double area4 = sqrt((sum - d) * (sum + d) * (d - diff) * (d + diff));
  auto half = v.rot90() * (area4 / d / d / 2);
  return {m - half, m + half};
}

// 两个圆的公切线，每条给出它在 a、b 上的切点。b 的半径可以是 0。
vector<array<Point<double>, 2>> circle_tangents(Circle a, Circle b)
{
  vector<array<Point<double>, 2>> res;
  auto v = b.o - a.o;
  double d = v.len();
  // 先求两圆在同侧的外公切线，再把 b 的半径取负，求内公切线。
  for (double r : {b.r, -b.r})
  {
    double t = a.r - r;
    int k = sgn(d - abs(t));
    if (k < 0 || !sgn(d)) break;
    // n 是从圆心指向切点的单位向量，它在连线方向上的长度是 t / d。
    double h = k ? sqrt((d - t) * (d + t)) : 0;
    // 相切时 k 是 0，只有一条。否则 i 取 -1 和 1，两条关于连线对称。
    for (int i = -k; i <= 1; i += 2)
    {
      auto n = (v * t + v.rot90() * (h * i)) / d / d;
      res.push_back({a.o + n * a.r, b.o + n * r});
    }
    // b 是一个点时，两类切线重合，只算一次。
    if (!b.r) break;
  }
  return res;
}

// 过三个点的圆，也就是三角形的外接圆。
Circle circumcircle(Point<double> a, Point<double> b, Point<double> c)
{
  // 把 a 移到原点。o 到三个点一样远，解方程得到下面的式子。
  b = b - a, c = c - a;
  auto o = (b * c.len2() - c * b.len2()).rot90() / (2 * cross(b, c));
  return {a + o, o.len()};
}
// 三角形的内切圆。圆心是三个顶点按对边长度加权的平均，
// 半径是面积的 2 倍除以周长。
Circle incircle(Point<double> a, Point<double> b, Point<double> c)
{
  double x = (b - c).len(), y = (c - a).len(), z = (a - b).len(), s = x + y + z;
  return {(a * x + b * y + c * z) / s, abs(cross(a, b, c)) / s};
}

// 圆与多边形公共部分的面积。顶点逆时针给出时为正，顺时针为负。
double circle_polygon_area(Circle c, const vector<Point<double>>& p)
{
  double tri = 0, arc = 0;
  // 累加从 a 转到 b 的角度，逆时针为正。
  auto turn = [&](auto a, auto b) { arc += atan2(cross(a, b), dot(a, b)); };
  auto a = p.back() - c.o;
  for (auto q : p)
  {
    // 逐条边算圆心与边 ab 围成的三角形。w 是它面积的 2 倍。
    // disc 不大于 0，说明直线 ab 没有穿过圆。
    auto b = q - c.o, v = b - a;
    double l2 = v.len2(), w = cross(a, b), disc = c.r * c.r * l2 - w * w;
    // 从 a 走到 b，全程的 s 到 t 这一段在圆里。先当成没有这一段。
    double s = 1, t = 1;
    if (disc > 0)
    {
      // 垂足在全程的 m 处，两个交点在它前后各 half 处。
      double m = -dot(a, v) / l2, half = sqrt(disc) / l2;
      s = clamp(m - half, 0.0, 1.0), t = clamp(m + half, 0.0, 1.0);
    }
    // 圆里的一段对应三角形，它前后的两段对应扇形。
    tri += w * (t - s);
    if (s > 0) turn(a, a + v * s);
    if (t < 1) turn(a + v * t, b);
    a = b;
  }
  return (tri + arc * c.r * c.r) / 2;
}
#endif

#ifndef ACM_GEOMETRY_CIRCLE_UNION
#define ACM_GEOMETRY_CIRCLE_UNION
// 若干个圆盖住的总面积，重叠的地方只算一次。
double circle_union(vector<Circle> c)
{
  // 大圆排前面，小圆很快就能发现自己被盖住，提前结束。
  sort(c.begin(), c.end(), [](auto& a, auto& b) { return a.r > b.r; });
  // 用 0 到 4 的数代替角度：每个象限占 1，逆时针变大，不用算反三角。
  auto key = [](Point<double> p)
  {
    double t = p.y / (abs(p.x) + abs(p.y));
    if (p.x < 0) return 2 - t;
    return p.y < 0 ? 4 + t : t;
  };
  double sum = 0;
  // 圆 a 的边上被盖住的弧：{起点, 终点}。
  vector<pair<double, double>> arcs;
  for (auto& a : c)
  {
    // 一圈的开头 [0, head] 和末尾 [tail, 4] 已被盖住，能接上的弧都并进来。
    // 接不上的先存进 arcs。
    double head = 0, tail = 4;
    arcs.clear();
    for (auto& b : c)
    {
      auto v = b.o - a.o;
      double d2 = v.len2(), add = a.r + b.r, diff = a.r - b.r;
      // 相离，或者 b 在 a 里面，都盖不到 a 的边。
      // 比较地址就是比先后：两圆一大一小套着时，排在后面的是里面那个。
      // 相同的圆只留最前面的。
      if (d2 >= add * add || (d2 <= diff * diff && &b >= &a)) continue;
      // a 整个在 b 里面，当作一圈都被盖住。
      if (d2 <= diff * diff) head = 4;
      else
      {
        // 从 a 的圆心看，两个交点在方向 m - h 和 m + h 上（只管方向）。
        // a 的边从前者逆时针到后者被 b 盖住。
        auto m = v * (d2 + add * diff);
        auto h = v.rot90() * sqrt((add * add - d2) * (d2 - diff * diff));
        double p = key(m - h), q = key(m + h);
        // 终点比起点小，说明这段弧跨过方向 0，终点多加一圈。
        if (q < p) q += 4;
        // 起点落在末尾那截里，就退一圈，改成接在开头。
        if (p >= tail) p -= 4, q -= 4;
        if (p <= head) head = max(head, q);
        else if (q >= tail) tail = p, head = max(head, q - 4);
        else arcs.push_back({p, q});
      }
      if (head >= tail) break;
    }
    if (head >= tail) continue;

    // 沿着圆弧从方向 0 走到方向 k，圆弧与原点扫过的面积的 2 倍。
    // q 是走完了几个象限，t 是换算出的真正角度（弧度）。
    auto area = [&](double k)
    {
      double q = floor(k), t = q * acos(0) + atan2(k - q, 1 - k + q);
      return a.r * (a.r * t + a.o.x * sin(t) - a.o.y * cos(t));
    };
    arcs.push_back({tail, 4});
    sort(arcs.begin(), arcs.end());
    for (auto [p, q] : arcs)
    {
      // head 到 p 之间没有被盖住，露在外面。
      if (p > head) sum += area(p) - area(head);
      head = max(head, q);
    }
  }
  return sum / 2;
}
#endif
