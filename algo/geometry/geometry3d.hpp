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

#ifndef ACM_GEOMETRY_GEOMETRY3D
#define ACM_GEOMETRY_GEOMETRY3D
// 三维点，也当向量用（从原点指向这个点的箭头）。T 填 int 或 double。
template <class T> struct Point3
{
  T x = 0, y = 0, z = 0;
  auto operator<=>(const Point3&) const = default;
  Point3 operator+(Point3 b) const { return {x + b.x, y + b.y, z + b.z}; }
  Point3 operator-(Point3 b) const { return {x - b.x, y - b.y, z - b.z}; }
  Point3 operator*(T k) const { return {x * k, y * k, z * k}; }
  Point3 operator/(T k) const { return {x / k, y / k, z / k}; }
  // 先乘 1.0 变成小数。整数叉积的结果很长，直接平方会溢出。
  double len() const { return sqrt(1.0 * x * x + 1.0 * y * y + 1.0 * z * z); }
};
template <class T> T dot3(Point3<T> a, Point3<T> b)
{
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
// 三维叉积是一个向量，同时垂直于 a 和 b，长度是平行四边形的面积。
template <class T> Point3<T> cross3(Point3<T> a, Point3<T> b)
{
  return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
// 平面 abc 的法向量（垂直于平面的箭头）。它指向你时，a、b、c 是逆时针。
template <class T> Point3<T> cross3(Point3<T> a, Point3<T> b, Point3<T> c)
{
  return cross3(b - a, c - a);
}

// 过 a、b 两个不同点的直线。
struct Line3
{
  Point3<double> a, b;
  // 从 a 向 b 走全程的 t 倍。
  Point3<double> at(double t) const { return a + (b - a) * t; }
  // p 到直线的垂足、距离。
  Point3<double> proj(Point3<double> p) const
  {
    return at(dot3(b - a, p - a) / dot3(b - a, b - a));
  }
  double dist(Point3<double> p) const { return (p - proj(p)).len(); }
  // 本直线上离直线 l 最近的点。两线相交时就是交点，不能平行。
  Point3<double> closest(Line3 l) const
  {
    Point3<double> n = cross3(b - a, l.b - l.a);
    return at(dot3(cross3(l.a - a, l.b - l.a), n) / dot3(n, n));
  }
  // 两条直线的距离，平行也可以。
  double dist(Line3 l, double eps = 1e-14) const
  {
    // 夹角正弦不超过 eps 时按平行处理，否则取公垂线上的投影长度。
    auto u = b - a, v = l.b - l.a, w = cross3(u, v);
    double d = w.len();
    if (d <= eps * u.len() * v.len()) return dist(l.a);
    return abs(dot3(w, l.a - a)) / d;
  }
};

// 过点 o、法向量为 n 的平面。
struct Plane3
{
  Point3<double> o, n;
  // p 到平面的距离，带正负：p 在 n 指向的那一侧为正。
  double dist(Point3<double> p) const { return dot3(n, p - o) / n.len(); }
  // p 到平面的垂足。
  Point3<double> proj(Point3<double> p) const
  {
    return p - n * (dot3(n, p - o) / dot3(n, n));
  }
  // 与直线的交点，直线不能平行于平面。
  Point3<double> meet(Line3 l) const
  {
    return l.at(dot3(n, o - l.a) / dot3(n, l.b - l.a));
  }
  // 与另一个平面的交线，两个平面不能平行。
  Line3 meet(Plane3 b) const
  {
    // 交线同时垂直于两个法向量。在本平面内垂直于它走，会碰到平面 b。
    // 用方向直接解参数。极短的方向若先加到 o 上，可能被舍入吃掉。
    auto u = cross3(n, b.n), v = cross3(n, u);
    auto q = o + v * (dot3(b.n, b.o - o) / dot3(b.n, v));
    return {q, q + u / u.len()};
  }
};

// 三维凸包。每个面是三角形，返回它三个顶点的编号，从外面看是逆时针。
// 所有点在同一平面上时返回空表。
template <class T> vector<array<int, 3>> hull3(const vector<Point3<T>>& p)
{
  // 判断内外要把三个坐标差相乘，坐标到 1e9 时约 1e28，要用 i128。
  using P = Point3<i128>;
  // to[k] 是隔着边 v[k] 到 v[k+1] 的邻面，n 是朝外的法向量。
  // out 是归这个面管的外侧点。每个还在外面的点只归一个面管。
  struct Face
  {
    array<int, 3> v, to;
    P n;
    vector<int> out;
    bool dead = false;
  };
  vector<Face> f;
  int n = p.size();
  // id 是 0 到 n-1 所有点号。at[x] 是从点 x 出发的分界边连成的新面。
  vector<int> id(n), at(n);
  iota(id.begin(), id.end(), 0);
  // 在 s 里找让 key 最大的点号。
  auto best = [](const vector<int>& s, auto key)
  { return *ranges::max_element(s, {}, key); };
  // b 离 p[0] 最远。全部点重合时没有体积。
  int b = best(id, [&](int i) { return (p[i] - p[0]).len(); });
  double size = (p[b] - p[0]).len(), scale = 1, eps = 0;
  if (size == 0) return {};
  // g 是把 p[0] 移到原点后的点。小数放大到 1e12 再取整，
  // 后面全是整数运算，判断内外就没有误差。
  if (is_floating_point_v<T>) scale = 1e12 / size, eps = 10;
  vector<P> g;
  for (auto q : p)
  {
    q = q - p[0];
    g.push_back({(int)(q.x * scale), (int)(q.y * scale), (int)(q.z * scale)});
  }
  auto add = [&](int a, int b, int c, array<int, 3> to)
  { f.push_back({{a, b, c}, to, cross3(g[a], g[b], g[c]), {}}); };
  // 为正说明点 q 在面 i 外侧，越大越远。
  auto high = [&](int i, int q) { return dot3(f[i].n, g[q] - g[f[i].v[0]]); };

  // c 离直线最远，d 离平面最远。小数取整后差 10 以内算共线、共面。
  int c = best(id, [&](int i) { return cross3(g[0], g[b], g[i]).len(); });
  if (cross3(g[0], g[b], g[c]).len() <= eps * g[b].len()) return {};
  // 开始时是一张没有厚度的三角形，正反各算一个面。
  add(0, b, c, {1, 1, 1});
  add(0, c, b, {0, 0, 0});
  int d = best(id, [&](int i) { return max(high(0, i), high(1, i)); });
  // s 是 d 所在的那一面。恰好在平面上的点也先交给它。
  int s = high(0, d) < 0;
  if (high(s, d) <= eps * f[0].n.len()) return {};
  for (int q : id) f[high(!s, q) > 0 ? !s : s].out.push_back(q);

  vector<array<int, 3>> rim, ans;
  for (int i = 0; i < ssize(f); ++i)
  {
    if (f[i].dead || f[i].out.empty()) continue;
    // 加入最高的点 q。从面 i 向邻面找，del 是 q 看得见、要删的面。
    // rim 是看得见和看不见的面的分界边：起点、终点、留下的面。
    int q = best(f[i].out, [&](int o) { return high(i, o); }), m = f.size();
    vector<int> del{i};
    f[i].dead = true;
    rim.clear();
    for (int j = 0; j < ssize(del); ++j)
      for (int k = 0; k < 3; ++k)
      {
        Face& x = f[del[j]];
        int t = x.to[k];
        if (f[t].dead) continue;
        if (high(t, q) > 0) f[t].dead = true, del.push_back(t);
        else rim.push_back({x.v[k], x.v[(k + 1) % 3], t});
      }
    // 每条分界边和 q 连成一个新面，编号从 m 开始。
    for (auto [a, b, t] : rim)
    {
      // 留下的面 t 里，这条边是从 b 出发的，改成指向新面。
      at[a] = f.size();
      for (int k = 0; k < 3; ++k)
        if (f[t].v[k] == b) f[t].to[k] = at[a];
      add(a, b, q, {t, 0, 0});
    }
    // 新面之间也互相连好：边 b 到 q 的另一边，是从 b 开始的新面。
    for (int j = m; j < ssize(f); ++j)
    {
      int t = f[j].to[1] = at[f[j].v[1]];
      f[t].to[2] = j;
    }
    // 被删的面管的点改交给新面。没有新面看得见它，就已经在里面了。
    for (int x : del)
      for (int o : exchange(f[x].out, {}))
        for (int j = m; j < ssize(f); ++j)
          if (high(j, o) > 0)
          {
            f[j].out.push_back(o);
            break;
          }
  }
  for (Face& x : f)
    if (!x.dead) ans.push_back(x.v);
  return ans;
}
// 下面的 f 都是 hull3(p) 的结果。
// 凸包表面积。
template <class T>
double hull3_area(const vector<Point3<T>>& p, const vector<array<int, 3>>& f)
{
  double s = 0;
  for (auto [a, b, c] : f) s += cross3(p[a], p[b], p[c]).len() / 2;
  return s;
}
// 凸包体积的 6 倍，整数点算出来没有误差。
template <class T>
T hull3_volume6(const vector<Point3<T>>& p, const vector<array<int, 3>>& f)
{
  // 从 p[0] 向每个面连线，把凸包切成许多四面体。
  T s = 0;
  for (auto [a, b, c] : f) s += dot3(cross3(p[a], p[b], p[c]), p[a] - p[0]);
  return s;
}
#endif
