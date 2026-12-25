#include "tests/test.hpp"
#include "algo/geometry/point.hpp"
#include "algo/geometry/convex_hull.hpp"
#include "algo/geometry/minkowski_sum.hpp"

using P = Point<int>;

// 所有顶点两两相加，再求一次凸包。坐标大时用 i128 才不溢出。
static vector<P> brute(const vector<P>& a, const vector<P>& b)
{
  vector<Point<i128>> all;
  for (P x : a)
    for (P y : b) all.push_back({x.x + y.x, x.y + y.y});
  vector<P> c;
  for (auto q : convex_hull(all)) c.push_back({(int)q.x, (int)q.y});
  return c;
}

using D = Point<double>;
// 沿 16 个方向最远能到多远，再加上周长。两个凸图形相同，这些数就都相同。
static vector<double> shape(const vector<D>& p)
{
  vector<double> r(17, -1e18);
  for (int k = 0; k < 16; ++k)
    for (D q : p) r[k] = max(r[k], dot(q, D{cos(k * 0.4), sin(k * 0.4)}));
  r[16] = 0;
  for (int i = 0; i < (int)p.size(); ++i) r[16] += (p[(i + 1) % p.size()] - p[i]).len();
  return r;
}

void test()
{
  vector<P> one{{2, 3}}, seg{{0, 0}, {1, 2}}, box{{0, 0}, {1, 0}, {1, 1}, {0, 1}};
  CHECK(minkowski_sum(one, one) == vector<P>{{4, 6}});
  CHECK(minkowski_sum(one, seg) == vector<P>{{2, 3}, {3, 5}});
  CHECK(minkowski_sum(seg, one) == vector<P>{{2, 3}, {3, 5}});
  CHECK(minkowski_sum(seg, seg) == vector<P>{{0, 0}, {2, 4}});
  CHECK(minkowski_sum(box, box) == vector<P>{{0, 0}, {2, 0}, {2, 2}, {0, 2}});
  stress("geometry_minkowski_sum",
         [](mt19937_64& rng)
         {
           int kind = rnd(rng, 0, 3);
           int lim = kind == 3 ? 1000000000 : rnd(rng, 0, 12);
           auto make = [&]
           {
             int n = rnd(rng, 1, 15), flat = rnd(rng, 0, 4);
             vector<P> p(n);
             for (P& q : p)
             {
               q = {rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
               if (flat == 0) q.x = 0;
               if (flat == 1) q.y = q.x;
             }
             auto h = convex_hull(p);
             // 换个起点，或者整体取反，都还是合法的输入。
             rotate(h.begin(), h.begin() + rnd(rng, 0, h.size() - 1), h.end());
             if (rnd(rng, 0, 1))
               for (P& q : h) q = q * -1;
             return h;
           };
           auto a = make(), b = make();
           record_case(kind, a.size(), b.size());
           auto w = brute(a, b);
           CHECK(minkowski_sum(a, b) == w);
           CHECK(minkowski_sum(b, a) == w);
           if (kind == 3) return;
           vector<Point<double>> x, y, z;
           for (P q : a) x.push_back({q.x * 0.5, q.y * 0.5});
           for (P q : b) y.push_back({q.x * 0.5, q.y * 0.5});
           for (P q : w) z.push_back({q.x * 0.5, q.y * 0.5});
           CHECK(minkowski_sum(x, y) == z);
         });
  stress("geometry_minkowski_sum_rotated",
         [](mt19937_64& rng)
         {
           // 先求整数答案，再把输入和答案转同一个角度、放大同一倍数。
           // 转 45 度的倍数时竖直边会带误差，最容易把相反的边当成平行。
           auto make = [&]
           {
             int flat = rnd(rng, 0, 3);
             vector<P> p(rnd(rng, 1, 8));
             for (P& q : p)
             {
               q = {rnd(rng, -5, 5), rnd(rng, -5, 5)};
               if (!flat) q.y = 2 * q.x;
               if (flat == 1) q.y = q.x;
             }
             return convex_hull(p);
           };
           auto a = make(), b = make();
           double size = pow(10.0, rnd(rng, -3, 6));
           double w = rnd(rng, 0, 1) ? rnd(rng, 0, 7) * acos(-1.0) / 4
                                     : rnd(rng, 0, 1000000) * 1e-5;
           record_case(a.size(), b.size(), size, w);
           auto turn = [&](const vector<P>& p)
           {
             vector<D> r;
             for (P q : p)
             {
               D z{q.x * size, q.y * size};
               r.push_back(z * cos(w) + z.rot90() * sin(w));
             }
             return r;
           };
           auto x = shape(minkowski_sum(turn(a), turn(b))), y = shape(turn(brute(a, b)));
           for (int k = 0; k < 17; ++k) CHECK(abs(x[k] - y[k]) <= 1e-9 * size);
         });
}
