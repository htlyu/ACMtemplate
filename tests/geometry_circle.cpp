#include "tests/test.hpp"
#include "algo/geometry/point.hpp"
#include "algo/geometry/circle.hpp"

using P = Point<double>;
using Q = Point<int>;

static bool near(double a, double b, double eps = 1e-6)
{
  return abs(a - b) < eps;
}
static bool same(P a, P b)
{
  return near(a.x, b.x) && near(a.y, b.y);
}
static bool on(Circle c, P p)
{
  return near((p - c.o).len(), c.r);
}

// 整数图形转一个角度、缩放、平移，用来测带误差的小数坐标。
struct Move
{
  P e{1, 0}, o{};
  Move(mt19937_64& rng)
  {
    if (rnd(rng, 0, 1)) return;
    double t = rnd(rng, 0, 1000000) / 1e5, k = rnd(rng, 1, 30) / 7.0;
    e = {k * cos(t), k * sin(t)};
    o = {rnd(rng, -1000, 1000) / 7.0, rnd(rng, -1000, 1000) / 7.0};
  }
  P operator()(Q p) const { return o + e * p.x + e.rot90() * p.y; }
  Circle operator()(Q p, int r) const { return {(*this)(p), r * e.len()}; }
};

// 圆与三角形的公共面积。在所有拐点处竖着切开，每一条里上下边界不变。
static double brute_triangle(Circle c, array<P, 3> t)
{
  vector<double> xs{c.o.x - c.r, c.o.x + c.r};
  double l = inf, r = -inf;
  for (int i = 0; i < 3; ++i)
  {
    P a = t[i], b = t[(i + 1) % 3], v = b - a;
    l = min(l, a.x), r = max(r, a.x);
    xs.push_back(a.x);
    // 解关于 k 的二次方程 |a + v k - o|² = r²。
    double A = v.len2(), B = dot(v, a - c.o), C = (a - c.o).len2() - c.r * c.r;
    if (A == 0 || B * B < A * C) continue;
    double s = sqrt(max(0.0, B * B - A * C));
    for (double k : {(-B - s) / A, (-B + s) / A}) xs.push_back(a.x + v.x * k);
  }
  l = max(l, c.o.x - c.r), r = min(r, c.o.x + c.r);
  sort(xs.begin(), xs.end());
  // 半圆高度 sqrt(r² - x²) 的原函数。
  auto g = [&](double x)
  {
    x = clamp((x - c.o.x) / c.r, -1.0, 1.0);
    return (x * sqrt(1 - x * x) + asin(x)) * c.r * c.r / 2;
  };
  double s = 0;
  for (int i = 1; i < (int)xs.size(); ++i)
  {
    double u = max(l, xs[i - 1]), w = min(r, xs[i]), m = (u + w) / 2;
    if (w - u < 1e-12) continue;
    double h = sqrt(max(0.0, c.r * c.r - (m - c.o.x) * (m - c.o.x)));
    // 每个边界记成 {中线处的高度, 这一条里的积分}。
    double arc = g(w) - g(u), base = c.o.y * (w - u);
    vector<pair<double, double>> e;
    for (int j = 0; j < 3; ++j)
    {
      P a = t[j], b = t[(j + 1) % 3];
      if ((a.x < m) == (b.x < m)) continue;
      double y = a.y + (b.y - a.y) * ((m - a.x) / (b.x - a.x));
      e.push_back({y, y * (w - u)});
    }
    if (e.size() != 2) continue;
    sort(e.begin(), e.end());
    auto lo = max(e[0], {c.o.y - h, base - arc}), hi = min(e[1], {c.o.y + h, base + arc});
    if (lo.first < hi.first) s += hi.second - lo.second;
  }
  return s;
}
static double brute_area(Circle c, const vector<P>& p)
{
  double s = 0;
  for (int i = 2; i < (int)p.size(); ++i)
    s += sgn(cross(p[0], p[i - 1], p[i])) * brute_triangle(c, {p[0], p[i - 1], p[i]});
  return s;
}

void test()
{
  const double pi = acos(-1);
  // 圆心相同没有交点和公切线，包括两个圆完全一样。
  CHECK(circle_cross({{1, 2}, 3}, {{1, 2}, 3}).empty());
  CHECK(circle_tangents({{1, 2}, 3}, {{1, 2}, 3}).empty());
  CHECK(circle_cross({{1, 2}, 3}, {{1, 2}, 1}).empty());
  auto x = circle_cross({{0, 0}, 5}, {{6, 0}, 5});
  CHECK(x.size() == 2 && same(x[0], {3, -4}) && same(x[1], {3, 4}));
  auto y = circle_line({{0, 0}, 5}, {9, 3}, {8, 3});
  CHECK(y.size() == 2 && same(y[0], {4, 3}) && same(y[1], {-4, 3}));
  Circle in = incircle({0, 0}, {4, 0}, {0, 3}),
         out = circumcircle({0, 0}, {4, 0}, {0, 3});
  CHECK(same(in.o, {1, 1}) && near(in.r, 1) && same(out.o, {2, 1.5}) && near(out.r, 2.5));
  // 圆心在顶点、在边上、在里面。
  vector<P> sq{{0, 0}, {4, 0}, {4, 4}, {0, 4}};
  CHECK(near(circle_polygon_area({{0, 0}, 2}, sq), pi));
  CHECK(near(circle_polygon_area({{2, 0}, 2}, sq), 2 * pi));
  CHECK(near(circle_polygon_area({{2, 2}, 2}, sq), 4 * pi));
  CHECK(near(circle_polygon_area({{2, 2}, 9}, sq), 16));
  CHECK(near(circle_polygon_area({{9, 9}, 2}, sq), 0));
  CHECK(near(circle_polygon_area({{2, 2}, 0}, sq), 0));
  CHECK(near(circle_polygon_area({{0, 0}, 2}, {{1, 1}}), 0));

  stress("geometry_circle_line",
         [](mt19937_64& rng)
         {
           int lim = rnd(rng, 1, 30), r = rnd(rng, 1, lim);
           auto get = [&] { return Q{rnd(rng, -lim, lim), rnd(rng, -lim, lim)}; };
           Q o = get(), a = get(), b = get();
           // 三成的情况做成恰好相切。
           if (rnd(rng, 0, 9) < 3) a = {rnd(rng, -lim, lim), o.y + r}, b = {a.x + 1, a.y};
           if (a == b) return;
           record_case(o.x, o.y, r, a.x, a.y, b.x, b.y);
           int w = cross(a, b, o), u = w * w, v = r * r * (b - a).len2();
           Move f(rng);
           P p = f(a), q = f(b);
           auto s = circle_line(f(o, r), p, q);
           CHECK((int)s.size() == (u < v ? 2 : u == v));
           for (P z : s) CHECK(on(f(o, r), z) && near(cross(p, q, z) / (q - p).len(), 0));
           if (s.size() == 2) CHECK(dot(s[1] - s[0], q - p) > 0);
         });

  stress("geometry_circle_pair",
         [](mt19937_64& rng)
         {
           int lim = rnd(rng, 1, 30), r = rnd(rng, 1, lim), t = rnd(rng, 0, lim);
           Q a{rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
           Q b{rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
           int k = rnd(rng, 0, 9);
           if (k < 2) b = {a.x, a.y + r + t};
           if (k == 2) b = {a.x - abs(r - t), a.y};
           record_case(a.x, a.y, r, b.x, b.y, t);
           int d = (b - a).len2(), u = (r + t) * (r + t), v = (r - t) * (r - t);
           Move f(rng);
           Circle A = f(a, r), B = f(b, t);
           P w = B.o - A.o;
           auto s = circle_cross(A, B);
           CHECK((int)s.size() == (!d || d > u || d < v ? 0 : d == u || d == v ? 1 : 2));
           for (P z : s) CHECK(on(A, z) && on(B, z));
           if (s.size() == 2) CHECK(cross(w, s[0] - A.o) < 0 && cross(w, s[1] - A.o) > 0);

           auto g = circle_tangents(A, B);
           int num = !d || d < v ? 0 : d == v ? 1 : d < u ? 2 : d == u ? 3 : 4;
           if (!t) num = min(num, 2LL);
           CHECK((int)g.size() == num);
           for (int i = 0; i < num; ++i)
           {
             auto [p, q] = g[i];
             CHECK(on(A, p) && on(B, q));
             // 半径与切线垂直。两个切点重合时，两条半径在一条直线上。
             P dir = same(p, q) ? (p - A.o).rot90() : q - p;
             CHECK(near(dot(dir, p - A.o), 0, 1e-4) && near(dot(dir, q - B.o), 0, 1e-4));
             // 前两条是外公切线，两个圆心在同侧；后面的在两侧。
             int side = sgn(cross(dir, A.o - p), 1e-4) * sgn(cross(dir, B.o - p), 1e-4);
             if (t) CHECK(side == (i < 2 ? 1 : -1));
             for (int j = 0; j < i; ++j) CHECK(!same(p, g[j][0]));
           }
         });

  stress("geometry_circle_triangle",
         [](mt19937_64& rng)
         {
           int lim = rnd(rng, 1, 30);
           auto get = [&] { return Q{rnd(rng, -lim, lim), rnd(rng, -lim, lim)}; };
           Q a = get(), b = get(), c = get();
           if (!cross(a, b, c)) return;
           record_case(a.x, a.y, b.x, b.y, c.x, c.y);
           Move f(rng);
           array<P, 3> t{f(a), f(b), f(c)};
           Circle in = incircle(t[0], t[1], t[2]), out = circumcircle(t[0], t[1], t[2]);
           double w = cross(t[0], t[1], t[2]);
           for (int i = 0; i < 3; ++i)
           {
             P u = t[i], v = t[(i + 1) % 3];
             CHECK(on(out, u) && near(line_dist(u, v, in.o), in.r));
             CHECK(cross(u, v, in.o) * w > 0);
           }
         });

  stress("geometry_circle_polygon",
         [&](mt19937_64& rng)
         {
           // 点随便给，会自交、重复、共线。绕了几圈就算几次面积。
           int lim = rnd(rng, 1, 12), n = rnd(rng, 1, 9), r = rnd(rng, 1, lim + 3);
           auto get = [&] { return Q{rnd(rng, -lim, lim), rnd(rng, -lim, lim)}; };
           Move f(rng);
           Q o = get();
           vector<P> p;
           for (int i = 0; i < n; ++i) p.push_back(f(get()));
           if (rnd(rng, 0, 1)) p.push_back(p[0]);
           Circle c = f(o, r);
           double s = circle_polygon_area(c, p);
           record_case(n, s, brute_area(c, p));
           CHECK(near(s, brute_area(c, p), 1e-5));
           reverse(p.begin(), p.end());
           CHECK(near(circle_polygon_area(c, p), -s));
         });

  stress("geometry_circle_big",
         [](mt19937_64& rng)
         {
           // 坐标到 10⁶。用勾股数造出斜着的恰好相切。
           const array<Q, 5> dir{{{3, 4}, {-5, 12}, {15, -8}, {-20, -21}, {1, 0}}};
           Q v = dir[rnd(rng, 0, 4)],
             o{rnd(rng, -500000, 500000), rnd(rng, -500000, 500000)};
           int h = llround(v.len()), lim = 250000 / h;
           int k = rnd(rng, 1, lim), t = rnd(rng, 1, lim), z = rnd(rng, -lim, lim);
           auto f = [](Q p) { return P{(double)p.x, (double)p.y}; };
           Circle c{f(o), (double)k * h}, e{f(o + v * (k + t)), (double)t * h};
           Circle in{f(o + v * (k - t)), (double)t * h};
           record_case(o.x, o.y, v.x, v.y, k, t, z);
           Q p = o + v * k + v.rot90() * z;
           CHECK(circle_line(c, f(p), f(p + v.rot90())).size() == 1);
           CHECK(circle_cross(c, e).size() == 1 && circle_tangents(c, e).size() == 3);
           if (k != t)
             CHECK(circle_cross(c, in).size() == 1 && circle_tangents(c, in).size() == 1);
           // 图形整体放大 10⁵ 倍，重叠面积放大 10¹⁰ 倍。
           vector<P> a, b;
           for (int i = rnd(rng, 1, 8); i--;)
             a.push_back({(double)rnd(rng, -9, 9), (double)rnd(rng, -9, 9)});
           for (P q : a) b.push_back(q * 1e5);
           int r = rnd(rng, 0, 12);
           double s = circle_polygon_area({{1, 2}, (double)r}, a);
           CHECK(near(s, r ? brute_area({{1, 2}, (double)r}, a) : 0, 1e-5));
           CHECK(near(circle_polygon_area({{1e5, 2e5}, r * 1e5}, b) / 1e10, s));
         });
}
