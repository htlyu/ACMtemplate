#include "tests/test.hpp"
#include "algo/math/exgcd.hpp"
#include "algo/linear_algebra/matrix_inverse.hpp"

using Table = vector<vector<int>>;

// 按定义相乘，两边乘起来都应当是单位矩阵，元素都在 0 到 mod-1。
void check_inverse(const Table& a, const Table& b, int mod)
{
  int n = ssize(a) - 1;
  CHECK(ssize(b) == n + 1);
  for (int i = 1; i <= n; ++i)
  {
    CHECK(ssize(b[i]) == n + 1);
    for (int j = 1; j <= n; ++j)
    {
      CHECK(0 <= b[i][j] && b[i][j] < mod);
      int s = 0, t = 0;
      for (int k = 1; k <= n; ++k)
      {
        s = (s + a[i][k] % mod * b[k][j]) % mod;
        t = (t + b[i][k] * (a[k][j] % mod)) % mod;
      }
      CHECK((s + mod) % mod == (i == j) && (t + mod) % mod == (i == j));
    }
  }
}

void test()
{
  const vector<int> primes{2, 3, 998244353, 1000000007, 1999999973};
  for (int p : primes)
  {
    CHECK(matrix_inverse({{}}, p).has_value());
    CHECK(!matrix_inverse({{}, {0, p}}, p));
    CHECK((*matrix_inverse({{}, {0, 1 - p}}, p))[1][1] == 1);
    // 左上角是 0，必须换行。
    Table a{{}, {0, 0, 1}, {0, 1, 0}};
    check_inverse(a, *matrix_inverse(a, p), p);
    CHECK(!matrix_inverse({{}, {0, 1, 1}, {0, 1, 1}}, p));
    // 对角线是 0，其余是 p-1。它的行列式是 ±(n-1)。
    a.assign(41, vector<int>(41, p - 1));
    CHECK(!matrix_inverse(a, p));
    for (int i = 1; i <= 40; ++i) a[i][i] = 0;
    auto b = matrix_inverse(a, p);
    CHECK(b.has_value() == (39 % p != 0));
    if (b) check_inverse(a, *b, p);
    // 轮换排列矩阵，每一步都要换行，逆矩阵就是转置。
    a.assign(41, vector<int>(41));
    for (int i = 1; i <= 40; ++i) a[i][i % 40 + 1] = 1;
    b = matrix_inverse(a, p);
    CHECK(b.has_value());
    for (int i = 1; i <= 40; ++i)
      for (int j = 1; j <= 40; ++j) CHECK((*b)[i][j] == a[j][i]);
  }
  stress("linear_algebra_matrix_inverse_brute",
         [](mt19937_64& rng)
         {
           const array<int, 4> small{2, 3, 5, 7};
           int p = small[rnd(rng, 0, 3)], n = rnd(rng, 0, p < 5 ? 5 : 3);
           int zero = rnd(rng, 0, 2), big = rnd(rng, 0, 1) ? 10 : 1000000000;
           Table a(n + 1, vector<int>(n + 1));
           for (int i = 1; i <= n; ++i)
             for (int j = 1; j <= n; ++j)
               a[i][j] = rnd(rng, 0, 3) < zero ? 0 : rnd(rng, -big, big);
           record_case(a, p);
           // 没有逆，等价于有不全为 0 的 x 使每一行的和都是 0。
           bool singular = false;
           vector<int> x(n + 1);
           while (true)
           {
             int j = n;
             while (j && x[j] == p - 1) x[j--] = 0;
             if (!j) break;
             ++x[j];
             bool all = true;
             for (int i = 1; i <= n; ++i)
             {
               int s = 0;
               for (int k = 1; k <= n; ++k) s += a[i][k] % p * x[k];
               all &= s % p == 0;
             }
             singular |= all;
           }
           auto b = matrix_inverse(a, p);
           CHECK(b.has_value() == !singular);
           if (b) check_inverse(a, *b, p);
         });
  stress("linear_algebra_matrix_inverse_large",
         [&](mt19937_64& rng)
         {
           // 从对角线为 1 的上三角出发，做随机行变换，一定可逆。
           int p = primes[rnd(rng, 0, ssize(primes) - 1)], n = rnd(rng, 1, 20);
           Table a(n + 1, vector<int>(n + 1));
           for (int i = 1; i <= n; ++i)
           {
             a[i][i] = 1;
             for (int j = i + 1; j <= n; ++j) a[i][j] = rnd(rng, 0, p - 1);
           }
           for (int i = n; i; --i)
             for (int k = 1; k < i; ++k)
             {
               int t = rnd(rng, 0, p - 1);
               for (int j = k; j <= n; ++j) a[i][j] = (a[i][j] + t * a[k][j]) % p;
             }
           bool singular = rnd(rng, 0, 3) == 0;
           if (singular)
           {
             // 把一行改成另外两行的组合，n 小时就是 0 或另一行的倍数。
             int i = rnd(rng, 1, n), t = rnd(rng, 0, p - 1);
             int u = i % n + 1, v = u % n + 1;
             for (int j = 1; j <= n; ++j)
               a[i][j] = ((u == i ? 0 : a[u][j] * t) + (v == i ? 0 : a[v][j])) % p;
           }
           shuffle(a.begin() + 1, a.end(), rng);
           for (auto& v : a)
             for (int& x : v) x -= rnd(rng, 0, 1) * p;
           record_case(a, p);
           auto b = matrix_inverse(a, p);
           CHECK(b.has_value() == !singular);
           if (b) check_inverse(a, *b, p);
         });
}
