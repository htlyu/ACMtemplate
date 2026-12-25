#include "tests/test.hpp"
#include "algo/geometry/point.hpp"
#include "algo/geometry/segment_intersection.hpp"

using P = Point<int>;
using S = array<P, 2>;

// 解方程求交，不用叉积符号判断：0 不相交，1 内部交叉，2 碰端点或重叠。
static int brute_cross(S s, S t)
{
  auto [a, b] = s;
  auto [c, d] = t;
  i128 ux = b.x - a.x, uy = b.y - a.y, vx = d.x - c.x, vy = d.y - c.y;
  i128 wx = c.x - a.x, wy = c.y - a.y, den = ux * vy - uy * vx;
  if (den)
  {
    i128 x = wx * vy - wy * vx, y = wx * uy - wy * ux;
    if (den < 0) den = -den, x = -x, y = -y;
    if (x < 0 || x > den || y < 0 || y > den) return 0;
    return x > 0 && x < den && y > 0 && y < den ? 1 : 2;
  }
  // 平行或有一条缩成点：相交时必有某个端点落在另一条上。
  auto on = [](P l, P r, P p)
  {
    i128 k = (i128)(r.x - l.x) * (p.y - l.y) - (i128)(r.y - l.y) * (p.x - l.x);
    return !k && min(l.x, r.x) <= p.x && p.x <= max(l.x, r.x) && min(l.y, r.y) <= p.y &&
           p.y <= max(l.y, r.y);
  };
  return on(a, b, c) || on(a, b, d) || on(c, d, a) || on(c, d, b) ? 2 : 0;
}

static void check(const vector<S>& s)
{
  int n = s.size();
  for (auto [a, b] : s) record_case(a.x, a.y, b.x, b.y);
  for (bool touch : {false, true})
  {
    auto ok = [&](int i, int j)
    {
      int k = brute_cross(s[i], s[j]);
      return k == 1 || (touch && k == 2);
    };
    bool want = false;
    for (int i = 0; i < n; ++i)
      for (int j = 0; j < i; ++j) want |= ok(i, j);
    auto [x, y] = segment_intersection(s, touch);
    CHECK((x >= 0) == want);
    if (want) CHECK(x < n && y >= 0 && y < n && x != y && ok(x, y));
    if (!want) CHECK(x == -1 && y == -1);
  }
}

void test()
{
  const pair<int, int> none{-1, -1};
  P o{0, 0}, a{4, 4}, b{0, 4}, c{4, 0}, d{2, 2};
  CHECK(segment_intersection({}) == none);
  CHECK(segment_intersection({{o, a}}) == none);
  CHECK(segment_intersection({{o, a}, {b, c}}) != none);
  // 只在端点碰到、完全重合、缩成一个点。
  CHECK(segment_intersection({{o, a}, {o, b}}) != none);
  CHECK(segment_intersection({{o, a}, {o, b}}, false) == none);
  CHECK(segment_intersection({{o, a}, {a, o}}) != none);
  CHECK(segment_intersection({{o, a}, {a, o}}, false) == none);
  CHECK(segment_intersection({{d, d}, {a, o}}) != none);
  CHECK(segment_intersection({{d, d}, {a, o}, {d, d}}, false) == none);
  // 只算内部交叉时，同一个点上必须先删后加，否则漏掉第 0 条和第 2 条。
  P u{0, -1}, v{-1, 1};
  CHECK(segment_intersection({{u, {-1, 4}}, {u, {-2, 3}}, {v, o}, {v, {-2, 0}}}, false) !=
        none);

  stress("geometry_segment_intersection",
         [](mt19937_64& rng)
         {
           // 线段有长有短，两种长度都要：太长时几乎总是相交。
           int n = rnd(rng, 0, 12);
           int c = array{1, 3, 8, 30, 1000000000}[rnd(rng, 0, 4)];
           int len = rnd(rng, 0, 1) ? c : max<int>(1, c / 8), kind = rnd(rng, 0, 3);
           vector<S> s(n);
           for (auto& [p, q] : s)
           {
             p = {rnd(rng, -c, c), rnd(rng, -c, c)};
             q.x = clamp(p.x + rnd(rng, -len, len), -c, c);
             q.y = clamp(p.y + rnd(rng, -len, len), -c, c);
             // 横线与竖线、全在一条直线上、普通。
             if (kind == 0) (rnd(rng, 0, 1) ? q.x = p.x : q.y = p.y);
             if (kind == 1) p.y = p.x, q.y = q.x;
           }
           check(s);
         });
  stress("geometry_segment_intersection_layers",
         [](mt19937_64& rng)
         {
           // 先造一叠互不相交的线段，再随机改一条，让树里同时有很多条。
           int n = rnd(rng, 2, 40);
           vector<S> s(n);
           for (int i = 0; i < n; ++i)
             for (P& p : s[i]) p = {rnd(rng, 0, 50), 3 * i + rnd(rng, 0, 2)};
           if (rnd(rng, 0, 1)) s[rnd(rng, 0, n - 1)][1].y += rnd(rng, -3, 3);
           if (rnd(rng, 0, 1))
             for (auto& t : s)
               for (P& p : t) p = p.rot90();
           shuffle(s.begin(), s.end(), rng);
           check(s);
         });
  stress("geometry_segment_intersection_touching",
         [](mt19937_64& rng)
         {
           // 逐条加入，去掉内部交叉的，剩下大量碰端点、重叠、缩成点的情况。
           int c = rnd(rng, 2, 10), len = rnd(rng, 1, c);
           bool hub = rnd(rng, 0, 1);
           // 一半的数据放大到 10 亿。
           int k = rnd(rng, 0, 1) ? 1 : 1000000000 / c;
           vector<S> s;
           for (int i = rnd(rng, 0, 50); i--;)
           {
             P p{rnd(rng, -c, c), rnd(rng, -c, c)}, q;
             // 很多条共用一个端点。
             if (hub && rnd(rng, 0, 1)) p = {0, 0};
             q.x = clamp(p.x + rnd(rng, -len, len), -c, c);
             q.y = clamp(p.y + rnd(rng, -len, len), -c, c);
             S t{p * k, q * k};
             bool bad = false;
             for (S u : s) bad |= brute_cross(t, u) == 1;
             // 偶尔留下一条交叉的，看能不能找到。
             if (!bad || !rnd(rng, 0, 99)) s.push_back(t);
           }
           check(s);
         });
}
