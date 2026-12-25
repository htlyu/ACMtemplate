#include "tests/test.hpp"
#include "algo/geometry/point.hpp"
#include "algo/geometry/min_circle.hpp"

using P = Point<double>;

// 枚举两点为直径的圆和三点的外接圆，取盖得住所有点的最小半径。
static double brute(const vector<P>& p, double size)
{
  double best = 1e30;
  auto chk = [&](P c, double r)
  {
    if (r >= best) return;
    for (P q : p)
      if ((q - c).len() > r + 1e-11 * size) return;
    best = r;
  };
  chk(p[0], 0);
  int n = p.size();
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < i; ++j)
    {
      chk((p[i] + p[j]) / 2, (p[i] - p[j]).len() / 2);
      for (int k = 0; k < j; ++k)
      {
        // 以 p[i] 为原点解外接圆的两个方程，不用模板里的求交点。
        P b = p[j] - p[i], e = p[k] - p[i];
        double s = 2 * cross(b, e), u = b.len2(), v = e.len2();
        if (abs(s) <= 1e-12 * size * size) continue;
        P o{(e.y * u - b.y * v) / s, (b.x * v - e.x * u) / s};
        chk(p[i] + o, o.len());
      }
    }
  return best;
}
static void verify(const vector<P>& p, double size)
{
  auto [c, r] = min_circle(p);
  CHECK(abs(r - brute(p, size)) <= 1e-9 * size);
  for (P q : p) CHECK((q - c).len() <= r + 1e-9 * size);
}

void test()
{
  {
    auto [c, r] = min_circle({{3, 5}});
    CHECK(c == P{3, 5} && r == 0);
  }
  {
    auto [c, r] = min_circle({{3, 5}, {3, 5}, {3, 5}});
    CHECK(c == P{3, 5} && r == 0);
  }
  {
    auto [c, r] = min_circle({{0, 0}, {6, 0}, {0, 8}, {1, 1}});
    CHECK((c - P{3, 4}).len() < 1e-9 && abs(r - 5) < 1e-9);
  }
  {
    // 正方形四个角共圆，坐标到 10 亿。
    const double m = 1e9;
    auto [c, r] = min_circle({{m, m}, {-m, m}, {-m, -m}, {m, -m}});
    CHECK(c.len() < 1 && abs(r - m * sqrt(2.0)) < 1);
  }
  {
    // 从左到右排好的点。不打乱顺序会慢到平方级。
    vector<P> p;
    for (int i = 0; i <= 100000; ++i) p.push_back({i * 1.0, 0});
    auto [c, r] = min_circle(p);
    CHECK((c - P{50000, 0}).len() < 1e-6 && abs(r - 50000) < 1e-6);
  }
  stress("geometry_min_circle_small",
         [](mt19937_64& rng)
         {
           // 小整数坐标，常有重合、共线和多点共圆。
           int n = rnd(rng, 1, 14), lim = rnd(rng, 0, 6), kind = rnd(rng, 0, 4);
           vector<P> p(n);
           for (P& q : p)
           {
             q.x = rnd(rng, -lim, lim), q.y = rnd(rng, -lim, lim);
             if (kind == 0) q.y = 2 * q.x + 1;
             if (kind == 1) q.x = 3;
             record_case(q.x, q.y);
           }
           verify(p, 10);
         });
  stress("geometry_min_circle_far",
         [](mt19937_64& rng)
         {
           // 圆很小但离原点很远，还有重复点。误差处理不好会算出 0 除以 0。
           int n = rnd(rng, 1, 14), lim = rnd(rng, 1, 6), kind = rnd(rng, 0, 3);
           P o{rnd(rng, -1000000000, 1000000000) * 1.0,
               rnd(rng, -1000000000, 1000000000) * 1.0};
           vector<P> p(n), q(n);
           for (int i = 0; i < n; ++i)
           {
             p[i].x = rnd(rng, -lim, lim), p[i].y = rnd(rng, -lim, lim);
             if (kind == 0) p[i].y = p[i].x;
             q[i] = p[i] + o;
             record_case(q[i].x, q[i].y);
           }
           // 平移不改变半径。圆心本身要存成 10 亿大小，只能准到约 1e-7。
           auto [c, r] = min_circle(q);
           CHECK(abs(r - brute(p, 10)) <= 1e-8);
           for (P z : q) CHECK((z - c).len() <= r + 1e-6);
         });
  stress("geometry_min_circle_large",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 14), lim = 1LL << rnd(rng, 3, 29);
           vector<P> p(n);
           for (P& q : p) q.x = rnd(rng, -lim, lim), q.y = rnd(rng, -lim, lim);
           record_case(n, lim);
           verify(p, lim);
         });
  stress("geometry_min_circle_arc",
         [](mt19937_64& rng)
         {
           // 点都在同一个圆上，带舍入误差。只取一小段弧时几乎共线。
           int n = rnd(rng, 1, 12), lim = rnd(rng, 1, 1000000), parts = rnd(rng, 3, 24);
           double span = rnd(rng, 0, 3) ? 2 * acos(-1.0) : 1e-3;
           vector<P> p(n);
           for (P& q : p)
           {
             double t = rnd(rng, 0, parts) * span / parts;
             q = {lim * cos(t), lim * sin(t)};
           }
           record_case(n, lim, parts, span);
           verify(p, lim);
         });
  stress("geometry_min_circle_rotated",
         [](mt19937_64& rng)
         {
           // 共线的点转任意角度后，只剩近似共线。
           int n = rnd(rng, 1, 14), lim = rnd(rng, 0, 1000);
           double w = rnd(rng, 0, 1000000) * 1e-5;
           vector<P> p(n);
           for (P& q : p)
           {
             P z{rnd(rng, -lim, lim) * 1.0, 0};
             q = z * cos(w) + z.rot90() * sin(w);
           }
           record_case(n, lim, w);
           verify(p, max(lim, 1LL));
         });
}
