#include "tests/test.hpp"
#include "algo/data_structure/lazy_segment_tree.hpp"

const int mod = 998244353;

// 区间乘加，求和。两个修改的先后次序不能交换。
struct Affine
{
  int k = 1, b = 0;
  void apply(const Affine& x)
  {
    k = k * x.k % mod;
    b = (b * x.k + x.b) % mod;
  }
};
struct Sum
{
  int s = 0, len = 0;
  void apply(const Affine& x) { s = (s * x.k + len * x.b) % mod; }
  Sum operator+(const Sum& o) const { return {(s + o.s) % mod, len + o.len}; }
};

// 区间赋值，求整段拼成的多项式哈希。左右两段的次序不能交换。
struct Assign
{
  int v = -1;
  void apply(const Assign& x)
  {
    if (x.v >= 0) v = x.v;
  }
};
struct Hash
{
  int h = 0, pw = 1, ones = 0;
  void apply(const Assign& x)
  {
    if (x.v >= 0) h = ones * x.v % mod;
  }
  Hash operator+(const Hash& o) const
  {
    return {(h * o.pw + o.h) % mod, pw * o.pw % mod, (ones * o.pw + o.ones) % mod};
  }
};

// 区间加，同时求和与最大值，用来测树上二分。
struct Plus
{
  int add = 0;
  void apply(const Plus& x) { add += x.add; }
};
struct Range
{
  int sum = 0, mx = -inf, len = 0;
  void apply(const Plus& x) { sum += x.add * len, mx += x.add; }
  Range operator+(const Range& o) const
  {
    return {sum + o.sum, max(mx, o.mx), len + o.len};
  }
};

// to[i]：已配上 0 1 2 的前 i 个，走完这一段后配上几个。
struct Nothing
{
  void apply(const Nothing&) {}
};
struct Steps
{
  array<int, 4> to{0, 1, 2, 3};
  void apply(const Nothing&) {}
  Steps operator+(const Steps& o) const
  {
    Steps c;
    for (int i = 0; i < 4; ++i) c.to[i] = o.to[to[i]];
    return c;
  }
};

// 最大子段和（不能取空段）。空段的后三项是 -inf，合并时不起作用。
struct MaxSum
{
  int sum = 0, pre = -inf, suf = -inf, ans = -inf;
  void apply(const Nothing&) {}
  MaxSum operator+(const MaxSum& b) const
  {
    return {sum + b.sum, max(pre, sum + b.pre), max(b.suf, b.sum + suf),
            max({ans, b.ans, suf + b.pre})};
  }
};

void test()
{
  stress("data_structure_lazy_max_sum",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 40), v = rnd(rng, 0, 3) ? 5 : 1000000000;
           // 全是负数时也要选至少一个数。
           int high = rnd(rng, 0, 3) ? v : -1;
           vector<int> a(n + 1);
           vector<MaxSum> init(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             int x = a[i] = rnd(rng, -v, high);
             init[i] = {x, x, x, x};
           }
           LazySegmentTree<MaxSum, Nothing> t(init);
           for (int q = 0; q < 60; ++q)
           {
             int i = rnd(rng, 1, n), x = a[i] = rnd(rng, -v, high);
             int p = t.size + i;
             t.t[p] = {x, x, x, x};
             while (p /= 2) t.pull(p);
             int l = rnd(rng, 1, n), r = rnd(rng, l, n), cur = 0, best = -inf;
             for (int j = l; j <= r; ++j)
             {
               cur = max(cur, 0LL) + a[j];
               best = max(best, cur);
             }
             CHECK(t.query(l, r).ans == best);
           }
         });
  stress("data_structure_lazy_affine",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 40);
           vector<int> a(n + 1);
           vector<Sum> init(n + 1);
           for (int i = 1; i <= n; ++i) init[i] = {a[i] = rnd(rng, 0, mod - 1), 1};
           LazySegmentTree<Sum, Affine> t(init);
           for (int q = 0; q < 100; ++q)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             if (rnd(rng, 0, 1))
             {
               Affine x{rnd(rng, 0, 2) ? rnd(rng, 0, mod - 1) : 0, rnd(rng, 0, mod - 1)};
               t.update(l, r, x);
               for (int i = l; i <= r; ++i) a[i] = (a[i] * x.k + x.b) % mod;
             }
             int s = 0;
             for (int i = l; i <= r; ++i) s = (s + a[i]) % mod;
             auto res = t.query(l, r);
             CHECK(res.s == s && res.len == r - l + 1);
           }
           for (int i = 1; i <= n; ++i) CHECK(t.query(i, i).s == a[i]);
         });
  stress("data_structure_lazy_assign",
         [](mt19937_64& rng)
         {
           const int base = 131;
           int n = rnd(rng, 1, 40);
           vector<int> a(n + 1);
           vector<Hash> init(n + 1);
           for (int i = 1; i <= n; ++i) init[i] = {a[i] = rnd(rng, 0, 9), base, 1};
           LazySegmentTree<Hash, Assign> t(init);
           for (int q = 0; q < 100; ++q)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             if (rnd(rng, 0, 1))
             {
               int v = rnd(rng, 0, 9);
               t.update(l, r, {v});
               fill(a.begin() + l, a.begin() + r + 1, v);
             }
             l = rnd(rng, 1, n), r = rnd(rng, l, n);
             int h = 0;
             for (int i = l; i <= r; ++i) h = (h * base + a[i]) % mod;
             CHECK(t.query(l, r).h == h);
           }
         });
  stress("data_structure_lazy_find",
         [](mt19937_64& rng)
         {
           // 混进 0 和很大的目标，覆盖相等、一开始就满足、找不到。
           int n = rnd(rng, 1, 40);
           vector<int> a(n + 1);
           vector<Range> init(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             a[i] = rnd(rng, 0, 1) ? 0 : rnd(rng, 0, 9);
             init[i] = {a[i], a[i], 1};
           }
           LazySegmentTree<Range, Plus> t(init);
           for (int q = 0; q < 60; ++q)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n), v = rnd(rng, 0, 3);
             if (rnd(rng, 0, 1))
             {
               t.update(l, r, {v});
               for (int i = l; i <= r; ++i) a[i] += v;
             }
             int p = rnd(rng, 1, n), k = rnd(rng, 1, 1LL << rnd(rng, 0, 10));
             auto sum = [&](const Range& x) { return x.sum >= k; };
             auto big = [&](const Range& x) { return x.mx >= k; };
             int s = 0, u = p, w = p;
             while (u <= n && (s += a[u]) < k) ++u;
             CHECK(t.find_first(p, sum) == u);
             s = 0, u = p;
             while (u && (s += a[u]) < k) --u;
             CHECK(t.find_last(p, sum) == u);
             while (w <= n && a[w] < k) ++w;
             CHECK(t.find_first(p, big) == w);
             w = p;
             while (w && a[w] < k) --w;
             CHECK(t.find_last(p, big) == w);
           }
         });
  stress("data_structure_lazy_find_order",
         [](mt19937_64& rng)
         {
           // 左右不能交换的合并：找最短的一段，使它的子序列含有 0 1 2。
           int n = rnd(rng, 1, 40);
           vector<int> a(n + 1);
           vector<Steps> init(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             a[i] = rnd(rng, 0, 3);
             if (a[i] < 3) init[i].to[a[i]] = a[i] + 1;
           }
           LazySegmentTree<Steps, Nothing> t(init);
           auto full = [](const Steps& x) { return x.to[0] == 3; };
           for (int p = 1; p <= n; ++p)
           {
             int s = 0, u = p;
             while (u <= n && (s += a[u] == s) < 3) ++u;
             CHECK(t.find_first(p, full) == u);
             s = 2, u = p;
             while (u && (s -= a[u] == s) >= 0) --u;
             CHECK(t.find_last(p, full) == u);
           }
         });
}
