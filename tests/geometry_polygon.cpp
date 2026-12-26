#include "tests/test.hpp"
#include "algo/geometry/point.hpp"
#include "algo/geometry/polygon.hpp"

using P = Point<int>;

// 梯形法求 2 倍面积，和模板的三角形切法不同。
static int trapezoid(const vector<P>& p)
{
  int s = 0, n = p.size();
  for (int i = 0; i < n; ++i)
  {
    P a = p[i], b = p[(i + 1) % n];
    s += (a.x - b.x) * (a.y + b.y);
  }
  return s;
}
static bool on_brute(P a, P b, P q)
{
  if (q.x < min(a.x, b.x) || q.x > max(a.x, b.x)) return false;
  if (q.y < min(a.y, b.y) || q.y > max(a.y, b.y)) return false;
  return (b.x - a.x) * (q.y - a.y) == (b.y - a.y) * (q.x - a.x);
}
// 沿方向 (1000, 1) 射线：坐标很小时，射线不会碰到任何顶点。
static int brute_in(const vector<P>& p, P q)
{
  int n = p.size(), hit = 0;
  auto side = [&](P a) { return 1000 * (a.y - q.y) - (a.x - q.x); };
  for (int i = 0; i < n; ++i)
  {
    P a = p[i], b = p[(i + 1) % n];
    if (on_brute(a, b, q)) return 2;
    int u = side(a), v = side(b);
    if (a == b || (u > 0) == (v > 0)) continue;
    // 交点是 a+u/(u-v)(b-a)，判断它沿射线方向的位置是否为正。
    int den = u - v, x = (a.x - q.x) * den + u * (b.x - a.x);
    hit ^= den > 0 ? x > 0 : x < 0;
  }
  return hit;
}
// 大坐标用：向左射线，端点恰好同高时算在下方，乘积用 128 位。
static int brute_left(const vector<P>& p, P q)
{
  int n = p.size(), hit = 0;
  for (int i = 0; i < n; ++i)
  {
    P a = p[i], b = p[(i + 1) % n];
    if (a.y > b.y) swap(a, b);
    i128 s = (i128)(b.x - a.x) * (q.y - a.y) - (i128)(b.y - a.y) * (q.x - a.x);
    bool box = min(a.x, b.x) <= q.x && q.x <= max(a.x, b.x);
    if (!s && box && a.y <= q.y && q.y <= b.y) return 2;
    // a 在下 b 在上，s 为负说明 q 在这条边右侧，向左会碰到它。
    if (a.y < q.y && q.y <= b.y && s < 0) hit ^= 1;
  }
  return hit;
}
// 从三角形开始，把点插进某条边，只留下不自交的结果。
static vector<P> simple_polygon(mt19937_64& rng, int lim, int n)
{
  auto get = [&] { return P{rnd(rng, -lim, lim), rnd(rng, -lim, lim)}; };
  vector<P> p;
  while (p.size() < 3 || !trapezoid(p)) p = {get(), get(), get()};
  auto good = [](const vector<P>& p)
  {
    int n = p.size();
    for (int i = 0; i < n; ++i)
      for (int j = i + 1; j < n; ++j)
      {
        P a = p[i], b = p[(i + 1) % n], c = p[j], d = p[(j + 1) % n];
        if (b == c || d == a)
        {
          // 相邻两条边只能共用一个端点。
          if (on_brute(a, b, b == c ? d : c)) return false;
          if (on_brute(c, d, b == c ? a : b)) return false;
        }
        else if (seg_cross(a, b, c, d)) return false;
      }
    return true;
  };
  for (int t = 0; t < 4 * n && (int)p.size() < n; ++t)
  {
    auto q = p;
    q.insert(q.begin() + rnd(rng, 0, p.size()), get());
    if (good(q)) p = q;
  }
  if (rnd(rng, 0, 1)) reverse(p.begin(), p.end());
  return p;
}
static bool near(long double a, long double b, long double eps = 1e-9L)
{
  return fabsl(a - b) < eps;
}

void test()
{
  {
    // 两条宽度为 1 的长条拼成 L，两个长条在角上重合一个单位正方形。
    const int m = 1000000000;
    vector<P> p{{0, 0}, {m, 0}, {m, m}, {m - 1, m}, {m - 1, 1}, {0, 1}};
    for (int i = 0; i < 2; ++i)
    {
      auto c = polygon_centroid(p);
      CHECK(abs(c.x - 749999999.625) < 1e-6 && abs(c.y - 250000000.375) < 1e-6);
      ranges::reverse(p);
    }
  }
  static_assert(is_same_v<decltype(polygon_centroid(vector<P>{})), Point<double>>);
  CHECK(polygon_area2(vector<P>{}) == 0 && polygon_area2(vector<P>{{3, 4}}) == 0);
  CHECK(polygon_area2(vector<P>{{0, 0}, {3, 4}}) == 0);
  vector<P> one{{3, 4}}, two{{0, 0}, {4, 2}};
  CHECK(in_polygon(one, {3, 4}) == 2 && in_polygon(one, {3, 5}) == 0);
  CHECK(in_polygon(two, {2, 1}) == 2 && in_polygon(two, {1, 1}) == 0);
  CHECK(in_polygon(two, {6, 3}) == 0);

  vector<P> u{{0, 0}, {6, 0}, {6, 6}, {4, 6}, {4, 2}, {2, 2}, {2, 6}, {0, 6}};
  CHECK(polygon_area2(u) == 56 && in_polygon(u, {3, 4}) == 0);
  CHECK(in_polygon(u, {1, 2}) == 1 && in_polygon(u, {3, 2}) == 2);
  CHECK(in_polygon(u, {-1, 2}) == 0 && in_polygon(u, {-1, 6}) == 0);

  const int M = 1000000000;
  vector<P> box{{-M, -M}, {M, -M}, {M, M}, {-M, M}};
  CHECK(polygon_area2(box) == 8 * M * M);
  CHECK(in_polygon(box, {M, M - 1}) == 2 && in_polygon(box, {M - 1, 1 - M}) == 1);
  auto far = polygon_centroid(vector<P>{{M - 3, M - 3}, {M, M - 3}, {M - 3, M}});
  CHECK(near(far.x, M - 2, 1e-6) && near(far.y, M - 2, 1e-6));

  stress("geometry_polygon_simple",
         [](mt19937_64& rng)
         {
           int lim = rnd(rng, 2, 6);
           auto p = simple_polygon(rng, lim, rnd(rng, 3, 10));
           record_case(p.size());
           int n = p.size(), s = trapezoid(p), inner = 0, edge = 0;
           CHECK(polygon_area2(p) == s);
           vector<Point<double>> f;
           for (P a : p) f.push_back({a.x / 8.0, a.y / 8.0});
           CHECK(near(polygon_area2(f), s / 64.0));
           for (int x = -lim - 1; x <= lim + 1; ++x)
             for (int y = -lim - 1; y <= lim + 1; ++y)
             {
               int w = in_polygon(p, {x, y});
               CHECK(w == brute_in(p, {x, y}));
               CHECK(w == in_polygon(f, {x / 8.0, y / 8.0}));
               inner += w == 1;
               edge += w == 2;
             }
           // 皮克定理：2 倍面积 = 2 倍内部整点数 + 边上整点数 - 2。
           CHECK(abs(s) == 2 * inner + edge - 2);
           long double cx = 0, cy = 0;
           for (int i = 0; i < n; ++i)
           {
             P a = p[i], b = p[(i + 1) % n];
             int w = a.x * b.y - a.y * b.x;
             cx += (a.x + b.x) * w;
             cy += (a.y + b.y) * w;
           }
           auto c = polygon_centroid(p), d = polygon_centroid(f);
           CHECK(near(c.x, cx / 3 / s) && near(c.y, cy / 3 / s));
           CHECK(near(d.x, cx / 24 / s) && near(d.y, cy / 24 / s));
         });

  stress("geometry_polygon_any",
         [](mt19937_64& rng)
         {
           // 自交、重复点、全共线时，仍按穿过奇数次算里面。
           int n = rnd(rng, 1, 9), lim = rnd(rng, 0, 5);
           vector<P> p(n);
           for (P& a : p) a = {rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
           CHECK(polygon_area2(p) == trapezoid(p));
           for (int x = -lim - 1; x <= lim + 1; ++x)
             for (int y = -lim - 1; y <= lim + 1; ++y)
               CHECK(in_polygon(p, {x, y}) == brute_in(p, {x, y}));
         });

  stress("geometry_polygon_large",
         [](mt19937_64& rng)
         {
           // 坐标到 10⁹。绕原点按极角排好，得到不自交的星形多边形。
           const int M = 1000000000;
           int n = rnd(rng, 3, 30);
           vector<P> p;
           while ((int)p.size() < n)
           {
             P a{rnd(rng, -M, M), rnd(rng, -M, M)};
             if (a != P{}) p.push_back(a);
           }
           // 先不排序，当成自交的多边形查点；再排序查一遍。
           for (int t = 0; t < 2; ++t)
           {
             for (int k = 0; k < 20; ++k)
             {
               // 取某条边上的点再挪一格，或者取和某个顶点同高的点。
               int i = rnd(rng, 0, n - 1);
               P a = p[i], b = p[(i + 1) % n];
               auto on = point_at(a, b, rnd(rng, 0, 1000) / 1000.0);
               P q{(int)on.x + rnd(rng, -1, 1), (int)on.y + rnd(rng, -1, 1)};
               if (rnd(rng, 0, 3) == 0) q = {rnd(rng, -M, M), a.y};
               CHECK(in_polygon(p, q) == brute_left(p, q));
             }
             sort(p.begin(), p.end(), angle_less);
           }
           i128 s = 0, cx = 0, cy = 0;
           for (int i = 0; i < n; ++i)
           {
             P a = p[i], b = p[(i + 1) % n];
             i128 w = (i128)a.x * b.y - (i128)a.y * b.x;
             s += w;
             cx += w * (a.x + b.x);
             cy += w * (a.y + b.y);
           }
           CHECK(polygon_area2(p) == s);
           // 面积太小时小数误差会被放大，不比较重心。
           if (s < (i128)100000000000000000) return;
           auto c = polygon_centroid(p);
           CHECK(near(c.x, (long double)cx / (long double)s / 3, 1e-3));
           CHECK(near(c.y, (long double)cy / (long double)s / 3, 1e-3));
         });
}
