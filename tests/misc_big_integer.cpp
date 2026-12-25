#include "tests/test.hpp"
#include "algo/misc/big_integer.hpp"

// 暴力：只用十进制字符串做竖式，不依赖模板。
string digits_strip(string s)
{
  int i = 0;
  while (i + 1 < ssize(s) && s[i] == '0') ++i;
  return s.substr(i);
}
int digits_compare(const string& a, const string& b)
{
  if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
  return a < b ? -1 : a > b;
}
string digits_add(string a, string b)
{
  if (a.size() < b.size()) swap(a, b);
  a = "0" + a;
  b = string(a.size() - b.size(), '0') + b;
  for (int i = ssize(a) - 1, c = 0; i >= 0; --i)
  {
    c += a[i] - '0' + b[i] - '0';
    a[i] = '0' + c % 10;
    c /= 10;
  }
  return digits_strip(a);
}
// 要求 a ≥ b。
string digits_subtract(string a, string b)
{
  b = string(a.size() - b.size(), '0') + b;
  for (int i = ssize(a) - 1, c = 0; i >= 0; --i)
  {
    int x = a[i] - b[i] - c;
    c = x < 0;
    a[i] = '0' + x + 10 * c;
  }
  return digits_strip(a);
}
string digits_multiply(const string& a, const string& b)
{
  int n = a.size(), m = b.size();
  vector<int> c(n + m);
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < m; ++j) c[i + j + 1] += (a[i] - '0') * (b[j] - '0');
  string s(n + m, '0');
  for (int i = n + m - 1; i >= 0; --i)
  {
    s[i] = '0' + c[i] % 10;
    if (i) c[i - 1] += c[i] / 10;
  }
  return digits_strip(s);
}
pair<string, string> digits_divide(const string& a, const string& b)
{
  string q, r = "0";
  for (char c : a)
  {
    r = digits_strip(r + c);
    char t = '0';
    while (digits_compare(r, b) >= 0) r = digits_subtract(r, b), ++t;
    q += t;
  }
  return {digits_strip(q), r};
}

// 随机一串数字，常常带长段的 0 或 9，容易触发连续进位和试商偏差。
string random_digits(mt19937_64& rng, int n)
{
  static const string part[]{"000000000000000000", "999999999999999999",
                             "500000000000000000", "499999999999999999",
                             "000000000000000001", "333333333333333333"};
  string s;
  int kind = rnd(rng, 0, 2);
  while (ssize(s) < n)
  {
    if (kind) s += part[rnd(rng, 0, 5)];
    else s += char('0' + rng() % 10);
  }
  return digits_strip(s.substr(0, n));
}
string with_sign(const string& s, bool neg)
{
  return neg && s != "0" ? "-" + s : s;
}
int digits_mod(const string& s, int p)
{
  int x = 0, neg = s[0] == '-';
  for (char c : s.substr(neg)) x = (x * 10 + c - '0') % p;
  return neg ? (p - x) % p : x;
}
bool normal(const BigInteger& x)
{
  for (int v : x.a)
    if (abs(v) >= BigInteger::base || v * x.sign() < 0) return false;
  return x.a.empty() || x.a.back();
}

void test()
{
  {
    BigInteger zero, x("-000000000000000000000012345678901234567890");
    CHECK(zero.str() == "0" && BigInteger("-0") == 0 && (-zero).str() == "0");
    CHECK(x.str() == "-12345678901234567890" && x.sign() == -1);
    CHECK(x - x == 0 && x + 0 == x && x * 0 == 0 && 0 / x == 0 && 0 % x == 0);
    CHECK((x / 7).str() == "-1763668414462081127" && (x % 7).str() == "-1");
    CHECK(x < 5 && 5 > x && x != 5 && x / x == 1 && x / -x == -1);
    CHECK(BigInteger(LLONG_MAX).str() == "9223372036854775807");
    BigInteger y = x;
    y += y;
    CHECK(y == 2 * x);
    y -= y;
    CHECK(y == 0 && y.a.empty());
    y = 10;
    y *= y;
    y /= 3;
    y %= 7;
    CHECK(y == 5);
    // 每格都接近上限，漏掉中途进位就会溢出 i128。
    string s(10800, '9'), t;
    for (int i = 0; i < 600; ++i) t += "700000000000000001";
    BigInteger big(s), half(t), product = big * half;
    CHECK(product + half == BigInteger(t + string(10800, '0')));
    CHECK(big * big + 2 * big + 1 == BigInteger("1" + string(21600, '0')));
    CHECK(product / big == half && product % big == 0);
    CHECK((product - 1) / big == half - 1 && (product - 1) % big == big - 1);
    // 四种正负号，恰好整除和差 1 都不能让商偏掉。
    for (int u : {-1, 1})
      for (int v : {-1, 1})
        for (int w : {-1, 0, 1})
        {
          auto [q, r] = (u * (product + w)).divmod(v * half);
          CHECK(q == u * v * (w < 0 ? big - 1 : big));
          CHECK(r == u * (w < 0 ? half - 1 : BigInteger(w)));
        }
    BigInteger f = 1;
    for (int i = 1; i <= 30; ++i) f *= i;
    CHECK(f.str() == "265252859812191058636308480000000");
    stringstream io("-7 100000000000000000000");
    BigInteger a, b;
    io >> a >> b;
    ostringstream out;
    out << a * b << ' ' << b / a << ' ' << b % a;
    CHECK(out.str() == "-700000000000000000000 -14285714285714285714 2");
  }
  stress("misc_big_integer_small",
         [](mt19937_64& rng)
         {
           // 在 long long 内，直接和内置运算比，正负号组合都会出现。
           int m = rnd(rng, 0, 1) ? 5 : 1'000'000'000;
           int x = rnd(rng, -m, m), y = rnd(rng, -m, m);
           record_case(x, y);
           BigInteger a = x, b(to_string(y));
           CHECK((a + b).str() == to_string(x + y));
           CHECK((a - b).str() == to_string(x - y));
           CHECK((a * b).str() == to_string(x * y));
           CHECK((-a).str() == to_string(-x));
           CHECK((a < b) == (x < y) && (a == b) == (x == y) && (a >= b) == (x >= y));
           if (y)
           {
             CHECK((a / b).str() == to_string(x / y));
             CHECK((a % b).str() == to_string(x % y));
           }
         });
  stress("misc_big_integer_digits",
         [](mt19937_64& rng)
         {
           int lim = rnd(rng, 0, 1) ? 40 : 150;
           string s = random_digits(rng, rnd(rng, 1, lim));
           string t = random_digits(rng, rnd(rng, 1, lim));
           // 让被除数是除数的倍数，或只差 1。
           if (rnd(rng, 0, 3) == 0)
           {
             s = digits_multiply(s, t);
             if (rnd(rng, 0, 1)) s = digits_add(s, "1");
             else if (s != "0") s = digits_subtract(s, "1");
           }
           if (rnd(rng, 0, 9) == 0) t = s;
           bool u = rnd(rng, 0, 1), v = rnd(rng, 0, 1);
           record_case(with_sign(s, u), with_sign(t, v));
           BigInteger a(with_sign(s, u)), b(with_sign(t, v));
           CHECK(a.str() == with_sign(s, u) && normal(a));

           int c = digits_compare(s, t);
           auto sum = [&](bool v)
           {
             if (u == v) return with_sign(digits_add(s, t), u);
             if (c >= 0) return with_sign(digits_subtract(s, t), u);
             return with_sign(digits_subtract(t, s), v);
           };
           CHECK((a + b).str() == sum(v) && normal(a + b));
           CHECK((a - b).str() == sum(!v) && normal(a - b));
           CHECK((a * b).str() == with_sign(digits_multiply(s, t), u != v));
           CHECK((a <=> b) == (a - b).sign() <=> 0);
           CHECK((a == b) == (with_sign(s, u) == with_sign(t, v)));
           if (t != "0")
           {
             auto [q, r] = digits_divide(s, t);
             auto [x, y] = a.divmod(b);
             CHECK(x.str() == with_sign(q, u != v) && normal(x));
             CHECK(y.str() == with_sign(r, u) && normal(y));
           }
         });
  stress("misc_big_integer_large",
         [](mt19937_64& rng)
         {
           // 长到会用上 Karatsuba 和中途全部进位。用取模核对乘法，再用乘法核对除法。
           if (rnd(rng, 0, 1)) return;
           string s = random_digits(rng, rnd(rng, 1, 9000));
           // 除数常取得很短，商就很长。
           string t = random_digits(rng, rnd(rng, 1, rnd(rng, 0, 2) ? 5000 : 60));
           s = with_sign(s, rnd(rng, 0, 1)), t = with_sign(t, rnd(rng, 0, 1));
           BigInteger a(s), b(t), c = a * b;
           CHECK(normal(c) && a.str() == s);
           string w = c.str();
           for (int p : {998244353, 1000000007, 1999999973})
             CHECK(digits_mod(w, p) == digits_mod(s, p) * digits_mod(t, p) % p);
           if (b == 0) return;
           CHECK(c / b == a && c % b == 0);
           auto [q, r] = a.divmod(b);
           CHECK(normal(q) && normal(r) && q * b + r == a);
           CHECK(r == 0 || r.sign() == a.sign());
           CHECK(r * r.sign() < b * b.sign());
         });
}
