#include "tests/test.hpp"
#include "algo/geometry/point.hpp"

using P = Point<int>;

// 线段上的全部整点，用来和点积、叉积的写法对拍。
static set<P> lattice(P a, P b)
{
  int g = max<int>(1, gcd(b.x - a.x, b.y - a.y));
  set<P> s;
  for (int i = 0; i <= g; ++i)
    s.insert({a.x + (b.x - a.x) / g * i, a.y + (b.y - a.y) / g * i});
  return s;
}

// 解方程 a+s(b-a) = c+t(d-c)。平行或退化成点时，相交必含整点。
static int brute_cross(P a, P b, P c, P d)
{
  int ux = b.x - a.x, uy = b.y - a.y, vx = d.x - c.x, vy = d.y - c.y;
  int den = ux * vy - uy * vx;
  if (!den)
  {
    auto s = lattice(a, b);
    for (P p : lattice(c, d))
      if (s.count(p)) return 2;
    return 0;
  }
  int s = (c.x - a.x) * vy - (c.y - a.y) * vx, t = (c.x - a.x) * uy - (c.y - a.y) * ux;
  if (den < 0) den = -den, s = -s, t = -t;
  if (s < 0 || s > den || t < 0 || t > den) return 0;
  return s > 0 && s < den && t > 0 && t < den ? 1 : 2;
}

// 大坐标用：128 位算叉积；共线时投影到不退化的那一维比较区间。
static int big_side(P a, P b, P p)
{
  i128 s = (i128)(b.x - a.x) * (p.y - b.y) - (i128)(b.y - a.y) * (p.x - b.x);
  return s < 0 ? -1 : s > 0;
}
static int brute_big(P a, P b, P c, P d)
{
  int s = big_side(a, b, c), t = big_side(a, b, d);
  int u = big_side(c, d, a), v = big_side(c, d, b);
  if (s || t || u || v)
  {
    if ((s && s == t) || (u && u == v)) return 0;
    return s && t && u && v ? 1 : 2;
  }
  // 四点共线：设直线上任意两个不同点决定方向，竖直时看纵坐标。
  auto key = [&](P p)
  { return min({a.x, b.x, c.x, d.x}) < max({a.x, b.x, c.x, d.x}) ? p.x : p.y; };
  if (key(a) > key(b)) swap(a, b);
  if (key(c) > key(d)) swap(c, d);
  return key(b) < key(c) || key(d) < key(a) ? 0 : 2;
}

template <class T> static Point<T> to(P p)
{
  return {(T)p.x, (T)p.y};
}
static bool near(long double a, long double b)
{
  return fabsl(a - b) < 1e-8L;
}

void test()
{
  static_assert(is_same_v<decltype(P{}.len()), double>);
  static_assert(is_same_v<decltype(proj(P{}, P{}, P{})), Point<double>>);
  static_assert(
      is_same_v<decltype(proj(Point<long double>{}, {}, {})), Point<long double>>);
  CHECK(sgn(-3) == -1 && sgn(0) == 0 && sgn(1) == 1);
  CHECK(sgn(1e-12) == 0 && sgn(-1e-12) == 0 && sgn(1e-6) == 1 && sgn(-1e-6) == -1);
  CHECK(sgn(0.01, 0.1) == 0);

  P o{}, a{3, 4}, b{-1, 2};
  CHECK(a + b == P{2, 6} && a - b == P{4, 2} && a * 2 == P{6, 8});
  CHECK(P{6, 8} / 2 == a && a.rot90() == P{-4, 3} && b < a && P{3, 3} < a);
  CHECK(a.len2() == 25 && a.len() == 5 && dot(a, b) == 5 && cross(a, b) == 10);
  CHECK(cross(o, a, b) == 10 && cross(o, b, a) == -10);

  // 坐标到 10⁹ 时，差的叉积最大 8×10¹⁸，仍在 long long 内。
  const int M = 1000000000;
  CHECK(cross(P{2 * M, -2 * M}, P{2 * M, 2 * M}) == 8 * M * M);
  CHECK(seg_cross(P{-M, -M}, P{M, M}, P{-M, M}, P{M, -M}) == 1);
  CHECK(seg_cross(P{-M, -M}, P{M, M}, P{M, M}, P{M, -M}) == 2);
  CHECK(seg_cross(P{-M, -M}, P{M, M - 1}, P{0, 0}, P{-M, M}) == 0);
  CHECK(on_seg(P{-M, -M}, P{M, M}, P{M - 1, M - 1}));
  CHECK(!on_seg(P{-M, -M}, P{M, M}, P{M - 1, M - 2}));
  CHECK(angle_less(P{M, M - 1}, P{M - 1, M - 2}) == false);
  CHECK(angle_less(P{M - 1, M - 2}, P{M, M - 1}));

  vector<P> dirs{{1, 0}, {2, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}};
  for (int i = 0; i < 8; ++i)
    for (int j = 0; j < 8; ++j) CHECK(angle_less(dirs[i], dirs[j] * 3) == (i < j));

  stress("geometry_point_relation",
         [](mt19937_64& rng)
         {
           // 坐标很小时，重合、共线、退化成点都会频繁出现。
           int lim = rnd(rng, 0, 6);
           auto get = [&] { return P{rnd(rng, -lim, lim), rnd(rng, -lim, lim)}; };
           for (int q = 0; q < 30; ++q)
           {
             P a = get(), b = get(), c = get(), d = get();
             int want = brute_cross(a, b, c, d);
             CHECK(seg_cross(a, b, c, d) == want);
             CHECK(seg_cross(d, c, a, b) == want);
             CHECK(seg_cross(to<double>(a), to<double>(b), to<double>(c),
                             to<double>(d)) == want);
             bool on = lattice(a, b).count(c);
             CHECK(on_seg(a, b, c) == on);
             CHECK(on_seg(to<double>(a), to<double>(b), to<double>(c)) == on);
             int area =
                 a.x * b.y - a.y * b.x + b.x * c.y - b.y * c.x + c.x * a.y - c.y * a.x;
             CHECK(cross(a, b, c) == area);
           }
         });

  stress("geometry_point_distance",
         [](mt19937_64& rng)
         {
           int lim = rnd(rng, 0, 1) ? 5 : 1000;
           auto get = [&] { return P{rnd(rng, -lim, lim), rnd(rng, -lim, lim)}; };
           P a = get(), b = get(), c = get(), d = get();
           long double ux = b.x - a.x, uy = b.y - a.y, l2 = ux * ux + uy * uy;
           long double t = a == b ? 0 : ((c.x - a.x) * ux + (c.y - a.y) * uy) / l2;
           auto away = [&](long double k)
           { return hypotl(a.x + k * ux - c.x, a.y + k * uy - c.y); };
           long double seg = away(clamp(t, 0.0L, 1.0L));
           CHECK(near(seg_dist(a, b, c), seg));
           CHECK(
               near(seg_dist(to<long double>(a), to<long double>(b), to<long double>(c)),
                    seg));
           if (a == b) return;
           CHECK(near(line_dist(a, b, c), away(t)));
           auto h = proj(a, b, c);
           CHECK(near(h.x, a.x + t * ux) && near(h.y, a.y + t * uy));
           int den = (b.x - a.x) * (d.y - c.y) - (b.y - a.y) * (d.x - c.x);
           if (!den) return;
           // 交点代回两条直线的方程，再除以方向长度，得到到直线的距离。
           auto p = line_cross(a, b, c, d);
           long double sine = fabsl(den) / sqrtl(l2) / hypotl(d.x - c.x, d.y - c.y);
           auto off = [&](P u, P v)
           {
             long double x = v.x - u.x, y = v.y - u.y;
             return fabsl(x * (p.y - u.y) - y * (p.x - u.x)) / hypotl(x, y);
           };
           CHECK(off(a, b) * sine < 1e-8L && off(c, d) * sine < 1e-8L);
         });

  stress("geometry_point_angle",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 30), lim = rnd(rng, 1, 5);
           vector<P> p;
           while ((int)p.size() < n)
           {
             P a{rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
             if (a != P{}) p.push_back(a);
           }
           auto key = [](P a)
           {
             int g = gcd(a.x, a.y);
             long double t = atan2l(a.y / g, a.x / g);
             return t < 0 ? t + 2 * acosl(-1) : t;
           };
           for (P a : p)
             for (P b : p) CHECK(angle_less(a, b) == (key(a) < key(b)));
           sort(p.begin(), p.end(), angle_less);
           for (int i = 1; i < n; ++i) CHECK(key(p[i - 1]) <= key(p[i]));
         });

  stress("geometry_point_large",
         [](mt19937_64& rng)
         {
           // 整数坐标到 10⁹；小数坐标到 1000，带三位小数，放大 1000 倍后就是整数。
           bool real = rnd(rng, 0, 1);
           const int B = real ? 1000000 : 1000000000;
           auto in = [&](P p) { return max(abs(p.x), abs(p.y)) <= B; };
           auto get = [&](int m) { return P{rnd(rng, -m, m), rnd(rng, -m, m)}; };
           for (int q = 0; q < 30; ++q)
           {
             P a = get(B), c = get(B), d = get(B);
             // b、c 常取在过 a 的同一条直线上，再随机偏一格，专门卡差一点共线。
             int k = rnd(rng, 1, 5);
             P step = get(B / k), b = a + step * k;
             if (rnd(rng, 0, 2)) c = a + step * rnd(rng, -1, k + 1);
             if (rnd(rng, 0, 2) == 0) d = a + step * rnd(rng, -1, k + 1);
             if (rnd(rng, 0, 2) == 0) c = c + get(1);
             if (!in(a) || !in(b) || !in(c) || !in(d)) continue;
             int want = brute_big(a, b, c, d);
             bool on = brute_big(a, b, c, c) > 0;
             if (real)
             {
               auto f = [](P p) { return Point<double>{p.x / 1000.0, p.y / 1000.0}; };
               CHECK(seg_cross(f(a), f(b), f(c), f(d)) == want);
               CHECK(on_seg(f(a), f(b), f(c)) == on);
             }
             else
             {
               CHECK(seg_cross(a, b, c, d) == want && seg_cross(d, c, b, a) == want);
               CHECK(on_seg(a, b, c) == on);
               CHECK(sgn(cross(a, b, c)) == big_side(a, b, c));
             }
             // 方向只差一点点的两个向量，上下半边由纵坐标直接定。
             P u = b - a, v = c - a;
             if (u == P{} || v == P{}) continue;
             bool lu = u.y < 0 || (!u.y && u.x < 0), lv = v.y < 0 || (!v.y && v.x < 0);
             i128 turn = (i128)u.x * v.y - (i128)u.y * v.x;
             CHECK(angle_less(u, v) == (lu != lv ? lv : turn > 0));
           }
         });

  stress("geometry_point_angle_double",
         [](mt19937_64& rng)
         {
           // 小数点也要满足排序的要求：自己不小于自己，反过来不能都成立。
           auto get = [&]
           { return Point<double>{rnd(rng, -99, 99) / 7.0, rnd(rng, -99, 99) / 3.0}; };
           vector<Point<double>> v(rnd(rng, 1, 40));
           for (auto& a : v) a = get();
           v.push_back(v[0] * 3);
           for (auto a : v)
           {
             CHECK(!angle_less(a, a));
             for (auto b : v) CHECK(!(angle_less(a, b) && angle_less(b, a)));
           }
         });
}
