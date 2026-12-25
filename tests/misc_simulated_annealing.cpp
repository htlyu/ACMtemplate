#include "tests/test.hpp"
#include "algo/misc/simulated_annealing.hpp"

void test()
{
  // 随机数：范围正确，每个值都出现，次数大致平均。
  SimulatedAnnealing sa(0);
  vector<int> count(7);
  double sum = 0;
  for (int i = 0; i < 70000; ++i)
  {
    int x = sa.below(7);
    double y = sa.real();
    CHECK(0 <= x && x < 7 && 0 <= y && y < 1);
    ++count[x], sum += y;
  }
  for (int x : count) CHECK(9500 < x && x < 10500);
  CHECK(abs(sum / 70000 - 0.5) < 0.01);
  CHECK(sa.below(1) == 0);

  // 接受坏方案的机会约是 e 的 -d/t 次方。
  sa.t = 2;
  int yes = 0;
  for (int i = 0; i < 100000; ++i)
  {
    CHECK(sa.accept(0) && sa.accept(-1e18) && !sa.accept(1e18));
    yes += sa.accept(3);
  }
  CHECK(abs(yes / 1e5 - exp(-1.5)) < 0.01);

  // 恰好走 steps 步，温度从 hot 起一路下降，最后停在 cold。
  vector<double> seen;
  sa.run(100, 1, 200, [&] { seen.push_back(sa.t); });
  CHECK(ssize(seen) == 200 && seen[0] == 100 && abs(seen[100] - 10) < 1e-9);
  CHECK(ranges::is_sorted(seen, greater()) && abs(sa.t - 1) < 1e-9);
  sa.run(5, 1, 0, [&] { CHECK(false); });

  stress("misc_simulated_annealing_assignment",
         [](mt19937_64& rng)
         {
           // n 个人各选一件不同的工作，小规模可以枚举所有排列。
           int n = rnd(rng, 1, 6), hi = rnd(rng, 0, 3) ? 100 : 0;
           vector<vector<int>> c(n, vector<int>(n));
           for (auto& row : c)
             for (int& x : row) x = rnd(rng, -hi, hi);
           auto cost = [&](const vector<int>& p)
           {
             int s = 0;
             for (int i = 0; i < n; ++i) s += c[i][p[i]];
             return s;
           };
           vector<int> p(n);
           iota(p.begin(), p.end(), 0);
           int want = inf;
           do want = min(want, cost(p));
           while (ranges::next_permutation(p).found);

           // 返回一轮找到的最小代价，并核对边走边记的代价没有记错。
           auto solve = [&](int seed)
           {
             SimulatedAnnealing sa(seed);
             vector<int> a(n);
             iota(a.begin(), a.end(), 0);
             auto ans = a;
             int cur = cost(a), best = cur;
             sa.run(100, 1, 1000,
                    [&]
                    {
                      int i = sa.below(n), j = sa.below(n);
                      int d = c[i][a[j]] + c[j][a[i]] - c[i][a[i]] - c[j][a[j]];
                      if (!sa.accept(d)) return;
                      swap(a[i], a[j]);
                      cur += d;
                      if (cur < best) best = cur, ans = a;
                    });
             CHECK(cur == cost(a) && best == cost(ans));
             return pair(best, ans);
           };
           // 同一个种子两次结果完全相同。
           CHECK(solve(1) == solve(1));
           int best = inf;
           for (int seed = 1; seed <= 50 && best != want; ++seed)
             best = min(best, solve(seed).first);
           CHECK(best == want);
         });
  stress("misc_simulated_annealing_tour",
         [](mt19937_64& rng)
         {
           // 环形路线：选一段倒过来，只有两头的边变化。小规模枚举所有顺序。
           int n = rnd(rng, 3, 7);
           vector<pair<int, int>> at(n);
           for (auto& [x, y] : at) x = rnd(rng, 0, 9), y = rnd(rng, 0, 9);
           auto dist = [&](int a, int b)
           { return abs(at[a].first - at[b].first) + abs(at[a].second - at[b].second); };
           auto cost = [&](const vector<int>& p)
           {
             int s = 0;
             for (int i = 0; i < n; ++i) s += dist(p[i], p[(i + 1) % n]);
             return s;
           };
           vector<int> p(n);
           iota(p.begin(), p.end(), 0);
           auto start = p;
           int want = inf;
           do want = min(want, cost(p));
           while (next_permutation(p.begin() + 1, p.end()));
           int best = cost(start);
           for (int seed = 1; seed <= 50 && best != want; ++seed)
           {
             SimulatedAnnealing sa(seed);
             p = start;
             int cur = cost(p);
             sa.run(10, 0.1, 1000,
                    [&]
                    {
                      int i = sa.below(n - 1) + 1, j = sa.below(n - 1) + 1;
                      if (i > j) swap(i, j);
                      int a = p[i - 1], b = p[(j + 1) % n];
                      int d =
                          dist(a, p[j]) + dist(p[i], b) - dist(a, p[i]) - dist(p[j], b);
                      if (!sa.accept(d)) return;
                      reverse(p.begin() + i, p.begin() + j + 1);
                      cur += d, best = min(best, cur);
                    });
             CHECK(cur == cost(p));
           }
           CHECK(best == want);
         });
  stress("misc_simulated_annealing_split",
         [](mt19937_64& rng)
         {
           // 分成两组，两组之和尽量接近。小规模枚举所有分法。
           int n = rnd(rng, 1, 8), sum = 0, want = inf;
           vector<int> a(n);
           for (int& x : a) x = rnd(rng, 0, 50), sum += x;
           for (int m = 0; m < 1 << n; ++m)
           {
             int s = 0;
             for (int i = 0; i < n; ++i) s += m >> i & 1 ? a[i] : -a[i];
             want = min(want, abs(s));
           }
           int best = sum;
           for (int seed = 1; seed <= 50 && best != want; ++seed)
           {
             SimulatedAnnealing sa(seed);
             vector<int> side(n, 1);
             int gap = sum;
             sa.run(50, 0.5, 1000,
                    [&]
                    {
                      int i = sa.below(n), to = gap - 2 * side[i] * a[i];
                      if (!sa.accept(abs(to) - abs(gap))) return;
                      side[i] = -side[i], gap = to, best = min(best, abs(gap));
                    });
           }
           CHECK(best == want);
         });
  stress("misc_simulated_annealing_point",
         [](mt19937_64& rng)
         {
           // 找到所有点的距离之和最小的位置，一维时答案是中位数。
           int n = rnd(rng, 1, 9);
           vector<double> x(n);
           for (double& v : x) v = rnd(rng, -100, 100);
           auto cost = [&](double p)
           {
             double s = 0;
             for (double v : x) s += abs(p - v);
             return s;
           };
           double want = inf;
           for (double v : x) want = min(want, cost(v));
           SimulatedAnnealing sa(rnd(rng, 0, 1000000000));
           double p = 0, cur = cost(p), best = cur;
           // 温度同时当步子的大小：先大步找方向，后小步调精度。
           sa.run(100, 1e-6, 10000,
                  [&]
                  {
                    double q = p + (sa.real() * 2 - 1) * sa.t, now = cost(q);
                    if (!sa.accept(now - cur)) return;
                    p = q, cur = now, best = min(best, cur);
                  });
           CHECK(best > want - 1e-9 && best < want + 1e-3);
         });
}
