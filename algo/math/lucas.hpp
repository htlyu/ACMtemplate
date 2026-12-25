#ifndef ACM_MATH_EXGCD
#define ACM_MATH_EXGCD
// 满足 a * x + b * y = gcd 的一组结果。
struct Bezout
{
  int gcd, x, y;
};
// 扩展欧几里得：求最大公因数，同时求出 x、y。
inline Bezout exgcd(int a, int b)
{
  // b 为 0 时最大公因数就是 a。a 是负数就取反，让 gcd 不为负。
  if (!b) return a < 0 ? Bezout{-a, -1, 0} : Bezout{a, 1, 0};
  // 下一层：b * x + (a % b) * y = d。a % b 就是 a - a / b * b。
  auto [d, x, y] = exgcd(b, a % b);
  return {d, y, x - a / b * y};
}
#endif

#ifndef ACM_MATH_LUCAS
#define ACM_MATH_LUCAS
// 组合数对任意 m 取余，n 可到 1e18，m 不必是质数。
struct Lucas
{
  // m 拆成几个质数幂 q = p 的若干次方，每个 q 存一份。
  // f[i]：1 到 i 中不是 p 的倍数的数，各自取负后相乘，再对 q 取余。
  // w：合并用的系数，除以 q 余 1，除以其他质数幂余 0。
  struct Part
  {
    int p, q, w;
    vector<int> f;
  };
  int m;
  vector<Part> parts;
  explicit Lucas(int m) : m(m)
  {
    for (int p = 2, x = m; x > 1; ++p)
    {
      // 没有不超过根号 x 的质因子了，剩下的 x 本身是质数。
      if (p * p > x) p = x;
      if (x % p) continue;
      int q = 1;
      while (x % p == 0) x /= p, q *= p;
      vector<int> f(q, 1);
      for (int i = 1; i < q; ++i) f[i] = i % p ? f[i - 1] * (q - i) % q : f[i - 1];
      parts.push_back({p, q, m / q * exgcd(m / q, q).x % m, move(f)});
    }
  }

  int C(int n, int k) const
  {
    if (k < 0 || k > n) return 0;
    int ans = 0;
    for (auto& [p, q, w, f] : parts)
    {
      // t 是组合数对 q 的余数。每轮处理不是 p 的倍数的那些数，
      // 剩下的都是 p 的倍数，约掉一个 p 就变成规模小 p 倍的同一问题。
      int t = 1;
      for (int a = n, b = k, c = n - k; a && t;)
      {
        int x = a % q, y = b % q, z = c % q;
        // 乘 x 的阶乘，除以 y 和 z 的阶乘。除法靠表的后一段来做，见说明。
        t = t * f[x] % q * f[q - 1 - y] % q * f[q - 1 - z] % q;
        // 表里每个数都取过负，个数是奇数时把负号还回来。
        if ((x - x / p) & 1) t = -t;
        // y + z 比 x 大：分子比分母多出完整的一段，补乘一整段。
        if (y + z > x) t = t * f[q - 1] % q;
        a /= p, b /= p, c /= p;
        // 除完后 b + c 比 a 小，说明最低位相加有进位：约分后多剩一个 p。
        if (b + c < a) t = t * p % q;
      }
      ans = (ans + t * w) % m;
    }
    return ans < 0 ? ans + m : ans;
  }
};
#endif
