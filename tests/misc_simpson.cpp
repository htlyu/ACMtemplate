#include "tests/test.hpp"
#include "algo/misc/simpson.hpp"

// 相对误差或绝对误差有一个不超过 eps。
bool near(double a, double b, double eps)
{
  return abs(a - b) <= eps * max(1.0, abs(b));
}

// 圆并面积的独立算法：找出每个圆露在外面的弧，沿边界走一圈求面积。
double union_by_arcs(vector<array<int, 3>> c)
{
  ranges::sort(c);
  c.erase(unique(c.begin(), c.end()), c.end());
  const double pi = acos(-1.0);
  double ans = 0;
  for (auto [x, y, r] : c)
  {
    // covered 收集被别的圆盖住的角度区间。
    vector<pair<double, double>> covered;
    bool inside = false;
    for (auto [a, b, s] : c)
    {
      int dx = a - x, dy = b - y, d2 = dx * dx + dy * dy;
      if (a == x && b == y && s == r) continue;
      if (s >= r && d2 <= (s - r) * (s - r)) inside = true;
      if (d2 >= (s + r) * (s + r) || d2 <= (s - r) * (s - r)) continue;
      double mid = atan2(dy, dx);
      double half = acos((d2 + r * r - s * s) / (2 * r * sqrt(d2)));
      double from = mid - half, to = mid + half;
      if (from < -pi) covered.push_back({from + 2 * pi, pi}), from = -pi;
      if (to > pi) covered.push_back({-pi, to - 2 * pi}), to = pi;
      covered.push_back({from, to});
    }
    if (inside) continue;
    covered.push_back({pi, pi});
    ranges::sort(covered);
    double at = -pi;
    for (auto [from, to] : covered)
    {
      if (from > at)
        ans += r *
               (r * (from - at) + x * (sin(from) - sin(at)) - y * (cos(from) - cos(at))) /
               2;
      at = max(at, to);
    }
  }
  return ans;
}

void test()
{
  const double pi = acos(-1.0);
  auto half_circle = [](double x) { return sqrt(1 - x * x); };
  CHECK(near(adaptive_simpson(-1, 1, half_circle), pi / 2, 1e-9));
  CHECK(near(adaptive_simpson(-1, 1, half_circle, 1e-9, 7), pi / 2, 1e-9));
  CHECK(adaptive_simpson(2, 2, [](double x) { return x; }) == 0);
  CHECK(near(adaptive_simpson(3, 0, [](double x) { return x * x; }), -9, 1e-12));
  CHECK(near(adaptive_simpson(1, 5, [](double) { return 2; }), 8, 1e-12));
  CHECK(near(adaptive_simpson(1, exp(1.0), [](double x) { return 1 / x; }), 1, 1e-9));
  // 整段正负抵消，答案是 0。
  CHECK(near(adaptive_simpson(0, 20 * pi, [](double x) { return sin(x); }), 0, 1e-8));
  // 面积约 2e18，绝对误差不可能到 1e-9，但必须很快停下。
  int calls = 0;
  auto big = [&](double x) { return ++calls, x * (2 + sin(x / 1e8)); };
  double top = 1e9, z = top / 1e8;
  double want = top * top + 1e16 * (sin(z) - z * cos(z));
  CHECK(near(adaptive_simpson(0, top, big), want, 1e-9) && calls < 100000);
  // 单段内正负抵消、函数值又很大：答案约是 0，舍入误差不能让它停不下来。
  calls = 0;
  auto wave = [&](double x) { return ++calls, 1e9 * sin(x); };
  CHECK(abs(adaptive_simpson(0, 16 * pi, wave)) < 1e-2 && calls < 10000);
  // 一开始看的点上函数值全是 0，补点后才看到很大的值。
  calls = 0;
  auto bumps = [&](double x) { return ++calls, 1e9 * abs(sin(x)); };
  CHECK(near(adaptive_simpson(0, 32 * pi, bumps), 64e9, 1e-9) && calls < 10000);
  // 两个相距很远的小圆，n 要开大才看得见，每段只多花几次。
  calls = 0;
  auto far = [&](double x)
  {
    ++calls;
    double p = 1 - x * x, q = 1 - (x - 1e4) * (x - 1e4);
    double a = sqrt(max(p, 0.0)), b = sqrt(max(q, 0.0));
    return (1e4 + a) - (1e4 - a) + (1e4 + b) - (1e4 - b);
  };
  CHECK(near(adaptive_simpson(-1, 10001, far, 1e-9, 10000), 2 * pi, 1e-7));
  CHECK(calls < 200000);
  // 有跳变的函数，以及不是数的函数值，都不能卡死。
  calls = 0;
  auto jump = [&](double x) { return ++calls, x < 0.3 ? 1.0 : 5.0; };
  CHECK(near(adaptive_simpson(0, 1, jump), 3.8, 1e-9) && calls < 1000);
  CHECK(isnan(adaptive_simpson(-1, 1, [](double x) { return sqrt(x - 2); })));
  // 二重积分：x*y*y 在 0 到 2、0 到 x 上。
  auto inner = [](double x)
  { return adaptive_simpson(0, x, [&](double y) { return x * y * y; }); };
  CHECK(near(adaptive_simpson(0, 2, inner), 32.0 / 15, 1e-9));

  stress("misc_simpson_polynomial",
         [](mt19937_64& rng)
         {
           int m = rnd(rng, 0, 9);
           double l = rnd(rng, -30, 30) / 10.0, r = rnd(rng, -30, 30) / 10.0;
           vector<double> c(m + 1);
           for (double& x : c) x = rnd(rng, -9, 9);
           auto f = [&](double x)
           {
             double s = 0;
             for (int i = m; i >= 0; --i) s = s * x + c[i];
             return s;
           };
           double ans = 0;
           for (int i = 0; i <= m; ++i)
             ans += c[i] * (pow(r, i + 1) - pow(l, i + 1)) / (i + 1);
           CHECK(near(adaptive_simpson(l, r, f, 1e-9, rnd(rng, 1, 12)), ans, 1e-7));
         });
  stress("misc_simpson_broken_line",
         [](mt19937_64& rng)
         {
           // 随机折线，真实面积是若干梯形之和。
           int m = rnd(rng, 2, 6);
           vector<double> x(m), y(m);
           for (double& v : x) v = rnd(rng, 0, 1000000) / 1e4;
           for (double& v : y) v = rnd(rng, -100, 100);
           ranges::sort(x);
           for (int i = 1; i < m; ++i) x[i] = max(x[i], x[i - 1] + 5);
           double ans = 0;
           for (int i = 1; i < m; ++i) ans += (x[i] - x[i - 1]) * (y[i] + y[i - 1]) / 2;
           auto f = [&](double p)
           {
             int i = 1;
             while (i + 1 < m && x[i] < p) ++i;
             return y[i - 1] + (y[i] - y[i - 1]) * (p - x[i - 1]) / (x[i] - x[i - 1]);
           };
           CHECK(near(adaptive_simpson(x[0], x[m - 1], f, 1e-11), ans, 1e-6));
         });
  // 折点处两次估计可能碰巧接近而提前停，概率大致与 eps 成正比，这里取小些。
  stress("misc_simpson_circle_union",
         [](mt19937_64& rng)
         {
           // 小范围整数，容易出现重合、内含、相切。
           int n = rnd(rng, 1, 5);
           vector<array<int, 3>> c(n);
           for (auto& [x, y, r] : c)
             x = rnd(rng, -6, 6), y = rnd(rng, -6, 6), r = rnd(rng, 1, 5);
           record_case(n);
           int lo = inf, hi = -inf;
           for (auto [x, y, r] : c) lo = min(lo, x - r), hi = max(hi, x + r);
           // 竖线 x=p 被这些圆盖住的总长。
           auto length = [&](double p)
           {
             vector<pair<double, double>> s;
             for (auto [x, y, r] : c)
             {
               double h = r * r - (p - x) * (p - x);
               if (h > 0) s.push_back({y - sqrt(h), y + sqrt(h)});
             }
             ranges::sort(s);
             double sum = 0, at = -1e9;
             for (auto [a, b] : s) sum += max(0.0, b - max(a, at)), at = max(at, b);
             return sum;
           };
           CHECK(near(adaptive_simpson(lo, hi, length, 1e-11), union_by_arcs(c), 1e-6));
         });
}
