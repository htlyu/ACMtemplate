#include "tests/test.hpp"
#include "algo/geometry/point.hpp"
#include "algo/geometry/circle.hpp"
#include "algo/geometry/circle_union.hpp"

static bool near(double a, double b, double eps = 1e-6)
{
  return abs(a - b) < eps;
}

// 在圆的左右端点和所有交点处竖着切开。每一条里各段圆弧不再相交，
// 按高低排好，把盖住的一段段加起来。
static double brute(const vector<Circle>& c)
{
  vector<double> xs;
  for (auto& a : c)
  {
    xs.push_back(a.o.x - a.r), xs.push_back(a.o.x + a.r);
    for (auto& b : c)
    {
      double u = b.o.x - a.o.x, v = b.o.y - a.o.y, d = hypot(u, v);
      if (d > a.r + b.r || d < abs(a.r - b.r) || d == 0) continue;
      double k = (a.r * a.r - b.r * b.r + d * d) / (2 * d);
      double h = sqrt(max(0.0, a.r * a.r - k * k));
      xs.push_back(a.o.x + (u * k - v * h) / d);
      xs.push_back(a.o.x + (u * k + v * h) / d);
    }
  }
  sort(xs.begin(), xs.end());
  double s = 0;
  for (int i = 1; i < (int)xs.size(); ++i)
  {
    double l = xs[i - 1], r = xs[i], m = (l + r) / 2;
    if (r - l < 1e-12) continue;
    // {中线处下端, 上端, 下边界的积分, 上边界的积分}
    vector<array<double, 4>> e;
    for (auto& a : c)
    {
      if (abs(m - a.o.x) >= a.r) continue;
      auto g = [&](double x)
      {
        x = clamp((x - a.o.x) / a.r, -1.0, 1.0);
        return (x * sqrt(1 - x * x) + asin(x)) * a.r * a.r / 2;
      };
      double h = sqrt(a.r * a.r - (m - a.o.x) * (m - a.o.x));
      double arc = g(r) - g(l), base = a.o.y * (r - l);
      e.push_back({a.o.y - h, a.o.y + h, base - arc, base + arc});
    }
    sort(e.begin(), e.end());
    for (int j = 0; j < (int)e.size();)
    {
      auto t = e[j++];
      for (; j < (int)e.size() && e[j][0] <= t[1]; ++j)
        if (e[j][1] > t[1]) t[1] = e[j][1], t[3] = e[j][3];
      s += t[3] - t[2];
    }
  }
  return s;
}

void test()
{
  const double pi = acos(-1);
  CHECK(circle_union({}) == 0);
  CHECK(near(circle_union({{{3, 4}, 2}}), 4 * pi));
  CHECK(near(circle_union({{{3, 4}, 0}}), 0));
  // 完全相同、同心、内切、外切。
  CHECK(near(circle_union({{{3, 4}, 2}, {{3, 4}, 2}, {{3, 4}, 2}}), 4 * pi));
  CHECK(near(circle_union({{{3, 4}, 1}, {{3, 4}, 2}}), 4 * pi));
  CHECK(near(circle_union({{{0, 0}, 3}, {{1, 0}, 2}}), 9 * pi));
  CHECK(near(circle_union({{{0, 0}, 3}, {{5, 0}, 2}}), 13 * pi));
  // 四个圆围出中间一个洞：四个半圆加上边长 2 的正方形。
  vector<Circle> ring{{{1, 0}, 1}, {{0, 1}, 1}, {{-1, 0}, 1}, {{0, -1}, 1}};
  CHECK(near(circle_union(ring), 2 * pi + 4));
  // 大圆边上放很多互不相交的小圆，检查误差：小圆露出的约一半。
  vector<Circle> rim{{{0, 0}, 1000}};
  for (int i = 0; i < 1000; ++i)
    rim.push_back({{1000 * cos(i * pi / 500), 1000 * sin(i * pi / 500)}, 2});
  double k = 2 * asin(0.001), t = acos(0.001);
  double lens = 5e5 * (2 * k - sin(2 * k)) + 2 * (2 * t - sin(2 * t));
  CHECK(near(circle_union(rim), 1e6 * pi + 1000 * (4 * pi - lens), 1e-2));

  stress("geometry_circle_union_grid",
         [](mt19937_64& rng)
         {
           // 小整数坐标，相切、同心、重复、三圆共点都很多。
           int n = rnd(rng, 0, 10), lim = rnd(rng, 0, 7), R = rnd(rng, 1, 5);
           vector<Circle> c(n);
           for (auto& [o, r] : c)
           {
             o = {(double)rnd(rng, -lim, lim), (double)rnd(rng, -lim, lim)};
             r = rnd(rng, 0, R);
             record_case(o.x, o.y, r);
           }
           double s = brute(c);
           CHECK(near(circle_union(c), s));
           shuffle(c.begin(), c.end(), rng);
           CHECK(near(circle_union(c), s));
         });

  stress("geometry_circle_union_real",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 14), R = rnd(rng, 1, 1000);
           double o = rnd(rng, 0, 1) * 10000;
           vector<Circle> c(n);
           for (auto& [p, r] : c)
           {
             p = {o + rnd(rng, 0, 10000) / 13.0, o + rnd(rng, 0, 10000) / 13.0};
             r = rnd(rng, 1, R * 10) / 13.0;
             record_case(p.x, p.y, r);
           }
           CHECK(near(circle_union(c), brute(c), 1e-4));
         });

  stress("geometry_circle_union_close",
         [&](mt19937_64& rng)
         {
           // 圆心和半径只差一点点，总面积应该几乎等于一个圆。
           double k = pow(10.0, -rnd(rng, 7, 16));
           vector<Circle> c(rnd(rng, 1, 8));
           for (auto& [o, r] : c)
           {
             o = {3 + k * rnd(rng, -9, 9), 4 + k * rnd(rng, -9, 9)};
             r = 1 + k * rnd(rng, -3, 3);
             record_case(o.x, o.y, r);
           }
           CHECK(near(circle_union(c), pi, 200 * k + 1e-12));
         });

  stress("geometry_circle_union_far",
         [](mt19937_64& rng)
         {
           // 整体平移到 10⁶ 远，面积不变。
           vector<Circle> c(rnd(rng, 1, 60)), d;
           for (auto& [o, r] : c)
           {
             o = {(double)rnd(rng, -9, 9), (double)rnd(rng, -9, 9)}, r = rnd(rng, 1, 3);
             record_case(o.x, o.y, r);
           }
           d = c;
           for (auto& a : d) a.o = a.o + Point<double>{1e6, -1e6};
           CHECK(near(circle_union(c), brute(c)));
           CHECK(near(circle_union(d), circle_union(c)));
         });
}
