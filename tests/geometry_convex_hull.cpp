#include "tests/test.hpp"
#include "algo/geometry/point.hpp"
#include "algo/geometry/convex_hull.hpp"

using P = Point<int>;

static int side(P a, P b, P c)
{
  i128 s = (i128)(b.x - a.x) * (c.y - a.y) - (i128)(b.y - a.y) * (c.x - a.x);
  return s < 0 ? -1 : s > 0;
}
// 卷包裹：每次找一个点，使其余点都不在右边。共线时取最远或最近的。
static vector<P> wrap(const vector<P>& in, bool keep)
{
  set<P> s(in.begin(), in.end());
  if (s.size() < 2) return {s.begin(), s.end()};
  P first = *s.begin(), last = *s.rbegin();
  bool flat = true;
  for (P q : s) flat &= !side(first, last, q);
  if (flat) return keep ? vector<P>(s.begin(), s.end()) : vector<P>{first, last};
  vector<P> h;
  P at = first, from = first;
  auto dis = [](P a, P b) { return max(abs(a.x - b.x), abs(a.y - b.y)); };
  do
  {
    h.push_back(at);
    P to = at;
    for (P q : s)
    {
      if (q == at) continue;
      // 保留共线点时，不能沿刚走过的边往回走。
      if (keep && h.size() > 1 && !side(from, at, q) && (q < at) == (from < at)) continue;
      int t = to == at ? -1 : side(at, to, q);
      if (t < 0 || (!t && (keep ? dis(at, q) < dis(at, to) : dis(at, q) > dis(at, to))))
        to = q;
    }
    from = at;
    at = to;
  } while (at != first);
  return h;
}
static int brute_in(const vector<P>& h, P q)
{
  int n = h.size(), res = 1;
  if (n == 1) return h[0] == q ? 2 : 0;
  for (int i = 0; i < n; ++i)
  {
    P a = h[i], b = h[(i + 1) % n];
    int s = side(a, b, q);
    if (s < 0) return 0;
    if (s) continue;
    if (min(a, b) <= q && q <= max(a, b)) res = 2;
    else return 0;
  }
  return res;
}
static void check_queries(const vector<P>& h, P q)
{
  int n = h.size(), w = brute_in(h, q);
  CHECK(in_hull(h, q) == w);
  int i = hull_extreme(h, q);
  CHECK(0 <= i && i < n);
  for (P a : h) CHECK(dot(h[i], q) >= dot(a, q));
  if (w) return;
  auto [a, b] = hull_tangent(h, q);
  CHECK(0 <= a && a < n && 0 <= b && b < n);
  for (P c : h) CHECK(side(q, h[a], c) >= 0 && side(q, h[b], c) <= 0);
}

void test()
{
  CHECK(convex_hull(vector<P>{}).empty());
  CHECK(convex_hull(vector<P>{{1, 2}, {1, 2}}) == vector<P>{{1, 2}});
  CHECK(convex_hull(vector<P>{{1, 2}, {1, 2}}, true) == vector<P>{{1, 2}});
  vector<P> line{{2, 2}, {0, 0}, {1, 1}, {2, 2}};
  CHECK(convex_hull(line) == vector<P>{{0, 0}, {2, 2}});
  CHECK(convex_hull(line, true) == vector<P>{{0, 0}, {1, 1}, {2, 2}});
  vector<P> grid;
  for (int x = 0; x < 3; ++x)
    for (int y = 0; y < 3; ++y) grid.push_back({x, y});
  CHECK(convex_hull(grid) == vector<P>{{0, 0}, {2, 0}, {2, 2}, {0, 2}});
  CHECK(convex_hull(grid, true) ==
        vector<P>{{0, 0}, {1, 0}, {2, 0}, {2, 1}, {2, 2}, {1, 2}, {0, 2}, {0, 1}});

  // 抛物线上 6 万个点全是凸包顶点，答案可以直接算出来。
  const int R = 30000;
  vector<P> par;
  for (int i = -R; i <= R; ++i) par.push_back({i * R, i * i});
  auto big = convex_hull(par);
  CHECK(big == par);
  for (int i = 1 - R; i < R; ++i)
  {
    P q{i * R, i * i};
    CHECK(in_hull(big, q) == 2 && in_hull(big, {q.x, R * R}) == 2);
    CHECK(in_hull(big, {q.x, q.y + 1}) == 1 && in_hull(big, {q.x, q.y - 1}) == 0);
    // 2ik-k² 在 k=i 时最大；从顶点正下方 1 格引线，切在左右相邻的顶点。
    CHECK(hull_extreme(big, {2 * i, -R}) == i + R);
    CHECK(hull_tangent(big, {q.x, q.y - 1}) == pair(i + R + 1, i + R - 1));
  }

  stress("geometry_convex_hull_small",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 30), lim = rnd(rng, 0, 8);
           vector<P> p(n);
           int flat = rnd(rng, 0, 9);
           for (P& a : p)
           {
             a = {rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
             if (!flat) a.y = a.x * 2 + 1;
           }
           auto h = convex_hull(p), k = convex_hull(p, true);
           CHECK(h == wrap(p, false));
           CHECK(k == wrap(p, true));
           vector<Point<double>> f, g;
           for (P a : p) f.push_back({a.x / 10.0, a.y / 10.0});
           for (P a : h) g.push_back({a.x / 10.0, a.y / 10.0});
           CHECK(convex_hull(f) == g);
           CHECK(convex_hull(f, true).size() == k.size());
           for (int x = -lim - 1; x <= lim + 1; ++x)
             for (int y = -lim - 1; y <= lim + 1; ++y)
             {
               check_queries(h, {x, y});
               CHECK(in_hull(g, {x / 10.0, y / 10.0}) == in_hull(h, {x, y}));
               // 小数点也能查最远点和切线。
               Point<double> q{x / 10.0, y / 10.0};
               auto far = g[hull_extreme(g, q)];
               for (auto a : g) CHECK(sgn(dot(far - a, q)) >= 0);
               if (in_hull(h, {x, y})) continue;
               auto [i, j] = hull_tangent(g, q);
               for (auto a : g)
                 CHECK(sgn(cross(q, g[i], a)) >= 0 && sgn(cross(q, g[j], a)) <= 0);
             }
         });

  // 6 个点，中间三个本来在同一列，小数误差让它们的横坐标差约 1e-16。
  double q = 0.14142135623730956;
  vector<Point<double>> tilt{{q + 1.1e-16, 0.98994949366116658},
                             {q, 1.2727922061357857},
                             {-q, -0.42426406871192857},
                             {5.5511151231257827e-17, 0.56568542494923801},
                             {-0.84852813742385713, 0.28284271247461912},
                             {q - 3e-17, 0.1414213562373095}};
  CHECK(ranges::count(convex_hull(tilt), tilt[1]) == 1);

  stress("geometry_convex_hull_rotated",
         [](mt19937_64& rng)
         {
           for (int round = 0; round < 40; ++round)
           {
             // 整数点转 45 度再缩小：x - y 相同的点变成同一列，但有误差。
             int n = rnd(rng, 3, 9);
             vector<P> p(n);
             vector<Point<double>> f, w;
             double k = sqrt(0.5) / rnd(rng, 1, 7);
             for (P& a : p)
             {
               a = {rnd(rng, -5, 5), rnd(rng, -5, 5)};
               if (rnd(rng, 0, 1)) a.y = a.x - rnd(rng, 0, 1) * 3;
             }
             auto turn = [&](P a)
             { return Point<double>{a.x * k - a.y * k, a.x * k + a.y * k}; };
             for (P a : p) f.push_back(turn(a));
             for (P a : wrap(p, false)) w.push_back(turn(a));
             auto h = convex_hull(f);
             CHECK(h.size() == w.size());
             for (auto a : w)
               CHECK(ranges::any_of(h, [&](auto b) { return (a - b).len() < 1e-9; }));
           }
         });

  stress("geometry_convex_hull_large",
         [](mt19937_64& rng)
         {
           // 圆上的点让凸包很大，外围再放一些到 10⁹ 的点。
           const int M = 1000000000;
           int n = rnd(rng, 1, 60), r = rnd(rng, 0, 1) ? M : 50;
           vector<P> p;
           for (int i = 0; i < n; ++i)
           {
             double t = rnd(rng, 0, M) * 1e-9 * 2 * acos(-1.0);
             p.push_back({(int)(cos(t) * r), (int)(sin(t) * r)});
           }
           if (!rnd(rng, 0, 3))
           {
             p.push_back({-M, -M});
             p.push_back({M, M});
           }
           auto h = convex_hull(p);
           CHECK(h == wrap(p, false));
           CHECK(convex_hull(p, true) == wrap(p, true));
           for (int t = 0; t < 20; ++t)
           {
             P q{rnd(rng, -M, M), rnd(rng, -M, M)}, a = h[rnd(rng, 0, h.size() - 1)];
             check_queries(h, q);
             // 顶点附近最容易差一格判错。
             a = a + P{rnd(rng, -1, 1), rnd(rng, -1, 1)};
             if (max(abs(a.x), abs(a.y)) <= M) check_queries(h, a);
             // 说明里写的用法：直线和凸包有没有公共点。
             P b{rnd(rng, -M, M), rnd(rng, -M, M)}, d = (b - q).rot90();
             if (b == q) continue;
             int u = sgn(cross(q, b, h[hull_extreme(h, d)]));
             int v = sgn(cross(q, b, h[hull_extreme(h, d * -1)]));
             bool l = false, z = false;
             for (P c : h) (side(q, b, c) >= 0 ? l : z) = true;
             for (P c : h) z |= !side(q, b, c);
             CHECK((u >= 0 && v <= 0) == (l && z));
           }
         });
}
