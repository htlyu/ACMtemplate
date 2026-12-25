#include "tests/test.hpp"
#include "algo/dp/slope_trick.hpp"

void test()
{
  // 刚建好时处处是 0。
  SlopeTrick s;
  CHECK(s.low == 0 && s.at(-5) == 0 && s.argmin() == pair(-inf, inf));
  s.prefix_min(), s.suffix_min(), s.slide(-3, 4);
  CHECK(s.at(9) == 0 && s.argmin() == pair(-inf, inf));

  // 坐标到 ±10⁹。
  SlopeTrick t;
  const int big = 1000000000;
  t.add_abs(big), t.add_abs(-big);
  CHECK(t.low == 2 * big && t.argmin() == pair(-big, big));
  CHECK(t.at(2 * big) == 4 * big && t.at(0) == 2 * big);

  using Ans = pair<int, vector<int>>;
  CHECK(make_nondecreasing({0}) == Ans{0, {0}});
  CHECK(make_nondecreasing({0, -7}) == Ans{0, {0, -7}});
  CHECK(make_nondecreasing({0, 4, 4, 4}) == Ans{0, {0, 4, 4, 4}});
  CHECK(make_nondecreasing({0, 3, 1, 2}).first == 2);

  // 长的递减序列：全部改成中位数，代价是 n²/4。
  int n = 200000;
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) a[i] = n - i;
  auto [cost, b] = make_nondecreasing(a);
  CHECK(cost == n * n / 4 && is_sorted(b.begin() + 1, b.end()));

  // 和逐点存的函数表对拍。表比检查的范围宽，平移时边界的误差进不来。
  stress("dp_slope_trick",
         [](mt19937_64& rng)
         {
           const int W = 300, C = 130;
           vector<int> f(2 * W + 1);
           SlopeTrick s;
           int m = rnd(rng, 1, 30), lim = rnd(rng, 0, 1) ? 3 : 20;
           while (m--)
           {
             int op = rnd(rng, 0, 9), a = rnd(rng, -lim, lim), b = rnd(rng, -3, 3);
             record_case(op, a, b);
             vector<int> g(2 * W + 1, inf);
             if (op <= 6)
             {
               if (op <= 2) s.add_abs(a);
               else if (op <= 4) s.add_right(a);
               else s.add_left(a);
               for (int x = -W; x <= W; ++x)
               {
                 int d = x - a;
                 g[x + W] = f[x + W] + (op <= 2 ? abs(d) : max(0LL, op <= 4 ? d : -d));
               }
             }
             else if (op == 7)
             {
               // 有时是整体平移，有时是一段区间。
               int c = rnd(rng, b, 3);
               s.slide(b, c);
               for (int x = -W; x <= W; ++x)
                 for (int y = max(-W, x - c); y <= min(W, x - b); ++y)
                   g[x + W] = min(g[x + W], f[y + W]);
             }
             else if (op == 8)
             {
               s.prefix_min();
               partial_sum(f.begin(), f.end(), g.begin(),
                           [](int x, int y) { return min(x, y); });
             }
             else
             {
               s.suffix_min();
               partial_sum(f.rbegin(), f.rend(), g.rbegin(),
                           [](int x, int y) { return min(x, y); });
             }
             f = g;
             int low = *min_element(f.begin() + W - C, f.begin() + W + C + 1);
             int l = -C, r = C;
             while (f[l + W] != low) ++l;
             while (f[r + W] != low) --r;
             CHECK(s.low == low);
             CHECK(s.argmin() == pair(l == -C ? -inf : l, r == C ? inf : r));
             for (int k = 0; k < 4; ++k)
             {
               int x = rnd(rng, -C, C);
               CHECK(s.at(x) == f[x + W]);
             }
             // 说明里的改法：只在 [A, B] 里取最小值，夹住最低段左端即可。
             int A = rnd(rng, -C, C), B = rnd(rng, A, C);
             int x = clamp(s.argmin().first, A, B);
             CHECK(s.at(x) == *min_element(f.begin() + A + W, f.begin() + B + W + 1));
           }
         });

  // 最优方案总能只用原来出现过的数，按这个做二重循环的 DP。
  stress("dp_slope_trick_nondecreasing",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 30), kind = rnd(rng, 0, 5);
           int lim = kind == 0 ? 1000000000 : kind == 1 ? 0 : rnd(rng, 1, 20);
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -lim, lim);
           if (kind == 2) sort(a.begin() + 1, a.end());
           if (kind == 3) sort(a.begin() + 1, a.end(), greater<>());
           record_case(a);
           auto v = a;
           ranges::sort(v);
           vector<int> f(v.size());
           for (int i = 1; i <= n; ++i)
           {
             int low = inf;
             for (int j = 0; j < ssize(v); ++j)
             {
               low = min(low, f[j]);
               f[j] = low + abs(a[i] - v[j]);
             }
           }
           auto [cost, b] = make_nondecreasing(a);
           CHECK(cost == ranges::min(f));
           CHECK(ssize(b) == n + 1 && is_sorted(b.begin() + 1, b.end()));
           int sum = 0;
           for (int i = 1; i <= n; ++i) sum += abs(a[i] - b[i]);
           CHECK(sum == cost);

           // 说明里的改法：相邻两数之差不超过 d，和值域 DP 对拍。
           if (lim > 20) return;
           int d = rnd(rng, 0, 3);
           SlopeTrick s;
           vector<int> g(2 * lim + 1);
           for (int i = 1; i <= n; ++i)
           {
             s.slide(-d, d);
             s.add_abs(a[i]);
             vector<int> h(2 * lim + 1, inf);
             for (int x = 0; x <= 2 * lim; ++x)
             {
               for (int y = max(0LL, x - d); y <= min(2 * lim, x + d); ++y)
                 h[x] = min(h[x], g[y]);
               h[x] += abs(x - lim - a[i]);
             }
             g = h;
           }
           CHECK(s.low == ranges::min(g));

           // 说明里的改法：严格递增先减 i，不增先取相反数。都和值域 DP 对拍。
           for (int dir : {1, -1})
           {
             int V = lim + n, gap = dir == 1;
             auto c = a;
             for (int i = 1; i <= n; ++i) c[i] = dir * a[i] - gap * i;
             auto [cost2, b2] = make_nondecreasing(c);
             int sum2 = 0;
             for (int i = 1; i <= n; ++i)
             {
               b2[i] = dir * (b2[i] + gap * i), sum2 += abs(b2[i] - a[i]);
               if (i > 1) CHECK(dir == 1 ? b2[i - 1] < b2[i] : b2[i - 1] >= b2[i]);
             }
             // h[x]：最后一个数恰好是 x 时的最小代价。
             vector<int> h(2 * V + 1);
             for (int i = 1; i <= n; ++i)
             {
               vector<int> t(2 * V + 1, inf);
               for (int x = 0; x <= 2 * V; ++x)
               {
                 int l = dir == 1 ? 0 : x, r = dir == 1 ? x - 1 : 2 * V;
                 if (i == 1) l = r = x;
                 for (int y = l; y <= r; ++y) t[x] = min(t[x], h[y]);
                 if (t[x] < inf) t[x] += abs(x - V - a[i]);
               }
               h = t;
             }
             CHECK(cost2 == ranges::min(h) && sum2 == cost2);
           }
         });
}
