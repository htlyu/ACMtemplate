#include "tests/test.hpp"
#include "algo/graph/assignment.hpp"
#include "algo/graph/balanced_assignment.hpp"
using Table = vector<vector<int>>;
constexpr i128 neg = -(i128(1) << 120);
// 以已占列集合为状态。每一步固定下一行并尝试所有可用列。
static void ordinary(mt19937_64& rng)
{
  int n = rnd(rng, 0, 9);
  Table w(n + 1, vector<int>(n + 1, -inf));
  int mode = rng() % 5;
  // 一半取端点附近的值，制造大量相等的权值。
  auto score = [&]() -> int
  {
    constexpr int big = 1000000000;
    return rng() % 2 ? rnd(rng, -1, 1) * (big - 1) + rnd(rng, -1, 1)
                     : rnd(rng, -big, big);
  };
  for (int i = 1; i <= n; ++i)
  {
    w[i][0] = score();
    for (int j = 1; j <= n; ++j)
    {
      if (mode == 0 && rng() % 4) continue;
      if (mode == 1 && j == n) continue;
      if (mode == 2 && i != j && rng() % 3 == 0) continue;
      w[i][j] = mode == 3 ? int64_t(rng() % 3) - 1 : score();
    }
  }
  record_case(n, mode);
  for (int i = 1; i <= n; ++i)
    for (int j = 1; j <= n; ++j)
      if (w[i][j] != -inf) record_case(i, j, w[i][j]);
  vector<i128> dp(1LL << n, neg);
  dp[0] = 0;
  for (int s = 0; s < ssize(dp); ++s)
  {
    if (dp[s] == neg) continue;
    int row = 1 + popcount(u64(s));
    for (int j = 1; j <= n; ++j)
      if (int bit = 1LL << (j - 1); !(s & bit) && w[row][j] != -inf)
        dp[s | bit] = max(dp[s | bit], dp[s] + w[row][j]);
  }
  auto check = [&](auto solve)
  {
    auto a = solve(w);
    CHECK(bool(a) == (dp.back() != neg));
    if (!a) return;
    CHECK(a->weight == dp.back() && ssize(a->right) == n + 1 && a->right[0] == 0);
    i128 total = 0;
    int used = 0;
    for (int j = 1; j <= n; ++j)
    {
      int i = a->right[j];
      CHECK(1 <= i && i <= n && w[i][j] != -inf);
      CHECK((used >> i & 1) == 0);
      used |= 1LL << i;
      total += w[i][j];
    }
    CHECK(total == a->weight);
  };
  check(maximum_assignment);
}
// 两表各半的测试只用正常范围的权值，绝对值不超过 B。
constexpr int B = 1'000'000'000;
static int normal_label(mt19937_64& rng)
{
  constexpr int edge[] = {-B, 1 - B, 2 - B, -1, 0, 1, B - 2, B - 1, B};
  return rng() % 2 ? edge[rng() % 9] : rnd(rng, -B, B);
}
static void balanced(mt19937_64& rng)
{
  int n = 2 * rnd(rng, 0, 4);
  int mode = rng() % 6;
  Table a(n + 1, vector<int>(n + 1)), b = a;
  for (int i = 1; i <= n; ++i)
  {
    a[i][0] = normal_label(rng);
    b[i][0] = normal_label(rng);
    for (int j = 1; j <= n; ++j)
    {
      if (mode == 0)
      {
        a[i][j] = int64_t(rng() % 3) - 1;
        b[i][j] = int64_t(rng() % 3) - 1;
      }
      else if (mode == 1)
      {
        a[i][j] = i == j ? 0 : -B;
        b[i][j] = j == ((i - 1) ^ 1) + 1 ? 0 : -B;
      }
      else if (mode == 2)
      {
        a[i][j] = normal_label(rng);
        b[i][j] = a[i][j];
      }
      else if (mode == 3)
      {
        a[i][j] = int64_t(rng() % 10000) - B;
        b[i][j] = B - int64_t(rng() % 10000);
      }
      else
      {
        a[i][j] = normal_label(rng);
        b[i][j] = normal_label(rng);
      }
    }
  }
  record_case(n, mode, a, b);
  vector dp(1LL << n, vector<i128>(n / 2 + 1, neg));
  dp[0][0] = 0;
  for (int s = 0; s < ssize(dp); ++s)
  {
    int row = 1 + popcount(u64(s));
    for (int j = 1; j <= n; ++j)
      if (int bit = 1LL << (j - 1); !(s & bit))
      {
        auto& target = dp[s | bit];
        for (int k = 0; k <= n / 2; ++k)
          if (dp[s][k] != neg)
          {
            target[k] = max(target[k], dp[s][k] + a[row][j]);
            if (k < n / 2) target[k + 1] = max(target[k + 1], dp[s][k] + b[row][j]);
          }
      }
  }
  i128 optimum = dp.back().back();
  auto check = [&](auto solve)
  {
    CHECK(solve(a, b) == optimum);
    if (n && mode == 4) CHECK(solve(b, a) == optimum);
  };
  check(balanced_assignment);
}
void test()
{
  // 第一行可选 2 或 3，后两行都只能选 1。已匹配列同距时不能中断松弛。
  CHECK(
      !maximum_assignment({{}, {0, -inf, 1, 1}, {0, 1, -inf, -inf}, {0, 1, -inf, -inf}}));
  auto sparse = maximum_assignment(
      {{}, {0, 0, -1, 0, -1}, {0, 1, 1, -1, 1}, {0, 1, 0, -1, -1}, {0, 0, 0, 1, 1}});
  CHECK(sparse && sparse->weight == 3);
  for (int n : {6, 18, 42})
  {
    Table a(n + 1, vector<int>(n + 1, -B)), b = a;
    for (int i = 1; i <= n; ++i)
    {
      a[i][i] = B;
      b[i][((i - 1) ^ 1) + 1] = B;
    }
    CHECK(balanced_assignment(a, b) == (n - 1) * B - B);
  }
  for (auto [n, g] : {pair{12, 4}, pair{14, 4}, pair{16, 5}})
  {
    // 便宜的 A 只留在本余类，便宜的 B 使余类加一。
    // 所以每个全便宜环中 B 个数都是 g 的倍数，第一组仅查奇偶无效。
    Table a(n + 1, vector<int>(n + 1, -1000)), b = a;
    for (int i = 1; i <= n; ++i)
      for (int j = 1; j <= n; ++j)
      {
        if (i % g == j % g) a[i][j] = i == j ? 0 : -1;
        if ((i + 1) % g == j % g) b[i][j] = 0;
      }
    CHECK(balanced_assignment(a, b) == -1000);
    CHECK(balanced_assignment(b, a) == -1000);
  }
  {
    int n = 24;
    Table a(n + 1, vector<int>(n + 1)), b = a;
    for (int i = 1; i <= n; ++i)
      for (int j = 1; j <= n; ++j) b[i][j] = j <= 7 ? 100 : -100;
    CHECK(balanced_assignment(a, b) == 200);
  }
  CHECK(maximum_assignment({})->right == vector<int>{0});
  CHECK(balanced_assignment({}, {}) == 0);
  Table a{{}, {0, 0, -B}, {0, -B, 0}}, b{{}, {0, -B, 0}, {0, 0, -B}};
  CHECK(balanced_assignment(a, b) == -B);
  stress("graph_assignment_sparse", ordinary);
  stress("graph_assignment_balance", balanced);
}
