#include "tests/test.hpp"
#include "algo/data_structure/persistent_segment_tree.hpp"

// 整段拼成的多项式哈希，左右两段的次序不能交换。
struct PersistentHash
{
  int h = 0, pw = 1;
  PersistentHash operator+(const PersistentHash& o) const
  {
    return {(h * o.pw + o.h) % 998244353, pw * o.pw % 998244353};
  }
};
struct PersistentMax
{
  int x = -inf;
  PersistentMax operator+(const PersistentMax& o) const { return {max(x, o.x)}; }
};

void test()
{
  {
    // 长度 1、空树、空区间。
    PersistentSegmentTree<> t(1);
    CHECK(t.query(0, 1, 1) == 0 && t.query(0, 1, 0) == 0);
    int p = t.update(0, 1, 5), q = t.update(p, 1, 2);
    CHECK(t.query(p, 1, 1) == 5 && t.query(q, 1, 1) == 7 && t.query(q, 2, 1) == 0);
    CHECK(t.kth(0, p, 5) == 1);
  }
  {
    // 值域到十亿也只建经过的节点。
    PersistentSegmentTree<> t(1000000000, 3);
    int p = t.update(t.update(t.update(0, 1000000000, 1), 1, 1), 7, 1);
    CHECK(t.kth(0, p, 1) == 1 && t.kth(0, p, 2) == 7 && t.kth(0, p, 3) == 1000000000);
    CHECK(t.query(p, 2, 999999999) == 1);
  }
  {
    // 一百万次修改：深度、内存预留、和的数量级。逐个版本按公式核对。
    const int n = 1 << 17, m = 1000000;
    PersistentSegmentTree<> t(n, m);
    vector<int> root(m + 1);
    for (int i = 1; i <= m; ++i)
      root[i] = t.update(root[i - 1], (i - 1) % n + 1, 1000000000);
    for (int i = 0; i <= m; i += 997)
    {
      CHECK(t.query(root[i], 1, n) == i * 1000000000);
      CHECK(t.query(root[i], n, n) == i / n * 1000000000);
    }
    CHECK(t.kth(root[5], root[8], 1) == 6);
    CHECK(t.kth(root[5], root[8], 2000000001) == 8);
  }
  stress("data_structure_persistent_segment_tree_kth",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 40), m = rnd(rng, 1, 40);
           PersistentSegmentTree<> t(m, rnd(rng, 0, 1) * n);
           vector<int> a(n + 1), root(n + 1);
           int same = rnd(rng, 0, 4) ? 0 : rnd(rng, 1, m);
           for (int i = 1; i <= n; ++i)
           {
             a[i] = same ? same : rnd(rng, 1, m);
             root[i] = t.update(root[i - 1], a[i], 1);
           }
           for (int q = 0; q < 40; ++q)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n), k = rnd(rng, 1, r - l + 1);
             vector<int> b(a.begin() + l, a.begin() + r + 1);
             ranges::sort(b);
             CHECK(t.kth(root[l - 1], root[r], k) == b[k - 1]);
             int x = rnd(rng, 0, m), c = ranges::upper_bound(b, x) - b.begin();
             CHECK(t.query(root[r], 1, x) - t.query(root[l - 1], 1, x) == c);
           }
         });
  stress("data_structure_persistent_segment_tree_versions",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 30);
           PersistentSegmentTree<> s(n);
           PersistentSegmentTree<PersistentHash> h(n);
           PersistentSegmentTree<PersistentMax> g(n);
           // 版本 0 由数组建出，之后每次任选一个旧版本来改或查。
           vector<vector<int>> a(1, vector<int>(n + 1));
           vector<PersistentHash> b(n + 1);
           vector<PersistentMax> c(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             int x = a[0][i] = rnd(rng, -9, 9);
             b[i] = {x + 1000, 131};
             c[i] = {x};
           }
           vector<array<int, 3>> root{{s.build(a[0]), h.build(b), g.build(c)}};
           for (int q = 0; q < 60; ++q)
           {
             int p = rnd(rng, 0, ssize(root) - 1);
             auto [u, v, w] = root[p];
             if (rnd(rng, 0, 1))
             {
               int i = rnd(rng, 1, n), x = rnd(rng, -9, 9);
               bool cover = rnd(rng, 0, 1);
               a.push_back(a[p]);
               int y = a.back()[i] = cover ? x : a[p][i] + x;
               // 只增不减时，取最大值也可以走直接合并的那条路。
               root.push_back({s.update(u, i, x, cover),
                               h.update(v, i, {y + 1000, 131}, true),
                               g.update(w, i, {y}, y < a[p][i])});
               continue;
             }
             int l = rnd(rng, 1, n), r = rnd(rng, l - 1, n), sum = 0, hash = 0, mx = -inf;
             for (int i = l; i <= r; ++i)
             {
               sum += a[p][i];
               hash = (hash * 131 + a[p][i] + 1000) % 998244353;
               mx = max(mx, a[p][i]);
             }
             CHECK(s.query(u, l, r) == sum);
             CHECK(h.query(v, l, r).h == hash);
             CHECK(g.query(w, l, r).x == mx);
           }
         });
  stress("data_structure_persistent_segment_tree_empty",
         [](mt19937_64& rng)
         {
           // 从空树出发，没写过的位置当作不存在。一次可以加多个相同的数。
           int n = rnd(rng, 1, 20);
           PersistentSegmentTree<int32_t> s(n, 40);
           PersistentSegmentTree<PersistentHash> h(n);
           vector<map<int, int>> cnt(1), val(1);
           vector<pair<int, int>> root{{0, 0}};
           for (int q = 0; q < 40; ++q)
           {
             int p = rnd(rng, 0, ssize(root) - 1), i = rnd(rng, 1, n);
             int c = rnd(rng, 1, 3), x = rnd(rng, 0, 9);
             cnt.push_back(cnt[p]), val.push_back(val[p]);
             cnt.back()[i] += c, val.back()[i] = x;
             root.push_back({s.update(root[p].first, i, c),
                             h.update(root[p].second, i, {x, 10}, true)});
             // 和空树相减，多出的数就是这个版本自己的全部。
             vector<int> all;
             for (auto [y, k] : cnt.back()) all.insert(all.end(), k, y);
             int k = rnd(rng, 1, ssize(all));
             CHECK(s.kth(0, root.back().first, k) == all[k - 1]);
             p = rnd(rng, 0, ssize(root) - 1);
             int l = rnd(rng, 1, n), r = rnd(rng, l - 1, n), sum = 0, hash = 0;
             for (auto [y, k] : cnt[p]) sum += l <= y && y <= r ? k : 0;
             for (auto [y, z] : val[p])
               if (l <= y && y <= r) hash = (hash * 10 + z) % 998244353;
             CHECK(s.query(root[p].first, l, r) == sum);
             CHECK(h.query(root[p].second, l, r).h == hash);
           }
         });
}
