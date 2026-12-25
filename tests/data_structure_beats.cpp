#include "tests/test.hpp"
#include "algo/data_structure/segment_beats.hpp"

void test()
{
  // 恰好压到次大值时必须递归，以便正确合并最大值组及递减次数。
  SegmentBeats tree({0, 8, 5, 8, 0});
  tree.chmin(1, 4, 5);
  tree.add(1, 4, 10);
  tree.chmax(1, 4, 14);
  tree.chmin(1, 4, 14);
  CHECK(tree.query(1, 4).sum == 56);
  CHECK(tree.query(1, 4).history == 15);
  CHECK(tree.cap_count(1) == 2 && tree.cap_count(2) == 1 && tree.cap_count(4) == 0);
  const int hi = 1e9, lo = -hi - 1;
  SegmentBeats wide({0, hi, lo, hi});
  CHECK(wide.query(1, 3).sum == hi * 2 + lo);
  CHECK(wide.query(1, 3).second_max == lo);
  wide.chmin(1, 3, hi - 1);
  CHECK(wide.query(1, 2).sum == -2);

  stress("segment_beats",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 40);
           bool initial = rng() & 1;
           record_case(n, initial);
           vector<int> a(n + 1), active(n + 1, initial), caps(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -7, 7);
           vector<int> history = a;
           auto t = initial ? SegmentBeats(a) : SegmentBeats(n);
           auto verify = [&](int l, int r)
           {
             vector<int> values;
             int best = LLONG_MIN;
             for (int i = l; i <= r; ++i)
               if (active[i])
               {
                 values.push_back(a[i]);
                 best = max(best, history[i]);
               }
             auto q = t.query(l, r);
             CHECK(q.count == static_cast<int>(values.size()));
             CHECK(q.sum == accumulate(values.begin(), values.end(), 0LL));
             if (!values.empty())
             {
               sort(values.begin(), values.end());
               CHECK(q.mx == values.back() && q.mn == values.front());
               CHECK(q.history == best);
               CHECK(q.high_count == count(values.begin(), values.end(), q.mx));
               CHECK(q.low_count == count(values.begin(), values.end(), q.mn));
               if (q.mx != q.mn)
               {
                 CHECK(q.second_max == values[values.size() - q.high_count - 1]);
                 CHECK(q.second_min == values[q.low_count]);
               }
             }
           };
           for (int t1 = 0; t1 < 200; ++t1)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n), v = rnd(rng, -30, 30);
             if (rng() % 3 == 0) l = 1, r = n;
             int op = rnd(rng, 0, 11);
             if (op == 0)
             {
               t.insert(l, v);
               active[l] = 1;
               caps[l] = 0;
               history[l] = a[l] = v;
             }
             else if (op <= 9)
             {
               if (op <= 3) t.add(l, r, v);
               else if (op <= 6) t.chmin(l, r, v);
               else t.chmax(l, r, v);
               for (int i = l; i <= r; ++i)
                 if (active[i])
                 {
                   if (op <= 3) a[i] += v;
                   else if (op <= 6)
                   {
                     caps[i] += a[i] > v;
                     a[i] = min(a[i], v);
                   }
                   else a[i] = max(a[i], v);
                   history[i] = max(history[i], a[i]);
                 }
             }
             else
             {
               verify(l, r);
               CHECK(t.cap_count(l) == caps[l]);
             }
             verify(1, n);
           }
           for (int i = 1; i <= n; ++i)
           {
             verify(i, i);
             CHECK(t.cap_count(i) == caps[i]);
           }
         });
}
