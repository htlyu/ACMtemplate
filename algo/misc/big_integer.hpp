#ifndef ACM_MISC_BIG_INTEGER
#define ACM_MISC_BIG_INTEGER
// 高精度整数，可正可负，位数不限。
struct BigInteger
{
  static constexpr int base = 1e18;
  // 每 18 位十进制存一格，a[0] 是最低的一格，最高格不为 0。
  // 负数的每一格都是负数或 0。整个数是 0 时 a 为空。
  vector<int> a;
  BigInteger(int x = 0)
  {
    for (; x; x /= base) a.push_back(x % base);
  }
  explicit BigInteger(const string& s)
  {
    // 有负号时 neg 是 1，数字从 s[neg] 开始。
    int neg = s[0] == '-';
    // 从末尾往前，每次切下 18 位。
    for (int r = s.size(); r > neg; r -= 18)
    {
      int l = max(neg, r - 18), x = stoll(s.substr(l, r - l));
      a.push_back(neg ? -x : x);
    }
    fix();
  }
  string str() const
  {
    if (a.empty()) return "0";
    string s = to_string(a.back());
    // 除最高格外都要补足 18 位：先加 base 占位，再去掉开头的 1。
    for (int i = ssize(a) - 2; i >= 0; --i) s += to_string(base + abs(a[i])).substr(1);
    return s;
  }
  // 正数返回 1，0 返回 0，负数返回 -1。
  int sign() const
  {
    if (a.empty()) return 0;
    return a.back() > 0 ? 1 : -1;
  }
  // 去掉最高处多余的 0。
  BigInteger& trim()
  {
    while (!a.empty() && !a.back()) a.pop_back();
    return *this;
  }
  // 整理：处理进位，并让每一格都与最高格同号。
  BigInteger& fix()
  {
    int s = trim().sign(), c = 0;
    for (int& x : a)
    {
      x += c;
      c = x / base;
      x -= c * base;
      // 这一格符号反了，向高一格借 1。
      if (x * s < 0) x += s * base, c -= s;
    }
    if (c) a.push_back(c);
    return trim();
  }
  // 加上 o 的 k 倍，k 是 1 或 -1。o 先整体往高处移 d 格。
  BigInteger& add(const BigInteger& o, int k, int d = 0)
  {
    int n = o.a.size();
    a.resize(max<int>(a.size(), n + d));
    for (int i = 0; i < n; ++i) a[i + d] += k * o.a[i];
    return fix();
  }
  friend BigInteger operator+(BigInteger x, const BigInteger& y) { return x.add(y, 1); }
  friend BigInteger operator-(BigInteger x, const BigInteger& y) { return x.add(y, -1); }
  BigInteger operator-() const { return 0 - *this; }
  // 两数都很长时用 Karatsuba：各切成高低两半，只递归乘三次。
  friend BigInteger operator*(const BigInteger& x, const BigInteger& y)
  {
    int n = x.a.size(), m = y.a.size(), h = max(n, m) / 2;
    if (min(n, m) > 100)
    {
      // 取出第 l 格到第 r - 1 格，不够长就取到末尾。
      auto cut = [](const BigInteger& x, int l, int r)
      {
        BigInteger z;
        int n = x.a.size();
        z.a.assign(x.a.begin() + min(l, n), x.a.begin() + min(r, n));
        return z.trim();
      };
      auto x0 = cut(x, 0, h), x1 = cut(x, h, n);
      auto y0 = cut(y, 0, h), y1 = cut(y, h, m);
      auto low = x0 * y0, high = x1 * y1;
      auto mid = (x0 + x1) * (y0 + y1) - low - high;
      return low.add(mid, 1, h).add(high, 1, 2 * h);
    }
    // 竖式乘法，逐格求和。每格至多加 100 个 1e36，用 i128。
    BigInteger z;
    z.a.resize(n + m);
    i128 c = 0;
    for (int i = 0; i < n + m; ++i)
    {
      for (int j = max(0LL, i - m + 1); j < min(i + 1, n); ++j)
        c += (i128)x.a[j] * y.a[i - j];
      z.a[i] = c % base;
      c /= base;
    }
    return z.trim();
  }
  // 返回商和余数。商向 0 取整，余数与被除数同号，和 C++ 一致。
  pair<BigInteger, BigInteger> divmod(BigInteger y) const
  {
    BigInteger x = *this, q;
    int n = x.a.size(), m = y.a.size();
    if (n < m) return {q, x};
    // 除数只有一格：从高到低逐格除。r * base 会到 1e36，用 i128。
    if (m == 1)
    {
      i128 r = 0;
      q.a.resize(n);
      for (int i = n - 1; i >= 0; --i)
      {
        r = r * base + x.a[i];
        q.a[i] = r / y.a[0];
        r -= (i128)q.a[i] * y.a[0];
      }
      return {q.trim(), (int)r};
    }
    // 两数同乘 f，商不变，而除数最高格 u 变大，试商才准。
    int f = base / (abs(y.a[m - 1]) + 1);
    x *= f, y *= f;
    int u = y.a[m - 1], v = y.a[m - 2];
    // c 是还没除完的部分。先只减不进位，一格会到 1e38，用 i128。
    vector<i128> c(x.a.begin(), x.a.end());
    c.resize(n + 1);
    q.a.resize(n - m + 1);
    for (int i = n - m; i >= 0; --i)
    {
      // 平时只给试商要看的几格进位，每 100 轮把减过的格都进位，防溢出。
      for (int j = i % 100 ? i + m - 2 : i; j < i + m; ++j)
        c[j + 1] += c[j] / base, c[j] %= base;
      // 用最高两格除以 u 试商，再用下一格修正。t 至多差 1，可以为负。
      i128 k = c[i + m] * base + c[i + m - 1];
      int t = k / u;
      k -= (i128)t * u;
      t += llround((k + (double)(c[i + m - 2] - (i128)t * v) / base) / u);
      q.a[i] = t;
      for (int j = 0; j < m; ++j) c[i + j] -= (i128)t * y.a[j];
      c[i + m - 1] += c[i + m] * base;
      c[i + m] = 0;
    }
    // 剩下的 c 进位后就是余数。
    i128 r = 0;
    x.a.resize(m + 1);
    for (int i = 0; i <= m; ++i)
    {
      r += c[i];
      x.a[i] = r % base;
      r /= base;
    }
    q.fix(), x.fix();
    // 余数与被除数异号，说明商的绝对值多了 1，退回来。
    int d = sign() * y.sign();
    if (x.sign() * sign() < 0) x.add(y, d), q -= d;
    return {q, x.divmod(f).first};
  }
  friend BigInteger operator/(const BigInteger& x, const BigInteger& y)
  {
    return x.divmod(y).first;
  }
  friend BigInteger operator%(const BigInteger& x, const BigInteger& y)
  {
    return x.divmod(y).second;
  }
  BigInteger& operator+=(const BigInteger& o) { return add(o, 1); }
  BigInteger& operator-=(const BigInteger& o) { return add(o, -1); }
  BigInteger& operator*=(const BigInteger& o) { return *this = *this * o; }
  BigInteger& operator/=(const BigInteger& o) { return *this = *this / o; }
  BigInteger& operator%=(const BigInteger& o) { return *this = *this % o; }
  // 有了这两个，六种比较符号都能用。
  bool operator==(const BigInteger&) const = default;
  strong_ordering operator<=>(const BigInteger& o) const
  {
    int n = a.size(), m = o.a.size();
    // 格数不同时，格数多的那个数的符号决定大小。
    if (n != m) return (n > m ? a.back() : -o.a.back()) <=> 0;
    // 格数相同，从最高格往低比。
    return lexicographical_compare_three_way(a.rbegin(), a.rend(), o.a.rbegin(),
                                             o.a.rend());
  }
  friend istream& operator>>(istream& in, BigInteger& x)
  {
    string s;
    in >> s;
    x = BigInteger(s);
    return in;
  }
  friend ostream& operator<<(ostream& out, const BigInteger& x) { return out << x.str(); }
};
#endif
