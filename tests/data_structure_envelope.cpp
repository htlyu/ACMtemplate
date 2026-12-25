#include "tests/test.hpp"
#include "algo/data_structure/li_chao.hpp"
#include "algo/data_structure/li_chao_segments.hpp"
#include "algo/data_structure/prefix_dot_product.hpp"
#include "algo/data_structure/visible_slopes.hpp"

void test()
{
  LiChao<> wide(-1000000000, 1000000000);
  CHECK(wide.query(0) == 0);
  wide.add({1, 0});
  wide.add({-1, 0});
  CHECK(wide.query(-1000000000) == 2 && wide.query(1000000000) == 1);
  CHECK(wide.query(0) == 1);
  LiChaoSegments segments(-10, 10);
  segments.add(-5, -7, 5, -7);
  segments.add(1, -7, 1, -8);
  CHECK(segments.query(1) == 1 && segments.query(-6) == 0);
  CHECK(prefix_dot_product({{2, 1, 3, 0}, {-5, 2, -2, 0}}) == vector<int>({6, 10}));
  CHECK(prefix_dot_product({}).empty());
  VisibleSlopes h(4);
  h.set(3, 6);
  h.set(1, 2);
  CHECK(h.visible() == 1);
  h.set(1, 0);
  CHECK(h.visible() == 1);

  stress("li_chao",
         [&](mt19937_64& rng)
         {
           bool minimum = rng() & 1;
           int n = rnd(rng, 1, 30);
           record_case(n, minimum);
           LiChao<> tree(-n, n, minimum);
           vector<array<int, 4>> lines;
           for (int t = 1; t <= 60; ++t)
           {
             int k = rnd(rng, -10, 10), b = rnd(rng, -15, 15);
             RealLine line{k / 4.0L, b / 4.0L};
             int l = -n, r = n;
             if (rng() & 1)
             {
               CHECK(tree.add(line) == t);
             }
             else
             {
               l = rnd(rng, -n, n);
               r = rnd(rng, l, n);
               CHECK(tree.add(line, l, r) == t);
             }
             lines.push_back({k, b, l, r});
             int x = rnd(rng, -n, n), id = 0, best = 0;
             for (int i = 1; i <= t; ++i)
             {
               auto [a, c, u, v] = lines[i - 1];
               if (x < u || x > v) continue;
               int value = a * x + c;
               if (!id || (minimum ? value < best : value > best))
               {
                 id = i;
                 best = value;
               }
             }
             CHECK(tree.query(x) == id);
             if (id) CHECK(tree.value(id, x) * 4 == best);
           }
         });

  stress("li_chao_segments",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 14);
           bool minimum = rng() & 1;
           record_case(n, minimum);
           LiChaoSegments tree(1, n, minimum);
           vector<array<int, 4>> lines;
           for (int t = 1; t <= 30; ++t)
           {
             int a = rnd(rng, 1, n), b = rnd(rng, -10, 10);
             int c = rnd(rng, 1, n), d = rnd(rng, -10, 10);
             CHECK(tree.add(a, b, c, d) == t);
             if (c < a) swap(a, c), swap(b, d);
             lines.push_back({a, b, c, d});
             for (int x = 1; x <= n; ++x)
             {
               int best = 0, num = 0, den = 1;
               for (int i = 1; i <= t; ++i)
               {
                 auto [l, u, r, v] = lines[i - 1];
                 if (x < l || r < x) continue;
                 int p = (r - x) * u + (x - l) * v, q = r - l;
                 if (!q) p = minimum ? min(u, v) : max(u, v), q = 1;
                 int diff = p * den - num * q;
                 if (!best || (minimum ? diff < 0 : diff > 0)) best = i, num = p, den = q;
               }
               CHECK(tree.query(x) == best);
               if (best)
               {
                 auto val = tree.value(best, x);
                 CHECK(val.num * den == val.den * num);
               }
             }
           }
         });

  stress("prefix_dot_product",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 100);
           record_case(n);
           vector<array<int, 4>> ops;
           vector<int> ans;
           for (int i = 1; i <= n; ++i)
           {
             int x = rnd(rng, -1000000000, 1000000000);
             int y = rnd(rng, -1000000000, 1000000000);
             int a = rnd(rng, -10, 10), b = rnd(rng, -10, 10);
             if (!(rng() % 4)) a *= 100000000, b *= 100000000;
             ops.push_back({x, y, a, b});
             int best = a * x + b * y;
             for (auto [u, v, old_a, old_b] : ops) best = max(best, a * u + b * v);
             ans.push_back(best);
           }
           CHECK(prefix_dot_product(ops) == ans);
         });

  stress("visible_slopes",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 60);
           record_case(n);
           vector<int> a(n + 1);
           VisibleSlopes t(n);
           for (int i = 0; i < 80; ++i)
           {
             int x = rnd(rng, 1, n), h = rnd(rng, 0, 20);
             if (!(rng() % 15)) h = 1000000000 - x;
             t.set(x, h);
             a[x] = h;
             int count = 0, peak = 1;
             for (int j = 1; j <= n; ++j)
             {
               if (!a[j]) continue;
               if (!count ||
                   static_cast<i128>(a[j]) * peak > static_cast<i128>(a[peak]) * j)
                 peak = j, ++count;
             }
             CHECK(t.visible() == count);
           }
         });
}
