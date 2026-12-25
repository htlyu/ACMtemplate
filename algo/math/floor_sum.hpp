#ifndef ACM_MATH_FLOOR_SUM
#define ACM_MATH_FLOOR_SUM
// 对 i = 0 到 n 求和 (a * i + b) / m，除法向下取整，返回精确值。
int floor_sum(int n, int a, int b, int m)
{
  // 先算 a、b 里 m 的整倍数那部分，剩下的 a、b 都小于 m。
  int s = n * (n + 1) / 2 * (a / m) + (n + 1) * (b / m);
  a %= m, b %= m;
  // 剩下的和是直线下方的格点数，t 是最高一列的点数。
  int t = (a * n + b) / m;
  if (!t) return s;
  // 改成一行一行地数：n * t 个点里，减去在直线上方的。
  return s + (n * t - floor_sum(t - 1, m, m - b - 1, a));
}
// f(i)、f(i) 的平方、i * f(i) 的和，f(i) 是向下取整的 (a * i + b) / m。
struct FloorSums
{
  int sum, square, weighted;
};
FloorSums floor_sums(int n, int a, int b, int m)
{
  // 换模数只改这一行，要求 mod 除以 6 余 5，不超过 1.5 * 10^9。
  const int mod = 998244353;
  // k、c 是整数部分。f、g、h 是其余部分的 sum、square、weighted。
  int k = a / m % mod, c = b / m % mod, f = 0, g = 0, h = 0;
  a %= m, b %= m;
  // s1 是 0 到 n 的和，s2 是平方和。乘 (mod + 1) / 3 就是除以 3。
  int s1 = n * (n + 1) / 2 % mod, s2 = s1 * (2 * n + 1) % mod * ((mod + 1) / 3) % mod;
  // t 是最大的 f(i)。
  int t = (a * n + b) / m;
  if (t)
  {
    // 横竖对调，改成对每个高度数格点。x、y、z 是内层的三种和。
    auto [x, y, z] = floor_sums(t - 1, m, m - b - 1, a);
    // 加几倍 mod 让差不为负，乘 (mod + 1) / 2 就是除以 2。
    f = (n * t + mod - x) % mod;
    g = (n * t % mod * t + 3 * mod - 2 * z - x) % mod;
    h = (s1 * t + (2 * mod - x - y) * ((mod + 1) / 2)) % mod;
  }
  int sum = (f + k * s1 + c * (n + 1)) % mod;
  int weighted = (h + k * s2 + c * s1) % mod;
  // f(i) 加回 k * i + c 后，平方多了 (k * i + c) * (新值 + 旧值)。
  int square = (g + k * (h + weighted) + c * (f + sum)) % mod;
  return {sum, square, weighted};
}
#endif
