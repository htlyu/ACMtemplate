#include "tests/test.hpp"
#include "algo/dp/interval_dp.hpp"

// 按定义枚举所有断点，每个区间的花费和最小断点都要一致。
void check_intervals(int n, auto w)
{
  IntervalDp d(n, w);
  vector f(n + 2, vector<int>(n + 2));
  for (int l = n; l; --l)
  {
    CHECK(d.cost(l, l) == 0);
    for (int r = l + 1; r <= n; ++r)
    {
      int best = inf, id = 0;
      for (int k = l; k < r; ++k)
        if (f[l][k] + f[k + 1][r] < best) best = f[l][k] + f[k + 1][r], id = k;
      f[l][r] = best + w(l, r);
      CHECK(d.cost(l, r) == f[l][r]);
      CHECK(d.cut(l, r) == id);
    }
  }
}

// 点 l 到 r 建树，根在第 dep 层，枚举所有树求最少总查找次数。
int naive_tree(const vector<int>& a, int l, int r, int dep)
{
  if (l > r) return 0;
  int best = inf;
  for (int k = l; k <= r; ++k)
  {
    int now = naive_tree(a, l, k - 1, dep + 1) + naive_tree(a, k + 1, r, dep + 1);
    best = min(best, now + a[k] * dep);
  }
  return best;
}

// 一圈石子，枚举每次合并哪两堆相邻的。
int naive_circle(const vector<int>& a)
{
  int n = ssize(a), best = inf;
  if (n == 1) return 0;
  for (int i = 0; i < n; ++i)
  {
    int j = (i + 1) % n;
    vector<int> b = a;
    b[i] += b[j];
    int pay = b[i];
    b.erase(b.begin() + j);
    best = min(best, pay + naive_circle(b));
  }
  return best;
}

void test()
{
  {
    // 每堆 1.34 亿，代价为区间和的平方。分成两个等长区间时最优。
    const int x = 134000000;
    IntervalDp d(16,
                 [&](int l, int r)
                 {
                   int sum = (r - l + 1) * x;
                   return sum * sum;
                 });
    CHECK(d.cost(1, 16) == 480 * x * x && d.cut(1, 16) == 8);
  }
  // 只有一堆，不用合并。
  CHECK(IntervalDp(1, [](int, int) { return 5; }).cost(1, 1) == 0);
  {
    IntervalDp d(2, [](int, int) { return 5; });
    CHECK(d.cost(1, 2) == 5 && d.cut(1, 2) == 1);
  }
  // 全是 0，全部并列。
  check_intervals(30, [](int, int) { return 0; });
  // n 堆都是 1 个：每次合成尽量平衡的两半，有公式。
  {
    int n = 1500;
    IntervalDp d(n, [](int l, int r) { return r - l + 1; });
    for (int len = 1; len <= n; ++len)
    {
      int h = bit_width((u64)len) - 1;
      CHECK(d.cost(1, len) == len * h + 2 * (len - (1LL << h)));
    }
  }

  stress("dp_interval_dp",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 40), kind = rnd(rng, 0, 2);
           int m = kind == 0 ? 1 : kind == 1 ? 20 : 1000000000;
           vector<int> s(n + 1);
           for (int i = 1; i <= n; ++i) s[i] = s[i - 1] + rnd(rng, 0, m);
           record_case(s);
           check_intervals(n, [&](int l, int r) { return s[r] - s[l - 1]; });
           if (kind < 2)
             check_intervals(n, [&](int l, int r)
                             { return (s[r] - s[l - 1]) * (s[r] - s[l - 1]); });
         });

  // 随机的 w：每个小区间带一个非负费用，w(l,r) 是被 l..r 包住的费用之和。
  stress("dp_interval_dp_any",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 14), m = rnd(rng, 0, 1) ? 1 : 1000000000;
           vector w(n + 2, vector<int>(n + 2));
           for (int l = n; l; --l)
             for (int r = l + 1; r <= n; ++r)
             {
               int c = rnd(rng, 0, 3) ? 0 : rnd(rng, 0, m);
               w[l][r] = c + w[l + 1][r] + w[l][r - 1] - w[l + 1][r - 1];
             }
           record_case(w);
           check_intervals(n, [&](int l, int r) { return w[l][r]; });
         });

  stress("dp_interval_dp_tree",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 7);
           vector<int> a(n + 1), s(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, 0, 9), s[i] = s[i - 1] + a[i];
           record_case(a);
           IntervalDp d(n + 1, [&](int l, int r) { return s[r - 1] - s[l - 1]; });
           CHECK(d.cost(1, n + 1) == naive_tree(a, 1, n, 1));
           // 按 cut 还原出的树，总次数也要一样，每个点恰好用一次。
           int sum = 0, used = 0;
           auto dfs = [&](auto self, int l, int r, int dep) -> void
           {
             if (l == r) return;
             int k = d.cut(l, r);
             CHECK(l <= k && k < r);
             sum += a[k] * dep;
             ++used;
             self(self, l, k, dep + 1);
             self(self, k + 1, r, dep + 1);
           };
           dfs(dfs, 1, n + 1, 1);
           CHECK(sum == d.cost(1, n + 1) && used == n);
         });

  stress("dp_interval_dp_circle",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 5);
           vector<int> a(n), s(2 * n + 1);
           for (int& x : a) x = rnd(rng, 0, 9);
           record_case(a);
           for (int i = 1; i <= 2 * n; ++i) s[i] = s[i - 1] + a[(i - 1) % n];
           IntervalDp d(2 * n, [&](int l, int r) { return s[r] - s[l - 1]; });
           int best = inf;
           for (int i = 1; i <= n; ++i) best = min(best, d.cost(i, i + n - 1));
           CHECK(best == naive_circle(a));
         });
}
