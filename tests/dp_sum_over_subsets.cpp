#include "tests/test.hpp"
#include "algo/dp/sum_over_subsets.hpp"

// 按定义算：枚举所有数对，t 是 s 的子集（或超集）就用 op 合进来。
template <class T> vector<T> slow_sos(const vector<T>& f, bool super, T zero, auto op)
{
  int n = f.size();
  vector<T> g(n, zero);
  for (int s = 0; s < n; ++s)
    for (int t = 0; t < n; ++t)
      if ((s & t) == (super ? s : t)) g[s] = op(g[s], f[t]);
  return g;
}

void test()
{
  // 只有空集。
  vector<int> f{7};
  sos_subset_sum(f), sos_superset_sum(f), sos_subset_diff(f), sos_superset_diff(f);
  CHECK(f == vector<int>{7});

  f = {1, 2, 3, 4};
  sos_subset_sum(f);
  CHECK(f == vector<int>{1, 3, 4, 10});
  f = {1, 2, 3, 4};
  sos_superset_sum(f);
  CHECK(f == vector<int>{10, 6, 7, 4});

  // 大长度，位数一奇一偶。全是 10⁹ 时，p 个元素的集合有 2ᵖ 个子集。
  for (int k : {19, 20})
  {
    int n = 1 << k, v = 1000000000;
    vector<int> a(n, v), b = a;
    sos_subset_sum(a), sos_superset_sum(b);
    for (int s = 0; s < n; ++s)
    {
      int p = __builtin_popcountll(s);
      CHECK(a[s] == v << p && b[s] == v << (k - p));
    }
    sos_subset_diff(a), sos_superset_diff(b);
    CHECK(a == vector<int>(n, v) && b == a);
  }

  stress("dp_sum_over_subsets",
         [](mt19937_64& rng)
         {
           int n = 1 << rnd(rng, 0, 6), kind = rnd(rng, 0, 3), lim = 1000000000;
           vector<int> a(n);
           for (int& x : a) x = rnd(rng, -lim, lim);
           if (kind == 1) a.assign(n, a[0]);
           if (kind == 2)
             for (int& x : a) x = rnd(rng, 0, 1);
           record_case(a);

           auto add = [](int x, int y) { return x + y; };
           auto f = a;
           sos_subset_sum(f);
           CHECK(f == slow_sos(a, false, 0LL, add));
           sos_subset_diff(f);
           CHECK(f == a);
           // 差分单独用：结果再求和要回到原数组。
           sos_subset_diff(f), sos_subset_sum(f);
           CHECK(f == a);
           sos_superset_sum(f);
           CHECK(f == slow_sos(a, true, 0LL, add));
           sos_superset_diff(f);
           CHECK(f == a);

           // 换运算：子集最大值，超集模意义下的和。
           sos_sweep(f, [](int& x, int& y) { y = max(x, y); });
           CHECK(f == slow_sos(a, false, -inf, [](int x, int y) { return max(x, y); }));
           const int mod = 998244353;
           f = a;
           for (int& x : f) x = (x % mod + mod) % mod;
           sos_sweep(f, [](int& x, int& y) { x = (x + y) % mod; });
           CHECK(f == slow_sos(a, true, 0LL,
                               [](int x, int y) { return ((x + y) % mod + mod) % mod; }));

           // 换类型：子集里最大和次大的两个下标对应的值，同一个数不能用两次。
           using P = pair<int, int>;
           auto merge = [](P x, P y)
           {
             array<int, 4> t{x.first, x.second, y.first, y.second};
             ranges::sort(t, greater<>());
             return P{t[0], t[1]};
           };
           vector<P> g(n);
           for (int i = 0; i < n; ++i) g[i] = {a[i], -inf};
           auto want = slow_sos(g, false, P{-inf, -inf}, merge);
           sos_sweep(g, [&](P& x, P& y) { y = merge(x, y); });
           CHECK(g == want);

           // 说明里的改法：f[s] 是 s 出现的次数，数出与 x 按位与为 0 的数，
           // 以及按位与恰好等于 s 的数对。直接枚举数对核对。
           vector<int> v(rnd(rng, 0, 30)), cnt(n), pairs(n);
           for (int& x : v) x = rnd(rng, 0, n - 1), ++cnt[x];
           for (int i = 0; i < ssize(v); ++i)
             for (int j = 0; j < i; ++j) ++pairs[v[i] & v[j]];
           auto sub = cnt, sup = cnt;
           sos_subset_sum(sub);
           for (int x = 0; x < n; ++x)
             CHECK(sub[(n - 1) ^ x] ==
                   ranges::count_if(v, [&](int y) { return !(x & y); }));
           sos_superset_sum(sup);
           for (int& c : sup) c = c * (c - 1) / 2;
           sos_superset_diff(sup);
           CHECK(sup == pairs);
         });
}
