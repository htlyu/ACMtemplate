#include "tests/test.hpp"
#include "algo/geometry/point.hpp"
#include "algo/geometry/angle_sweep.hpp"

using P = Point<int>;

// 按三边长度的平方判断：0 锐角，1 直角，2 钝角，-1 三点共线或有重合。
static int triangle_kind(P a, P b, P c)
{
  if (cross(a, b, c) == 0) return -1;
  i128 d[3] = {(a - b).len2(), (b - c).len2(), (c - a).len2()};
  sort(d, d + 3);
  i128 s = d[0] + d[1];
  return s > d[2] ? 0 : s == d[2] ? 1 : 2;
}

// 让直线依次穿过每个点。strict 时把直线转开一点点，线上只留一侧的射线。
static int brute_side(const vector<P>& p, P o, bool strict)
{
  int best = 0;
  for (P a : p)
  {
    if (a == o) continue;
    int left = 0, right = 0, same = 0, back = 0;
    for (P b : p)
    {
      if (b == o) continue;
      int s = cross(o, a, b);
      if (s > 0) ++left;
      if (s < 0) ++right;
      if (!s) ++(dot(a - o, b - o) > 0 ? same : back);
    }
    int on = strict ? max(same, back) : same + back;
    best = max(best, max(left, right) + on);
  }
  return best;
}

static vector<P> random_points(mt19937_64& rng)
{
  int n = rnd(rng, 0, 14);
  int c = array{0, 1, 2, 4, 30, 1000000000}[rnd(rng, 0, 5)];
  bool line = !rnd(rng, 0, 5);
  vector<P> p(n);
  for (auto& [x, y] : p) x = rnd(rng, -c, c), y = line ? x : rnd(rng, -c, c);
  // 把小坐标放大到 10 亿，直角、共线在最大坐标下也常出现。
  if (c && c <= 4 && rnd(rng, 0, 1))
    for (P& a : p) a = a * (1000000000 / c);
  record_case(n, c);
  for (auto [x, y] : p) record_case(x, y);
  return p;
}

void test()
{
  CHECK(angle_sweep_triangles({}) == array<int, 3>{0, 0, 0});
  CHECK(angle_sweep_triangles({{1, 1}}) == array<int, 3>{0, 0, 0});
  CHECK(angle_sweep_triangles({{1, 1}, {1, 1}, {1, 1}}) == array<int, 3>{0, 0, 0});
  CHECK(angle_sweep_triangles({{0, 0}, {1, 1}, {2, 2}}) == array<int, 3>{0, 0, 0});
  CHECK(angle_sweep_triangles({{0, 0}, {4, 0}, {2, 3}}) == array<int, 3>{1, 0, 0});
  CHECK(angle_sweep_triangles({{0, 0}, {4, 0}, {2, 1}}) == array<int, 3>{0, 0, 1});
  // 正方形的四个顶点，任选三个都是直角三角形。
  CHECK(angle_sweep_triangles({{0, 0}, {1, 0}, {1, 1}, {0, 1}}) ==
        array<int, 3>{0, 4, 0});
  CHECK(angle_sweep_side({}, {0, 0}) == 0);
  CHECK(angle_sweep_side({{0, 0}, {0, 0}}, {0, 0}) == 0);
  CHECK(angle_sweep_side({{-1, 0}, {1, 0}}, {0, 0}) == 2);
  CHECK(angle_sweep_side({{-1, 0}, {1, 0}}, {0, 0}, 3) == 1);
  CHECK(AngleSweep({{2, 0}, {1, 0}, {0, 1}}, {0, 0}).window(0) == vector<int>{2, 1, 1});

  stress("geometry_angle_sweep",
         [](mt19937_64& rng)
         {
           auto p = random_points(rng);
           int n = p.size();
           array<int, 3> want{};
           for (int i = 0; i < n; ++i)
             for (int j = 0; j < i; ++j)
               for (int k = 0; k < j; ++k)
               {
                 int t = triangle_kind(p[i], p[j], p[k]);
                 if (t >= 0) ++want[t];
               }
           CHECK(angle_sweep_triangles(p) == want);

           P o = n && rnd(rng, 0, 1) ? p[rnd(rng, 0, n - 1)] : P{0, 0};
           record_case(o.x, o.y);
           CHECK(angle_sweep_side(p, o) == brute_side(p, o, false));
           CHECK(angle_sweep_side(p, o, 3) == brute_side(p, o, true));

           // 白点和黑点要分在两侧：把黑点绕 o 转半圈，就变成都在同一侧。
           vector<P> q = p, white, black;
           for (P& a : q)
           {
             if (rnd(rng, 0, 1)) white.push_back(a);
             else black.push_back(a), a = o + o - a;
           }
           int most = 0;
           for (P a : p)
           {
             int x = 0, y = 0;
             for (P b : white)
               if (b != o) x += cross(o, a, b) >= 0, y += cross(o, a, b) <= 0;
             for (P b : black)
               if (b != o) x += cross(o, a, b) <= 0, y += cross(o, a, b) >= 0;
             if (a != o) most = max({most, x, y});
           }
           CHECK(angle_sweep_side(q, o) == most);

           // 每一档都和逐对枚举比；同向的只数排在后面的。
           AngleSweep w(p, o);
           int m = w.v.size();
           for (int t = 0; t < 5; ++t)
           {
             auto c = w.window(t);
             for (int i = 0; i < m; ++i)
             {
               int s = 1;
               for (int j = 0; j < m; ++j)
               {
                 int k = AngleSweep::kind(w.v[i], w.v[j]);
                 if (j != i && k <= t && (k || j > i)) ++s;
               }
               CHECK(c[i] == s);
             }
           }

           // 包住 o（含边上）的三角形：总数减去挤在不到 180 度里的三元组。
           int in = m * (m - 1) * (m - 2) / 6;
           for (int c : w.window(3)) in -= (c - 1) * (c - 2) / 2;
           int have = 0;
           for (int i = 0; i < m; ++i)
             for (int j = 0; j < i; ++j)
               for (int k = 0; k < j; ++k)
               {
                 P a = w.v[i], b = w.v[j], c = w.v[k], z;
                 int x = sgn(cross(a, b)), y = sgn(cross(b, c)), u = sgn(cross(c, a));
                 bool strict = x == y && y == u && x;
                 have += strict || on_seg(a, b, z) || on_seg(b, c, z) || on_seg(c, a, z);
               }
           CHECK(in == have);
         });
}
