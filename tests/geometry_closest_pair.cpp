#include "tests/test.hpp"
#include "algo/geometry/point.hpp"
#include "algo/geometry/closest_pair.hpp"

using P = Point<int>;
using D = Point<double>;

// 枚举所有点对，返回最近距离的平方。
template <class T> static T brute(const vector<Point<T>>& p)
{
  T d = (p[0] - p[1]).len2();
  for (int i = 0; i < ssize(p); ++i)
    for (int j = 0; j < i; ++j) d = min(d, (p[i] - p[j]).len2());
  return d;
}
template <class T> static void verify(const vector<Point<T>>& p)
{
  auto [a, b] = closest_pair(p);
  CHECK((a - b).len2() == brute(p));
  // 两个点都要来自输入。坐标相同时，输入里至少要有两份。
  CHECK(count(p.begin(), p.end(), a) >= (a == b ? 2 : 1));
  CHECK(count(p.begin(), p.end(), b) >= 1);
}

void test()
{
  const int m = 1e9;
  verify<int>({{-m, -m}, {m, m}});
  verify<int>({{m, -m}, {-m, m}, {m, m}});
  verify<int>({{3, 5}, {3, 5}});
  verify<int>({{3, 5}, {3, 5}, {3, 5}});
  verify<int>({{0, 0}, {5, 1}, {9, 0}, {6, 3}});
  {
    // 很窄很高的一条，每次中线附近都是整块点。唯一的最近点对放在中间。
    vector<P> p;
    for (int i = 0; i < 20000; ++i) p.push_back({i * 7919 % 900, i * 1000});
    p.push_back({p[10000].x, p[10000].y + 1});
    auto [a, b] = closest_pair(p);
    CHECK((a - b).len2() == 1);
  }
  stress("geometry_closest_pair_small",
         [](mt19937_64& rng)
         {
           // 覆盖全部重合、竖线、横线、斜线和有很多并列答案的情形。
           int n = rnd(rng, 2, 40), lim = rnd(rng, 0, 30), kind = rnd(rng, 0, 5);
           vector<P> p(n);
           for (P& q : p)
           {
             q = {rnd(rng, -lim, lim), rnd(rng, -lim, lim)};
             if (kind == 0) q.x = 7;
             if (kind == 1) q.y = 7;
             if (kind == 2) q.y = 2 * q.x + 1;
             record_case(q.x, q.y);
           }
           verify(p);
         });
  stress("geometry_closest_pair_large",
         [](mt19937_64& rng)
         {
           // 横纵范围各自随机，既有很扁的也有很高的，坐标最大 10 亿。
           int n = rnd(rng, 2, 120);
           int x = 1LL << rnd(rng, 0, 29), y = 1LL << rnd(rng, 0, 29);
           vector<P> p(n);
           for (P& q : p) q = {rnd(rng, -x, x), rnd(rng, -y, y)};
           record_case(n, x, y);
           verify(p);
         });
  stress("geometry_closest_pair_grid",
         [](mt19937_64& rng)
         {
           // 打乱的网格点，每个点周围都有并列的最近点。
           int a = rnd(rng, 1, 12), b = rnd(rng, 2, 12), step = rnd(rng, 1, 1000);
           vector<P> p;
           for (int i = 0; i < a; ++i)
             for (int j = 0; j < b; ++j) p.push_back({i * step, j * step});
           shuffle(p.begin(), p.end(), rng);
           record_case(a, b, step);
           verify(p);
         });
  stress("geometry_closest_pair_double",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 2, 60), lim = rnd(rng, 1, 1000000);
           vector<D> p(n);
           for (D& q : p) q = {rnd(rng, -lim, lim) * 1e-3, rnd(rng, -lim, lim) * 1e-3};
           record_case(n, lim);
           verify(p);
         });
}
