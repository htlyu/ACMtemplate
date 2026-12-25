#ifndef ACM_MATH_DISCRETE_LOG
#define ACM_MATH_DISCRETE_LOG
// 求最小的 x ≥ 0，使 a 的 x 次方除以 m 余 b，无解返回 -1。
// a 和 m 不必互质，m 不超过 2e9。
int discrete_log(int a, int b, int m)
{
  a %= m, b %= m;
  // 先逐个试 x = 0 到 31，循环结束时 y 是 a 的 32 次方。
  int y = 1 % m;
  for (int x = 0; x < 32; ++x)
  {
    if (y == b) return x;
    y = y * a % m;
  }
  // m 里与 a 有关的质因子最多出现 30 次，它们全在 y 里，合起来就是 g。
  // x ≥ 32 时 a 的 x 次方是 g 的倍数，所以 b 也必须是。
  int g = gcd(y, m);
  if (b % g) return -1;
  // 除掉 g 后 a 与 m 互质。设 x = 32 + i * n - j，j 从 1 到 n，
  // 要找 y * w 的 i 次方 = b * a 的 j 次方，w 是 a 的 n 次方。
  m /= g, a %= m, b %= m, y %= m;
  int n = sqrt(m) + 1, w = 1;
  // 哈希表：val[j] 是右边的值，同一个桶里的 j 用 nxt 串起来，0 表示结束。
  // 用 32 位存，省内存也更快。
  vector<int32_t> head(bit_ceil(2ull * n)), val(n + 1), nxt(n + 1);
  // 乘一个大奇数再取最高几位当桶号，这样有规律的数也能打散。
  int shift = countl_zero(head.size()) + 1;
  auto bucket = [&](u64 v) { return v * 0x9E3779B97F4A7C15 >> shift; };
  for (int j = 1, cur = b; j <= n; ++j)
  {
    cur = cur * a % m, w = w * a % m;
    u64 p = bucket(cur);
    val[j] = cur, nxt[j] = head[p], head[p] = j;
    // 又回到起点，后面都是重复的。步长改成 j，w 正好是 a 的 j 次方。
    if (cur == b) n = j;
  }
  // i 从小到大，桶里先遇到大的 j，所以第一个对上的 x 最小。
  for (int i = 1; i <= n; ++i)
  {
    y = y * w % m;
    for (int j = head[bucket(y)]; j; j = nxt[j])
      if (val[j] == y) return 32 + i * n - j;
  }
  return -1;
}
#endif
