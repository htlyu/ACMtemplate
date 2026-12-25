#ifndef ACM_MISC_SIMPSON
#define ACM_MISC_SIMPSON
// 求 f 从 l 到 r 的积分：曲线与 x 轴之间的面积，x 轴下方算负。
// 一开始平均切成 n 段，eps 是每一段允许的误差。
double adaptive_simpson(double l, double r, auto f, double eps = 1e-9, int n = 8)
{
  // 一段上等距的 5 个高度，相邻两个的横坐标相差 h。
  using Five = array<double, 5>;
  // 由 5 个高度估计这一段的面积，系数由两层辛普森公式推出。
  auto area = [](double h, const Five& v)
  { return (7 * (v[0] + v[4]) + 32 * (v[1] + v[3]) + 12 * v[2]) * h * 2 / 45; };
  // big 是见过的最大面积，至少算 1。面积大时小数位不够，允许的误差要乘它。
  double ans = 0, big = 1, h = (r - l) / n / 4;
  // 算从 l 开始的一段。e 是它允许的误差，k 是最多还能切几层。
  auto go = [&](auto&& self, double l, double h, const Five& v, double e, int k) -> double
  {
    // 在相邻两点正中各补一个点，高度从左到右是 p0 到 p3。
    // 和旧的高度交错排好，就是左半 a 和右半 b，旧的不用重算。
    double p0 = f(l + h * 0.5), p1 = f(l + h * 1.5);
    double p2 = f(l + h * 2.5), p3 = f(l + h * 3.5);
    Five a{v[0], p0, v[1], p1, v[2]}, b{v[2], p2, v[3], p3, v[4]};
    // d 是切开后和切开前的差。差得多说明还不准，两半分别再切。
    double s = area(h / 2, a) + area(h / 2, b), d = s - area(h, v);
    big = max({big, abs(s), abs(ans)});
    if (abs(d) > e * big && k)
      return self(self, l, h / 2, a, e / 2, k - 1) +
             self(self, l + 2 * h, h / 2, b, e / 2, k - 1);
    // 切开后剩下的误差约是 d 的 63 分之一，顺手补上。
    return s + d / 63;
  };
  for (int i = 0; i < n; ++i)
  {
    Five v;
    for (int j = 0; j <= 4; ++j) v[j] = f(lerp(l, r, (i + j / 4.0) / n));
    ans += go(go, lerp(l, r, 1.0 * i / n), h, v, eps, 40);
  }
  return ans;
}
#endif
