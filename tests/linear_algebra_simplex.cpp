#include "tests/test.hpp"
#include "algo/linear_algebra/simplex.hpp"

using Table = vector<vector<double>>;

int small_det(const vector<vector<int>>& a)
{
  int n = ssize(a), s = 0;
  if (!n) return 1;
  for (int c = 0; c < n; ++c)
  {
    vector<vector<int>> b;
    for (int i = 1; i < n; ++i)
    {
      b.push_back(a[i]);
      b.back().erase(b.back().begin() + c);
    }
    s += (c % 2 ? -1 : 1) * a[0][c] * small_det(b);
  }
  return s;
}

// 用整数枚举所有顶点，返回最大目标值 {分子, 分母}，没有顶点时分母是 0。
pair<int, int> best_vertex(vector<vector<int>> a)
{
  int n = ssize(a[0]) - 1;
  auto c = a[0];
  a.erase(a.begin());
  for (int j = 1; j <= n; ++j)
  {
    a.push_back(vector<int>(n + 1));
    a.back()[j] = -1;
  }
  int k = ssize(a), p = 0, q = 0;
  for (int s = 0; s < 1 << k; ++s)
  {
    if (popcount((u64)s) != n) continue;
    vector<vector<int>> b;
    vector<int> rhs, x(n + 1);
    for (int i = 0; i < k; ++i)
      if (s >> i & 1)
        b.emplace_back(a[i].begin() + 1, a[i].end()), rhs.push_back(a[i][0]);
    int d = small_det(b), z = 0;
    if (!d) continue;
    for (int j = 1; j <= n; ++j)
    {
      auto t = b;
      for (int i = 0; i < n; ++i) t[i][j - 1] = rhs[i];
      x[j] = small_det(t) * (d < 0 ? -1 : 1);
      z += c[j] * x[j];
    }
    d = abs(d);
    bool ok = true;
    for (auto& r : a)
    {
      int t = 0;
      for (int j = 1; j <= n; ++j) t += r[j] * x[j];
      ok &= t <= r[0] * d;
    }
    if (ok && (!q || z * q > p * d)) p = z, q = d;
  }
  return {p, q};
}

bool close_to(double a, double b)
{
  return abs(a - b) <= 1e-6 * max({1.0, abs(a), abs(b)});
}

// 解要满足每个不等式，目标值也要对得上。误差按系数和变量的大小折算。
void check_point(const Table& a, double z, const vector<double>& x, double tol = 1e-9)
{
  CHECK(x.size() == a[0].size());
  for (int i = 0; i < ssize(a); ++i)
  {
    double s = 0, size = 1 + abs(a[i][0]);
    for (int j = 1; j < ssize(x); ++j)
      s += a[i][j] * x[j], size += abs(a[i][j]) * (1 + abs(x[j]));
    if (i) CHECK(s <= a[i][0] + tol * size);
    else CHECK(abs(s - z) <= tol * size);
  }
  for (double v : x) CHECK(v >= -100 * tol);
}

Table dual(const Table& a)
{
  Table b(a[0].size(), vector<double>(a.size()));
  for (int i = 0; i < ssize(a); ++i)
    for (int j = 0; j < ssize(b); ++j) b[j][i] = -a[i][j];
  return b;
}

// 系数只有 0 和正负 1，右边由一组已知的取法算出，很多行会同时减到 0。
Table degenerate_table(int size, int seed)
{
  mt19937_64 g(seed);
  Table a(size + 1, vector<double>(size + 1));
  vector<int> p(size + 1);
  for (int& v : p) v = g() % 3 ? 0 : 1 + g() % 3;
  for (int i = 0; i <= size; ++i)
    for (int j = 1; j <= size; ++j)
    {
      a[i][j] = g() % 3 ? 0 : (int)(g() % 3) - 1;
      if (i) a[i][0] += a[i][j] * p[j];
    }
  return a;
}

void test()
{
  // 多一条 x ≤ 1e9 的宽松限制，不能改变前两条限制的交集。
  CHECK(close_to(simplex({{0, 1}, {999, 1000}, {1, 1}, {1e9, 1}}).first, 0.999));
  CHECK(simplex({{0, 1}, {-1001, -1000}, {1, 1}, {1e9, 1}}).first == -inf);
  CHECK(simplex({{0, 1}, {-1, -500}, {1, 501}, {1e9, 1}}).first == -inf);
  // x 至多 1e9，但又必须比 1e9 至少大 0.01。
  CHECK(simplex({{0, 0, 1}, {1e9, 1, 0}, {-1e9, -1, 1}, {-1, 0, -100}}).first == -inf);
  // 没有不等式。
  CHECK(simplex({{0, -1, 0}}).first == 0);
  CHECK(simplex({{0, 1}}).first == inf);
  // 没有变量。
  CHECK(simplex({{0}, {0}}).first == 0);
  CHECK(simplex({{0}, {-1}}).first == -inf);
  // x 不超过 -1，与 x 不小于 0 矛盾。
  CHECK(simplex({{0, 1}, {-1, 1}}).first == -inf);
  CHECK(simplex({{0, 1}, {-1, 1}}).second.empty());
  // x + y = 2 拆成两个不等式。
  CHECK(close_to(simplex({{0, 1, 3}, {2, 1, 1}, {-2, -1, -1}}).first, 6));
  // Beale 的例子：固定选法会在同一个顶点上无限循环。
  CHECK(close_to(simplex({{0, 0.75, -150, 0.02, -6},
                          {0, 0.25, -60, -0.04, 9},
                          {0, 0.5, -90, -0.02, 3},
                          {1, 0, 0, 1, 0}})
                     .first,
                 0.05));
  // Marshall 和 Suurballe 的例子，同样会循环。
  CHECK(close_to(simplex({{0, 10, -57, -9, -24},
                          {0, 0.5, -5.5, -2.5, 9},
                          {0, 0.5, -1.5, -0.5, 1},
                          {1, 1, 0, 0, 0}})
                     .first,
                 1));
  // 这几组数据会让“相等时随机选行”的写法一直打转，停不下来。
  for (auto [size, seed] : {pair{50, 8332}, pair{100, 211}, pair{100, 555}})
  {
    auto a = degenerate_table(size, seed);
    double z = simplex(a).first;
    if (z == inf) CHECK(simplex(dual(a)).first == -inf);
    else CHECK(close_to(z, -simplex(dual(a)).first));
  }
  stress("linear_algebra_simplex",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 3), m = rnd(rng, 0, 4), low = rnd(rng, 0, 1) ? -4 : 0;
           vector a(m + 1, vector<int>(n + 1));
           for (auto& r : a)
             for (int& x : r) x = rnd(rng, 0, 3) ? rnd(rng, low, 4) : 0;
           a[0][0] = 0;
           for (int i = 1; i <= m; ++i) a[i][0] = rnd(rng, rnd(rng, 0, 1) ? -6 : 0, 6);
           record_case(a);
           Table t;
           for (auto& r : a) t.emplace_back(r.begin(), r.end());
           auto [z, x] = simplex(t);
           auto [p, q] = best_vertex(a);
           // 再加一条变量和不超过 10⁶。答案因此变大，说明原来能无限大。
           a.push_back(vector<int>(n + 1, 1));
           a.back()[0] = 1000000;
           auto [p2, q2] = best_vertex(a);
           if (!q) CHECK(z == -inf && x.empty());
           else if (p2 * q > p * q2) CHECK(z == inf && x.empty());
           else
           {
             CHECK(close_to(z, (double)p / q));
             check_point(t, z, x);
           }
         });
  stress("linear_algebra_simplex_dual",
         [](mt19937_64& rng)
         {
           // 对偶问题的表是原表转置再取负。两边都有解且值相等，就都是最优。
           int n = rnd(rng, 1, 25), m = rnd(rng, 1, 25),
               big = array{1, 1000, 1000000}[rnd(rng, 0, 2)];
           int zero = rnd(rng, 0, 3), low = rnd(rng, 0, 1) ? -big : 0;
           Table a(m + 1, vector<double>(n + 1)), b(n + 1, vector<double>(m + 1));
           for (auto& r : a)
             for (double& x : r) x = rnd(rng, 0, zero) ? 0 : rnd(rng, low, big);
           a[0][0] = 0;
           // 一半的数据右边取某个点的值再放宽一些，保证有解。
           if (rnd(rng, 0, 1))
           {
             vector<int> x(n + 1);
             for (int& v : x) v = rnd(rng, 0, 1) ? 0 : rnd(rng, 0, 10);
             for (int i = 1; i <= m; ++i)
             {
               a[i][0] = rnd(rng, 0, 1) ? 0 : rnd(rng, 0, big);
               for (int j = 1; j <= n; ++j) a[i][0] += a[i][j] * x[j];
             }
           }
           else
             for (int i = 1; i <= m; ++i) a[i][0] = rnd(rng, -big, big);
           for (int i = 0; i <= m; ++i)
             for (int j = 0; j <= n; ++j) b[j][i] = -a[i][j];
           record_case(a);
           auto [z, x] = simplex(a);
           auto [w, y] = simplex(b);
           if (z == inf) CHECK(w == -inf);
           else if (z == -inf) CHECK(abs(w) == inf);
           else
           {
             CHECK(close_to(z, -w));
             check_point(a, z, x);
             check_point(b, w, y);
           }
         });
  stress("linear_algebra_simplex_degenerate",
         [](mt19937_64& rng)
         {
           // 同样是很多行同时减到 0，右边由已知的取法算出，所以一定有解。
           int size = rnd(rng, 1, 20) == 1 ? 150 : rnd(rng, 1, 60);
           int n = rnd(rng, (size + 1) / 2, size), m = rnd(rng, (size + 1) / 2, size);
           int scale = rnd(rng, 0, 1) ? 1 : 1000000, zero = rnd(rng, 1, 3);
           Table a(m + 1, vector<double>(n + 1));
           vector<int> p(n + 1);
           for (int& v : p) v = rnd(rng, 0, 2) ? 0 : scale * rnd(rng, 1, 3);
           for (int i = 0; i <= m; ++i)
           {
             for (int j = 1; j <= n; ++j)
             {
               a[i][j] = rnd(rng, 0, zero) ? 0 : rnd(rng, -1, 1);
               if (i) a[i][0] += a[i][j] * p[j];
             }
             if (i) a[i][0] += scale * rnd(rng, 0, 1);
           }
           auto b = dual(a);
           record_case(a);
           auto [z, x] = simplex(a);
           auto [w, y] = simplex(b);
           CHECK(z != -inf);
           if (z == inf) CHECK(w == -inf);
           else
           {
             CHECK(abs(z + w) <= 1e-6 * max<double>(scale, abs(z)));
             check_point(a, z, x, 1e-6);
             check_point(b, w, y, 1e-6);
           }
         });
  stress("linear_algebra_simplex_assignment",
         [](mt19937_64& rng)
         {
           // 每行每列恰好选一个数，和最大。用全排列核对，解应该全是 0 和 1。
           int n = rnd(rng, 1, 5), big = array{1, 10, 1000000}[rnd(rng, 0, 2)];
           vector w(n, vector<int>(n));
           Table a(4 * n + 1, vector<double>(n * n + 1));
           for (int i = 0; i < n; ++i)
             for (int j = 0; j < n; ++j)
             {
               int e = i * n + j + 1;
               a[0][e] = w[i][j] = rnd(rng, -big, big);
               a[1 + i][e] = a[1 + n + j][e] = 1;
               a[1 + 2 * n + i][e] = a[1 + 3 * n + j][e] = -1;
             }
           for (int i = 1; i <= 2 * n; ++i) a[i][0] = 1, a[2 * n + i][0] = -1;
           record_case(w);
           vector<int> p(n);
           iota(p.begin(), p.end(), 0);
           int want = -inf;
           do
           {
             int s = 0;
             for (int i = 0; i < n; ++i) s += w[i][p[i]];
             want = max(want, s);
           } while (next_permutation(p.begin(), p.end()));
           auto [z, x] = simplex(a);
           CHECK(close_to(z, want));
           for (int e = 1; e <= n * n; ++e) CHECK(abs(x[e] - round(x[e])) <= 1e-6);
           // 要求前两行加起来选 3 个，和每行选 1 个矛盾，无解。
           if (n == 1) return;
           a.push_back(vector<double>(n * n + 1));
           a.back()[0] = -3;
           for (int e = 1; e <= 2 * n; ++e) a.back()[e] = -1;
           CHECK(simplex(a).first == -inf);
         });
}
