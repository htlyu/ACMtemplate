#include "tests/test.hpp"
#include "algo/geometry/point.hpp"
#include "algo/geometry/convex_hull.hpp"
#include "algo/geometry/rotating_calipers.hpp"

using P = Point<int>;
using D = Point<double>;

static bool near(double a, double b, double unit)
{
  return abs(a - b) <= 1e-9 * max(unit, max(abs(a), abs(b)));
}
// 枚举每一对点的连线当方向，把所有点投影过去。最优方向一定在里面。
static array<double, 3> brute(const vector<P>& p)
{
  int far = 0;
  double width = inf, area = 1e20;
  for (P a : p)
    for (P b : p)
    {
      P d = b - a;
      if (!d.len2()) continue;
      far = max(far, d.len2());
      int l = inf, r = -inf, low = inf, high = -inf;
      for (P q : p)
      {
        int x = dot(d, q - a), y = cross(d, q - a);
        l = min(l, x), r = max(r, x), low = min(low, y), high = max(high, y);
      }
      double w = r - l, h = high - low;
      width = min(width, h / sqrt((double)d.len2()));
      area = min(area, w * h / d.len2());
    }
  if (!far) return {0, 0, 0};
  return {(double)far, width, area};
}
// size 是坐标范围，误差按它来定。
template <class T>
static void verify(const vector<Point<T>>& p, array<double, 3> w, double size)
{
  auto h = convex_hull(p);
  RotatingCalipers c(h);
  CHECK(near((c.a - c.b).len2(), w[0], size * size));
  CHECK(find(p.begin(), p.end(), c.a) != p.end());
  CHECK(find(p.begin(), p.end(), c.b) != p.end());
  CHECK(near(c.width, w[1], size));
  CHECK(near(c.area, w[2], size * size));
  auto& q = c.rect;
  CHECK(near((q[1] - q[0]).len() * (q[2] - q[1]).len(), w[2], size * size));
  for (int i = 0; i < 4; ++i)
  {
    D a = q[i], b = q[(i + 1) % 4], e = q[(i + 2) % 4];
    CHECK(abs(dot(b - a, e - b)) <= 1e-8 * size * size);
    // 所有点都不能在边的右侧，也就是矩形确实盖住了它们。
    for (auto x : p) CHECK(cross(a, b, D{x.x * 1.0, x.y * 1.0}) >= -1e-8 * size * size);
  }
}

void test()
{
  {
    RotatingCalipers c(vector<P>{{3, 5}});
    CHECK(c.a == P{3, 5} && c.b == c.a && c.width == 0 && c.area == 0);
    for (D q : c.rect) CHECK(q == D{3, 5});
  }
  {
    RotatingCalipers c(convex_hull(vector<P>{{0, 0}, {3, 4}, {0, 0}}));
    CHECK((c.a - c.b).len2() == 25 && c.width == 0 && c.area == 0);
  }
  {
    const int m = 1e9;
    vector<P> p{{-m, -m}, {m, -m}, {m, m}, {-m, m}};
    verify(p, {8e18, 2e9, 4e18}, m);
  }
  stress("geometry_rotating_calipers_small",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 14), lim = rnd(rng, 0, 9), flat = rnd(rng, 0, 9);
           vector<P> p(n);
           for (P& q : p)
           {
             q = {rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
             if (!flat) q.y = 2 * q.x + 1;
           }
           record_case(n, lim, flat);
           auto w = brute(p);
           verify(p, w, 10);
           vector<D> f;
           for (P q : p) f.push_back({q.x * 1.0, q.y * 1.0});
           verify(f, w, 10);
         });
  stress("geometry_rotating_calipers_rotated",
         [](mt19937_64& rng)
         {
           // 转任意角度后是带误差的小数，平行的对边不再严格平行，答案应不变。
           P s{rnd(rng, -9, 9), rnd(rng, -9, 9)}, t{rnd(rng, -9, 9), rnd(rng, -9, 9)};
           // 共线的点转完可能成为极扁的凸包，坐标大时更明显，这时不能越界。
           if (!rnd(rng, 0, 3)) t = s * rnd(rng, -3, 3);
           vector<P> p{{0, 0}, s, t, s + t};
           if (rnd(rng, 0, 1)) p.push_back({rnd(rng, -9, 9), rnd(rng, -9, 9)});
           int k = rnd(rng, 0, 1) ? 1 : 10000;
           for (P& q : p) q = q * k;
           double w = rnd(rng, 0, 1000000) * 1e-5;
           record_case(p[1].x, p[1].y, p[2].x, p[2].y, p.back().x, p.back().y, w);
           vector<D> f;
           for (P q : p)
           {
             D z{q.x * 1.0, q.y * 1.0};
             f.push_back(z * cos(w) + z.rot90() * sin(w));
           }
           verify(f, brute(p), 60 * k);
         });
  stress("geometry_rotating_calipers_large",
         [](mt19937_64& rng)
         {
           // 点贴近圆周，凸包顶点多；半径大时检查乘积不溢出。
           int n = rnd(rng, 3, 30), lim = rnd(rng, 0, 1) ? 1000000000 : 1000;
           vector<P> p(n);
           for (P& q : p)
           {
             double t = rnd(rng, 0, 1000000) * 2e-6 * acos(-1.0);
             q = {(int)(lim * cos(t)), (int)(lim * sin(t))};
           }
           record_case(n, lim);
           verify(p, brute(p), lim);
         });
}
