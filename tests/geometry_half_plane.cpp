#include "tests/test.hpp"
#include "algo/geometry/point.hpp"
#include "algo/geometry/half_plane.hpp"

using P = Point<int>;
using D = Point<double>;
using H = HalfPlane<int>;

// 暴力：两两求交点，落在所有半平面里的就是答案的顶点。全程用整数分数。
// 顶点坐标是 (x / d, y / d)，d 为正。返回去重后的顶点。
static vector<D> brute(vector<H> h, int box)
{
  h.push_back({{-box, -box}, {box, -box}});
  h.push_back({{box, -box}, {box, box}});
  h.push_back({{box, box}, {-box, box}});
  h.push_back({{-box, box}, {-box, -box}});
  int n = h.size();
  vector<array<i128, 3>> found;
  // 点代入直线的一般式 A x + B y + C，左侧为正。
  auto eval = [&](const H& u, const array<i128, 3>& p)
  {
    i128 A = u.a.y - u.b.y, B = u.b.x - u.a.x;
    return A * (p[0] - u.a.x * p[2]) + B * (p[1] - u.a.y * p[2]);
  };
  vector<D> res;
  set<pair<int, int>> used;
  for (int i = 0; i < n; ++i)
    for (int j = i + 1; j < n; ++j)
    {
      i128 a = h[i].a.y - h[i].b.y, b = h[i].b.x - h[i].a.x;
      i128 c = h[j].a.y - h[j].b.y, d = h[j].b.x - h[j].a.x;
      i128 e = a * h[i].a.x + b * h[i].a.y, f = c * h[j].a.x + d * h[j].a.y;
      i128 det = a * d - b * c;
      if (!det) continue;
      array<i128, 3> p{e * d - b * f, a * f - e * c, det};
      if (det < 0) p = {-p[0], -p[1], -p[2]};
      bool ok = true;
      for (int k = 0; k < n && ok; ++k) ok = eval(h[k], p) >= 0;
      // 前面有一对线都经过这个点，就是重复的。
      vector<int> on;
      for (int k = 0; k < n && ok; ++k)
        if (!eval(h[k], p)) on.push_back(k);
      for (int x : on)
        for (int y : on) ok &= !used.count({x, y});
      if (!ok) continue;
      used.insert({i, j});
      res.push_back({double((long double)p[0] / p[2]), double((long double)p[1] / p[2])});
    }
  return res;
}
static bool near(D a, D b, double eps)
{
  return abs(a.x - b.x) <= eps && abs(a.y - b.y) <= eps;
}
static double area(const vector<D>& p)
{
  double s = 0;
  for (int i = 2; i < (int)p.size(); ++i) s += cross(p[0], p[i - 1], p[i]);
  return s / 2;
}
// 顶点个数相同、一一对应、逆时针且严格凸。gap 是允许的坐标误差。
static void check_same(const vector<D>& p, const vector<D>& q, double gap, bool convex)
{
  CHECK(p.size() == q.size());
  vector<bool> used(q.size());
  for (D a : p)
  {
    int k = 0;
    while (k < (int)q.size() && (used[k] || !near(a, q[k], gap))) ++k;
    CHECK(k < (int)q.size());
    used[k] = true;
  }
  int n = p.size();
  if (n < 3 || !convex) return;
  for (int i = 0; i < n; ++i)
    for (int k = 2; k < n; ++k) CHECK(cross(p[i], p[(i + 1) % n], p[(i + k) % n]) > 0);
}
// 另一种做法：从正方形开始，每条线切一刀。只用来比较小数的面积。
static double cut_area(const vector<HalfPlane<double>>& h, double box)
{
  vector<D> p{{-box, -box}, {box, -box}, {box, box}, {-box, box}};
  for (auto [a, b] : h)
  {
    vector<D> q;
    for (int i = 0, n = p.size(); i < n; ++i)
    {
      D c = p[i], d = p[(i + 1) % n];
      double s = cross(a, b, c), t = cross(a, b, d);
      if (s >= 0) q.push_back(c);
      if ((s > 0 && t < 0) || (s < 0 && t > 0)) q.push_back(c + (d - c) * (s / (s - t)));
    }
    p = q;
  }
  return area(p);
}

void test()
{
  using V = vector<D>;
  // 没有任何限制，就是整个正方形。
  CHECK(half_plane(vector<H>{}, 5) == V{{5, -5}, {5, 5}, {-5, 5}, {-5, -5}});
  CHECK(half_plane(vector<H>{{{0, 0}, {1, 0}}}).size() == 4);
  // 反向的两条线：中间有空隙、重合、完全错开。
  CHECK(half_plane(vector<H>{{{0, 0}, {1, 0}}, {{1, 2}, {0, 2}}}, 9).size() == 4);
  CHECK(half_plane(vector<H>{{{0, 0}, {1, 0}}, {{1, 0}, {0, 0}}}, 9).size() == 2);
  CHECK(half_plane(vector<H>{{{0, 2}, {1, 2}}, {{1, 0}, {0, 0}}}, 9).empty());
  // 三条线围成空的三角形、一个点、正常的三角形。
  auto three = [](int c)
  { return vector<H>{{{0, 0}, {1, 0}}, {{c, 0}, {c - 1, 1}}, {{0, 1}, {0, 0}}}; };
  CHECK(half_plane(three(-1)).empty());
  CHECK(half_plane(three(0)) == V{{0, 0}});
  check_same(half_plane(three(4)), {{0, 0}, {4, 0}, {0, 4}}, 1e-9, true);
  // 凹多边形的核：U 形没有，L 形有一个正方形。
  auto edges = [](vector<P> p)
  {
    vector<H> h;
    for (int i = 0; i < (int)p.size(); ++i) h.push_back({p[i], p[(i + 1) % p.size()]});
    return h;
  };
  CHECK(
      half_plane(edges({{0, 0}, {3, 0}, {3, 3}, {2, 3}, {2, 1}, {1, 1}, {1, 3}, {0, 3}}))
          .empty());
  check_same(half_plane(edges({{0, 0}, {4, 0}, {4, 1}, {1, 1}, {1, 4}, {0, 4}})),
             {{0, 0}, {1, 0}, {1, 1}, {0, 1}}, 1e-9, true);
  // 抛物线的 4 万条切线全部留下，相邻切线的交点能直接算出来。
  const int R = 20000;
  vector<H> par;
  for (int i = -R; i <= R; ++i) par.push_back({{i, i * i}, {i + 1, i * i + 2 * i}});
  shuffle(par.begin(), par.end(), mt19937_64(1));
  auto big = half_plane(par);
  set<pair<int, int>> s;
  for (D a : big) s.insert({llround(a.x * 2), llround(a.y)});
  for (int i = -R; i < R; ++i) CHECK(s.count({2 * i + 1, i * i + i}));
  // 2R+1 条切线，加上正方形的上边，每条边对应一个顶点。
  CHECK((int)big.size() == 2 * R + 2);

  stress("geometry_half_plane_small",
         [](mt19937_64& rng)
         {
           // 坐标很小，三线共点、同向、反向、退化成点和线段都很多。
           int n = rnd(rng, 0, 9), lim = rnd(rng, 1, 4), box = rnd(rng, 1, 12);
           int mode = rnd(rng, 0, 2);
           vector<H> h;
           while ((int)h.size() < n)
           {
             P a{rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
             P b{rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
             if (a == b) continue;
             // 模式 1 尽量让原点在里面，模式 2 让线都经过原点附近。
             if (mode == 1 && cross(a, b, P{}) < 0) swap(a, b);
             if (mode == 2) b = b - a, a = {rnd(rng, 0, 1), 0}, b = a + b;
             h.push_back({a, b});
             record_case(a.x, a.y, b.x, b.y);
           }
           auto q = brute(h, box);
           auto p = half_plane(h, box);
           check_same(p, q, 1e-9, true);
           // 除以 8 没有误差，所以小数版的面积必须一样。
           vector<HalfPlane<double>> f;
           for (auto [a, b] : h)
             f.push_back({{a.x / 8.0, a.y / 8.0}, {b.x / 8.0, b.y / 8.0}});
           auto g = half_plane(f, box);
           CHECK(abs(area(g) - area(half_plane(h, 8 * box)) / 64) < 1e-9);
         });

  stress("geometry_half_plane_large",
         [](mt19937_64& rng)
         {
           // 坐标到 10⁹，用来检查乘法会不会溢出、方向几乎相同时会不会判错。
           const int M = 1000000000;
           int n = rnd(rng, 1, 14), mode = rnd(rng, 0, 2);
           vector<H> h;
           P o{rnd(rng, -M, M), rnd(rng, -M, M)};
           while ((int)h.size() < n)
           {
             P a{rnd(rng, -M, M), rnd(rng, -M, M)}, b{rnd(rng, -M, M), rnd(rng, -M, M)};
             if (mode == 1) a = {rnd(rng, 0, 1) ? M : -M, rnd(rng, 0, 1) ? M : -M};
             if (mode == 2)
               b = {a.x > 0 ? a.x - M : a.x + M, a.y > 0 ? a.y - M : a.y + M};
             if (mode == 2) b = b + P{rnd(rng, -2, 2), 0};
             b = {clamp(b.x, -M, M), clamp(b.y, -M, M)};
             if (a == b) continue;
             if (rnd(rng, 0, 5) && cross(a, b, o) < 0) swap(a, b);
             h.push_back({a, b});
             record_case(a.x, a.y, b.x, b.y);
           }
           check_same(half_plane(h), brute(h, M), 1e-3, false);
         });

  stress("geometry_half_plane_rotate",
         [](mt19937_64& rng)
         {
           // 小整数的图形整体旋转再平移，面积不变。旋转后平行、反向、三线共点
           // 都带上了误差，检查小数版会不会漏判空集或多算一块。
           int n = rnd(rng, 0, 12), lim = rnd(rng, 1, 4), box = rnd(rng, 1, 6);
           vector<H> h;
           P c{-box, -box};
           for (int i = 0; i < 4; ++i, c = c.rot90()) h.push_back({c, c.rot90()});
           P o{rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
           bool keep = rnd(rng, 0, 1);
           while (n--)
           {
             P a{rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
             P b{rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
             if (a == b) continue;
             if (keep && cross(a, b, o) < 0) swap(a, b);
             h.push_back({a, b});
             // 再放一条平行线，方向相同或相反。
             P d = b - a, e{rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
             if (!keep && !rnd(rng, 0, 2))
               h.push_back({e, e + d * (rnd(rng, 0, 1) ? 1 : -1)});
           }
           for (auto [a, b] : h) record_case(a.x, a.y, b.x, b.y);
           double want = area(half_plane(h, box));
           for (int k = 0; k < 20; ++k)
           {
             double t = rnd(rng, 0, 1000000) * 1e-5, z = rnd(rng, 1, 1000) / 7.0;
             D move{rnd(rng, -9999, 9999) / 7.0, rnd(rng, -9999, 9999) / 7.0};
             auto turned = [&](P p)
             {
               return D{p.x * cos(t) - p.y * sin(t), p.x * sin(t) + p.y * cos(t)} * z +
                      move;
             };
             vector<HalfPlane<double>> f;
             for (auto [a, b] : h) f.push_back({turned(a), turned(b)});
             shuffle(f.begin(), f.end(), rng);
             CHECK(abs(area(half_plane(f, 100000)) / z / z - want) < 1e-6);
           }
         });

  stress("geometry_half_plane_double",
         [](mt19937_64& rng)
         {
           // 小数的凸多边形，每条边换不同的两点重复给几遍，方向会差一点点。
           int n = rnd(rng, 3, 20);
           double r = rnd(rng, 1, 1000), z = rnd(rng, 0, 999) * 1e-3;
           if (rnd(rng, 0, 1)) z = 0;
           D c{rnd(rng, -1000, 1000) / 7.0, rnd(rng, -1000, 1000) / 7.0};
           vector<HalfPlane<double>> h;
           const double pi = acos(-1.0);
           for (int i = 0; i < n; ++i)
             for (int k = rnd(rng, 1, 4); k--;)
             {
               // 有时多转一整圈，让朝正右的方向因误差略微朝下。
               double t = (i + z + rnd(rng, 0, 1) * n) * 2 * pi / n;
               D d{cos(t), sin(t)}, a = c - d.rot90() * r;
               double u = rnd(rng, -1000, 0) / 300.0, v = rnd(rng, 1, 1000) / 300.0;
               h.push_back({a + d * u, a + d * v});
             }
           shuffle(h.begin(), h.end(), rng);
           auto p = half_plane(h, 100000);
           // 外切正 n 边形的面积和周长都有公式。
           double want = n * tan(pi / n) * r * r, len = 0;
           CHECK(abs(area(p) - want) < 1e-6 * want);
           for (int i = 0; i < (int)p.size(); ++i)
             len += (p[i] - p[(i + 1) % p.size()]).len();
           CHECK(abs(len - 2 * want / r) < 1e-6 * len);
           CHECK((int)p.size() == n);
           // 再加几条随机线，和一刀刀切的结果比面积。
           for (int k = rnd(rng, 0, 6); k--;)
           {
             D a = c + D{rnd(rng, -999, 999) * r / 999, rnd(rng, -999, 999) * r / 999};
             D d{rnd(rng, -99, 99) / 9.9, rnd(rng, 1, 99) / 9.9};
             h.push_back({a, a + (rnd(rng, 0, 1) ? d : d * -1)});
           }
           CHECK(abs(area(half_plane(h, 100000)) - cut_area(h, 100000)) < 1e-6 * want);
         });
}
