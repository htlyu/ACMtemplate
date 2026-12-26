#include "tests/test.hpp"
#include "algo/linear_algebra/xor_basis.hpp"
#include "algo/linear_algebra/xor_walk.hpp"
#include "algo/linear_algebra/range_xor.hpp"
#include "algo/linear_algebra/wide_xor_basis.hpp"

void test()
{
  XorBasis full;
  CHECK(!full.min_xor() && full.kth(1, true) == 0);
  for (int i = 0; i < 62; ++i) CHECK(full.insert(1ULL << i));
  int bound = 1LL << 62;
  CHECK(full.kth(bound - 1) == bound - 1);
  CHECK(!full.kth(bound));
  CHECK(!full.insert(0));
  CHECK(full.min_xor() == 0 && full.kth(bound) == bound - 1 && !full.kth(bound + 1));
  CHECK(full.insert(1ULL << 62));
  CHECK(full.min_xor() == 0 && full.kth(LLONG_MAX) == LLONG_MAX - 1);
  CHECK(full.kth(LLONG_MAX, true) == LLONG_MAX - 1);
  CHECK(full.insert(1ULL << 63));
  CHECK(full.min_xor() == 0 && full.kth(1234) == 1233);
  CHECK(full.max_xor() == ULLONG_MAX && !full.insert(ULLONG_MAX));
  CHECK(WideXorBasis(0).max_xor().empty());
  CHECK(!max_xor_walk(2, {}, 1, 2));
  // 边权是 int，-1 的二进制 64 位全是 1。
  CHECK(max_xor_walk(1, {{1, 1, -1}}, 1, 1) == ULLONG_MAX);

  stress("xor_basis",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 9);
           XorBasis basis;
           vector<u64> all{0};
           bool wide = rng() & 1;
           for (int i = 0; i < n; ++i)
           {
             u64 x = wide ? rng() : rng() % 64;
             bool present = ranges::find(all, x) != all.end();
             CHECK(basis.contains(x) == present);
             CHECK(basis.insert(x) != present);
             int size = all.size();
             for (int j = 0; j < size; ++j) all.push_back(all[j] ^ x);
           }
           u64 seed = rng(), best = seed;
           for (u64 x : all) best = max(best, x ^ seed);
           CHECK(basis.max_xor(seed) == best);
           all.erase(all.begin());
           ranges::sort(all);
           all.erase(unique(all.begin(), all.end()), all.end());
           if (!all.empty()) CHECK(basis.min_xor() == all[0]);
           CHECK(!basis.kth(all.size() + 1));
           for (int i = 0; i < ssize(all); ++i) CHECK(basis.kth(i + 1) == all[i]);
         });
  stress("wide_xor_basis",
         [](mt19937_64& rng)
         {
           int bits = rnd(rng, 1, 190), n = rnd(rng, 1, 9);
           WideXorBasis basis(bits);
           using Words = array<u64, 3>;
           vector<Words> values(1);
           for (int i = 0; i < n; ++i)
           {
             vector<u64> b((bits + 63) / 64);
             Words words{};
             for (int j = 0; j < bits; ++j)
               if (rng() & 1)
               {
                 b[j / 64] |= 1ULL << (j % 64);
                 words[2 - j / 64] |= 1ULL << (j % 64);
               }
             CHECK(basis.insert(b) == (ranges::find(values, words) == values.end()));
             int size = values.size();
             for (int j = 0; j < size; ++j)
             {
               auto x = values[j];
               for (int k = 0; k < 3; ++k) x[k] ^= words[k];
               values.push_back(x);
             }
           }
           auto ans = basis.max_xor();
           auto expected = ranges::max(values);
           CHECK(ssize(ans) == (bits + 63) / 64);
           for (int i = 0; i < ssize(ans); ++i) CHECK(ans[i] == expected[2 - i]);
         });
  stress("range_xor",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 14);
           vector<u64> a(n + 1), expected;
           for (u64& x : a) x = rng();
           vector<pair<int, int>> q;
           for (int t = 0; t < 20; ++t)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             q.emplace_back(l, r);
             u64 best = 0;
             for (int s = 1; s < (1LL << (r - l + 1)); ++s)
             {
               u64 x = 0;
               for (int i = l; i <= r; ++i)
                 if (s >> (i - l) & 1) x ^= a[i];
               best = max(best, x);
             }
             expected.push_back(best);
           }
           CHECK(range_xor_max(a, q) == expected);
         });

  stress("xor_walk",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 9), m = rnd(rng, 0, 18);
           int a = rnd(rng, 1, n), b = rnd(rng, 1, n);
           vector<array<int, 3>> edges(m);
           for (auto& [u, v, w] : edges)
             u = rnd(rng, 1, n), v = rnd(rng, 1, n), w = rng() & 31;
           vector seen(n + 1, vector<bool>(32));
           vector<pair<int, u64>> q{{a, 0}};
           seen[a][0] = true;
           optional<u64> best;
           for (int i = 0; i < ssize(q); ++i)
           {
             auto [u, x] = q[i];
             if (u == b && (!best || *best < x)) best = x;
             for (auto [v, w, cost] : edges)
             {
               if (v != u && w != u) continue;
               int y = u == v ? w : v;
               if (!seen[y][x ^ cost])
               {
                 seen[y][x ^ cost] = true;
                 q.emplace_back(y, x ^ cost);
               }
             }
           }
           CHECK(max_xor_walk(n, edges, a, b) == best);
         });
}
