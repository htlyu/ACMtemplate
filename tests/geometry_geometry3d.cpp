#include "tests/test.hpp"
#include "algo/geometry/point.hpp"
#include "algo/geometry/geometry3d.hpp"

using P = Point3<int>;
using D = Point3<double>;
using Faces = vector<array<int, 3>>;

static bool close(double a, double b, double eps = 1e-9)
{
  return abs(a - b) <= eps * max({1.0, abs(a), abs(b)});
}

// 枚举三点定平面，所有点都在一侧就是一个面，再枚举它的边求面积。
// 返回 {6 倍体积, 表面积}。
static pair<int, double> brute(const vector<P>& p)
{
  int n = p.size(), vol = 0;
  double area = 0;
  set<vector<int>> seen;
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < i; ++j)
      for (int k = 0; k < j; ++k)
      {
        P m = cross3(p[i], p[j], p[k]);
        if (m == P{}) continue;
        bool up = false, down = false;
        vector<int> on;
        for (int t = 0; t < n; ++t)
        {
          int h = dot3(m, p[t] - p[i]);
          up |= h > 0, down |= h < 0;
          if (!h) on.push_back(t);
        }
        if (up == down || !seen.insert(on).second) continue;
        // 去掉法向量最长的那一维，投影到坐标平面上。
        int big = max({abs(m.x), abs(m.y), abs(m.z)});
        vector<Point<int>> q;
        for (int t : on)
        {
          if (abs(m.x) == big) q.push_back({p[t].y, p[t].z});
          else if (abs(m.y) == big) q.push_back({p[t].x, p[t].z});
          else q.push_back({p[t].x, p[t].y});
        }
        sort(q.begin(), q.end());
        q.erase(unique(q.begin(), q.end()), q.end());
        // 其他点都在左边、共线的点都夹在中间，这样的有向线段才是边。
        int s = 0;
        for (auto a : q)
          for (auto b : q)
            if (a != b && ranges::all_of(q,
                                         [&](auto c)
                                         {
                                           int h = cross(a, b, c);
                                           return h > 0 || (!h && dot(a - c, b - c) <= 0);
                                         }))
              s += cross(a, b);
        area += s * m.len() / big / 2;
        vol += s * abs(dot3(m, p[0] - p[i])) / big;
      }
  return {vol, area};
}

// 每条有向边恰好出现一次，反向边也在；所有点都不在任何面的外侧。
static void check_surface(const vector<P>& p, const Faces& f)
{
  set<pair<int, int>> e;
  set<int> used;
  for (auto v : f)
  {
    for (int k = 0; k < 3; ++k)
    {
      CHECK(e.insert({v[k], v[(k + 1) % 3]}).second);
      used.insert(v[k]);
    }
    // 坐标到 1e9 时乘积约 1e28，用 i128 检查。
    using W = Point3<i128>;
    auto w = [&](int i) { return W{p[i].x, p[i].y, p[i].z}; };
    W m = cross3(w(v[0]), w(v[1]), w(v[2]));
    CHECK(m != W{});
    for (int i = 0; i < (int)p.size(); ++i) CHECK(dot3(m, w(i) - w(v[0])) <= 0);
  }
  for (auto [a, b] : e) CHECK(e.count({b, a}));
  // 欧拉公式：三角形面数 = 2 × 点数 - 4，说明表面只有一整块。
  if (!f.empty()) CHECK(f.size() + 4 == 2 * used.size());
}

static vector<P> make(mt19937_64& rng, int n, int lim)
{
  int kind = rnd(rng, 0, 7);
  vector<P> p(n);
  for (P& q : p)
  {
    q = {rnd(rng, -lim, lim), rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
    // 共面、共线、大部分点共面、立方体的角。
    if (kind == 0) q.z = q.x + 2 * q.y;
    if (kind == 1) q = {q.x, 2 * q.x, 1 - q.x};
    if (kind == 2 && rnd(rng, 0, 4)) q.z = 0;
    if (kind == 3) q = {q.x > 0, q.y > 0, q.z > 0};
    record_case(q.x, q.y, q.z);
  }
  return p;
}

void test()
{
  {
    // 方向叉积为 (0,0,-1)，夹角很小，但两条直线仍然相交。
    Line3 a{{0, 0, 0}, {100000, 1, 0}}, b{{0, 1, 0}, {100001, 2, 0}};
    CHECK(close(a.dist(b), 0));
    b.a.z = b.b.z = 3;
    CHECK(close(a.dist(b), 3));
  }
  {
    Plane3 a{{1, 1, 1}, {1e-6, 0, 0}}, b{{2, 2, 2}, {0, 1e-6, 0}};
    Line3 l = a.meet(b);
    CHECK(close(l.a.x, 1) && close(l.a.y, 2) && !close(l.a.z, l.b.z));
  }
  {
    // 棱长 2 的立方体，加上面心、棱的中点、中心和重复点。
    vector<P> p;
    for (int i = 0; i < 27; ++i) p.push_back({i / 9, i / 3 % 3, i % 3});
    p.insert(p.end(), p.begin(), p.begin() + 27);
    auto f = hull3(p);
    check_surface(p, f);
    CHECK(hull3_volume6(p, f) == 48 && close(hull3_area(p, f), 24));
  }
  // 点太少、全部重合、共线、共面都没有体积。
  for (int n = 1; n <= 5; ++n)
  {
    vector<P> a(n, P{3, 4, 5}), b(n), c(n);
    for (int i = 0; i < n; ++i) b[i] = {i, i, i}, c[i] = {i, i * i, 7};
    for (auto& p : {a, b, c})
    {
      auto f = hull3(p);
      CHECK(f.empty() && !hull3_volume6(p, f) && !hull3_area(p, f));
    }
  }
  {
    // 坐标绝对值到 50 万，最大的正四面体和立方体。
    const int m = 500000;
    vector<P> p{{m, m, m}, {m, -m, -m}, {-m, m, -m}, {-m, -m, m}};
    CHECK(hull3_volume6(p, hull3(p)) == 16 * m * m * m);
    for (int i = 0; i < 4; ++i) p.push_back(P{} - p[i]);
    auto f = hull3(p);
    check_surface(p, f);
    CHECK(hull3_volume6(p, f) == 48 * m * m * m);
  }
  {
    // 坐标绝对值到 1e9 的立方体，只求面和表面积。
    const int m = 1e9;
    vector<P> p;
    for (int i = 0; i < 27; ++i)
      p.push_back({(i / 9 - 1) * m, (i / 3 % 3 - 1) * m, (i % 3 - 1) * m});
    auto f = hull3(p);
    check_surface(p, f);
    CHECK(close(hull3_area(p, f), 2.4e19));
  }
  {
    // 球面上的点全在凸包上，体积和表面积接近球。
    const double pi = acos(-1.0), r = 1000;
    const int n = 100000;
    vector<D> p(n);
    for (int i = 0; i < n; ++i)
    {
      double z = 1 - (2 * i + 1.0) / n, t = i * pi * (3 - sqrt(5.0)), w = sqrt(1 - z * z);
      p[i] = D{w * cos(t), w * sin(t), z} * r;
    }
    auto f = hull3(p);
    CHECK((int)f.size() == 2 * n - 4);
    CHECK(close(hull3_volume6(p, f) / 6, 4 * pi * r * r * r / 3, 1e-3));
    CHECK(close(hull3_area(p, f), 4 * pi * r * r, 1e-3));
  }
  stress("geometry_geometry3d_hull",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 12), lim = rnd(rng, 0, 5);
           auto p = make(rng, n, lim);
           auto f = hull3(p);
           check_surface(p, f);
           auto [vol, area] = brute(p);
           CHECK(f.empty() == !vol);
           CHECK(hull3_volume6(p, f) == vol && close(hull3_area(p, f), area));
         });
  stress("geometry_geometry3d_hull_large",
         [](mt19937_64& rng)
         {
           // 坐标到 1e9；也有小范围密集的点，很多点共面。
           int n = rnd(rng, 1, 60), lim = rnd(rng, 0, 1) ? 1000000000 : rnd(rng, 1, 5);
           auto p = make(rng, n, lim);
           // 共面和共线的式子会把坐标放大 3 倍，压回范围内。
           if (lim > 9)
             for (P& q : p) q = q / 3;
           check_surface(p, hull3(p));
         });
  stress("geometry_geometry3d_hull_double",
         [](mt19937_64& rng)
         {
           // 整数点放大、旋转、平移后只剩近似共面，结果应和整数版对得上。
           int n = rnd(rng, 1, 60), lim = rnd(rng, 1, 1000);
           auto p = make(rng, n, lim);
           double k = pow(10.0, rnd(rng, -3, 3)), u = rnd(rng, 0, 628) / 100.0,
                  v = rnd(rng, 0, 628) / 100.0;
           D o = D{1.0 * rnd(rng, -lim, lim), 1.0 * rnd(rng, -lim, lim), 1} * k;
           vector<D> q(n);
           for (int i = 0; i < n; ++i)
           {
             D a{p[i].x * k, p[i].y * k, p[i].z * k};
             a = {a.x * cos(u) - a.y * sin(u), a.x * sin(u) + a.y * cos(u), a.z};
             a = {a.x, a.y * cos(v) - a.z * sin(v), a.y * sin(v) + a.z * cos(v)};
             q[i] = a + o;
           }
           auto f = hull3(p), g = hull3(q);
           double size = lim * k * 4;
           CHECK(f.empty() == g.empty());
           double x = hull3_volume6(p, f) * k * k * k, y = hull3_volume6(q, g);
           CHECK(abs(x - y) <= 1e-9 * size * size * size);
           x = hull3_area(p, f) * k * k, y = hull3_area(q, g);
           CHECK(abs(x - y) <= 1e-9 * size * size);
         });
  stress("geometry_geometry3d_hull_noise",
         [](mt19937_64& rng)
         {
           // 立方体表面和内部的点各挪动一点点，模拟只给几位小数的输入。
           // 误差再小也不能把凸包表面折叠或漏掉一块。
           int n = rnd(rng, 0, 80);
           double e = pow(10.0, -rnd(rng, 6, 16)), u = rnd(rng, 0, 628) / 100.0;
           vector<D> p;
           for (int i = 0; i < n + 8; ++i)
           {
             double c[3];
             for (int k = 0; k < 3; ++k) c[k] = i < 8 ? i >> k & 1 : rnd(rng, 0, 4) / 4.0;
             for (double& x : c) x += e * rnd(rng, -9, 9) / 9;
             D q{c[0] * cos(u) - c[1] * sin(u), c[0] * sin(u) + c[1] * cos(u), c[2]};
             p.push_back({q.x, q.y * cos(u) - q.z * sin(u), q.y * sin(u) + q.z * cos(u)});
             record_case(p.back().x, p.back().y, p.back().z);
           }
           shuffle(p.begin(), p.end(), rng);
           auto f = hull3(p);
           CHECK(abs(hull3_volume6(p, f) - 6) < 40 * e + 1e-9);
           CHECK(abs(hull3_area(p, f) - 6) < 40 * e + 1e-9);
         });
  stress("geometry_geometry3d_line_dist",
         [](mt19937_64& rng)
         {
           // 坐标很小或很大的小数，平行线和异面直线都不能判错。
           double k = pow(10.0, rnd(rng, -5, 9));
           auto pt = [&]
           {
             auto x = [&] { return rnd(rng, -1000000, 1000000) * 1e-6 * k; };
             D q{x(), x(), x()};
             record_case(q.x, q.y, q.z);
             return q;
           };
           D a = pt(), b = pt(), c = pt(), d = pt(), u = b - a, v = d - c;
           if (u.len() < k / 10 || v.len() < k / 10) return;
           Line3 l{a, b};
           // 平行线的距离，用平行四边形面积除以底边算。
           double h = cross3(a, b, c).len() / u.len();
           CHECK(abs(l.dist(Line3{c, c + u * 1.7}) - h) < 1e-9 * k);
           D w = cross3(u, v);
           if (w.len() < k * k / 100) return;
           CHECK(abs(l.dist(Line3{c, d}) - abs(dot3(w, c - a)) / w.len()) < 1e-9 * k);
         });
  stress("geometry_geometry3d_line_plane",
         [](mt19937_64& rng)
         {
           int lim = rnd(rng, 1, 20);
           auto pt = [&]
           {
             D q{1.0 * rnd(rng, -lim, lim), 1.0 * rnd(rng, -lim, lim),
                 1.0 * rnd(rng, -lim, lim)};
             record_case(q.x, q.y, q.z);
             return q;
           };
           auto zero = [](double x) { return abs(x) < 1e-6; };
           D a = pt(), b = pt(), c = pt(), d = pt(), p = pt();
           D e = cross3(a, b, c);
           if (a == b || c == d) return;
           Line3 l{a, b}, r{c, d};
           D h = l.proj(p);
           CHECK(zero(dot3(p - h, b - a)) && zero(cross3(a, b, h).len()));
           CHECK(zero(l.dist(p) - (p - h).len()));
           D w = cross3(b - a, d - c);
           if (w == D{})
           {
             CHECK(zero(l.dist(r) - l.dist(c)));
           }
           else
           {
             // 最近的两点连线同时垂直于两条直线。
             D x = l.closest(r), y = r.closest(l);
             CHECK(zero(cross3(a, b, x).len() / (b - a).len()));
             CHECK(zero(cross3(c, d, y).len() / (d - c).len()));
             CHECK(zero(dot3(x - y, b - a)) && zero(dot3(x - y, d - c)));
             CHECK(zero(l.dist(r) - (x - y).len()));
             CHECK(zero(l.dist(r) - abs(dot3(w, c - a)) / w.len()));
           }
           // 平行线。
           CHECK(zero(l.dist(Line3{p, p + (b - a) * 2}) - l.dist(p)));
           if (e == D{}) return;
           Plane3 s{a, e};
           for (D q : {a, b, c}) CHECK(zero(s.dist(q)));
           CHECK(zero(s.dist(a + e) - e.len()));
           h = s.proj(p);
           CHECK(zero(s.dist(h)) && zero(cross3(p - h, e).len() / e.len()));
           CHECK(zero(abs(s.dist(p)) - (p - h).len()));
           if (dot3(e, d - c) != 0)
           {
             D x = s.meet(r);
             CHECK(zero(s.dist(x)) && zero(r.dist(x)));
           }
           D g = cross3(b, d, p);
           if (cross3(e, g) != D{})
           {
             Plane3 t{b, g};
             Line3 x = s.meet(t);
             CHECK(!zero((x.b - x.a).len()));
             for (double k : {0.0, 1.0, -2.0})
             {
               D q = x.at(k);
               CHECK(abs(s.dist(q)) < 1e-6 * (1 + q.len()));
               CHECK(abs(t.dist(q)) < 1e-6 * (1 + q.len()));
             }
           }
         });
}
