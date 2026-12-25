#include "tests/test.hpp"
#include "algo/data_structure/link_cut_tree.hpp"
#include "algo/data_structure/ordered_treap.hpp"
#include "algo/data_structure/sequence_treap.hpp"
#include "algo/data_structure/splay_sequence.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/data_structure/link_cut_tree_fast.hpp"
#include "algo/data_structure/ordered_treap_fast.hpp"
#include "algo/data_structure/sequence_treap_fast.hpp"
#include "algo/data_structure/splay_sequence_fast.hpp"
} // namespace fast

template <class T>
concept HasAffine = requires(T& t) { t.path_affine(1, 2, 3, 4); };
static_assert(HasAffine<fast::LinkCutTree<>> && !HasAffine<fast::LinkCutXor> &&
              !HasAffine<fast::LinkCutMin>);

// 带权序列的对拍：插入、删除、改值、查加权和与最大值。
template <int K> void weighted(mt19937_64& rng, int n, int mod, int steps)
{
  int V = mod ? 1000000000 : 15;
  record_case(K, n, mod);
  vector<int> a(n + 1);
  for (int& x : a) x = rnd(rng, -V, V);
  SequenceTreap<K> s(a, mod, 1);
  fast::SequenceTreap<K> t(a, mod, rng());
  for (int step = 0; step < steps; ++step)
  {
    int op = rnd(rng, 0, 5), v = rnd(rng, -V, V);
    if (!n || op == 0)
    {
      int i = rnd(rng, 1, n + 1);
      record_case(op, i, v);
      CHECK(s.insert(i, v) == t.insert(i, v));
      ++n;
    }
    else
    {
      int l = rnd(rng, 1, n), r = rnd(rng, l, n), k = rnd(rng, 0, K);
      record_case(op, l, r, k, v);
      if (op == 1) s.erase(l), t.erase(l), --n;
      else if (op == 2) s.set(l, v), t.set(l, v);
      else CHECK(s.weighted_sum(l, r, k) == t.weighted_sum(l, r, k));
    }
    CHECK(t.size() == n);
    if (n)
    {
      int l = rnd(rng, 1, n), r = rnd(rng, l, n);
      CHECK(s.maximum(l, r) == t.maximum(l, r) && s.at(l) == t.at(l));
      CHECK(s.weighted_sum(1, n, K) == t.weighted_sum(1, n, K));
    }
  }
}

template <class S, class T>
void forest(mt19937_64& rng, S& s, T& t, int n, int steps, int mod)
{
  constexpr bool sum = HasAffine<T>;
  for (int step = 0; step < steps; ++step)
  {
    int op = rnd(rng, 0, 14), x = rnd(rng, 1, n), y = rnd(rng, 1, n);
    int v = rnd(rng, -1000000000, 1000000000);
    record_case(op, x, y, v);
    if (op <= 3) CHECK(s.link(x, y) == t.link(x, y));
    if (op == 4) CHECK(s.cut(x, y) == t.cut(x, y));
    if (op == 5) CHECK(s.cut_parent(x) == t.cut_parent(x));
    if (op == 6) s.set(x, v), t.set(x, v);
    if (op == 7) s.make_root(x), t.make_root(x);
    if (op == 8) CHECK(s.edge_product(x, y) == t.edge_product(x, y));
    if constexpr (sum)
    {
      // 不取模时乘数只取 -1、0、1，免得数值越乘越大。
      int m = mod ? rnd(rng, -1000000000, 1000000000) : rnd(rng, -1, 1);
      if (op == 9 || op == 10)
        CHECK(s.path_affine(x, y, m, v) == t.path_affine(x, y, m, v));
      if (op == 11) CHECK(s.path_add(x, y, v) == t.path_add(x, y, v));
    }
    if (op == 12) CHECK(s.path_size(x, y) == t.path_size(x, y));
    if (op >= 13) CHECK(s.query(x, y) == t.query(x, y));
    // 下面几项都和当前的根有关，根不同就会查出来。
    int u = rnd(rng, 1, n), w = rnd(rng, 1, n);
    CHECK(s.find_root(u) == t.find_root(u));
    CHECK(s.lca(u, w) == t.lca(u, w) && s.connected(x, w) == t.connected(x, w));
    CHECK(s.subtree_size(w) == t.subtree_size(w));
    CHECK(s.component_size(u) == t.component_size(u));
    CHECK(s.get(w) == t.get(w));
  }
  for (int i = 1; i <= n; ++i)
    CHECK(s.get(i) == t.get(i) && s.find_root(i) == t.find_root(i));
}

void test()
{
  {
    // 长序列：整段翻转后按顺序取，再随机翻转。
    int n = 50000;
    mt19937_64 rng(5);
    vector<int> a(n + 1);
    iota(a.begin(), a.end(), 0LL);
    SplaySequence s(a);
    fast::SplaySequence t(a);
    s.reverse(1, n), t.reverse(1, n);
    for (int i = 1; i <= n; ++i) CHECK(t.at(i) == n + 1 - i);
    for (int q = 0; q < 5000; ++q)
    {
      int l = rng() % n + 1, r = rng() % n + 1;
      if (l > r) swap(l, r);
      s.reverse(l, r), t.reverse(l, r);
    }
    CHECK(s.values() == t.values());
  }
  {
    // 按从小到大插入，再全部减、只减一部分。
    int n = 50000;
    OrderedTreap s(1);
    fast::OrderedTreap t(2);
    for (int i = 1; i <= n; ++i) CHECK(s.insert(i) == t.insert(i));
    for (int c : vector<int>{0, 1, n / 2, n, 7, 3, 1000, 1, 1})
      s.subtract_ge(c), t.subtract_ge(c);
    CHECK(s.subtraction_counts() == t.subtraction_counts());
    for (int i = 1; i <= n; i += 7) CHECK(s.kth(i) == t.kth(i) && s.rank(i) == t.rank(i));
  }
  {
    // 整段加 2×10⁵ 次才下传，加的总量乘点数超过 long long。
    constexpr int n = 200000, M = 1000000000, mod = 1000000007;
    fast::SequenceTreap<> t(vector<int>(n + 1), mod, 5);
    for (int i = 0; i < n; ++i) t.add(1, n, M);
    int x = n * M;
    CHECK(t.weighted_sum(1, n) == x % mod * n % mod);
    CHECK(t.weighted_sum(2, n) == x % mod * (n - 1) % mod);
    CHECK(t.maximum(2, n) == x && t.at(n) == x);
  }
  {
    mt19937_64 rng(8);
    for (int mod : {1000000007, 2000000000})
    {
      weighted<10>(rng, 5000, mod, 300);
      weighted<2>(rng, 20000, mod, 300);
    }
  }
  {
    // 不取模时，只要这次的答案在 long long 内就对，不管整串的和多大。
    int n = 3000;
    mt19937_64 rng(9);
    vector<int> a(n + 1);
    for (int& x : a) x = (int)(rng() % 2000000001) - 1000000000;
    fast::SequenceTreap<10> t(a, 0, 1);
    for (int q = 0; q < 2000; ++q)
    {
      int l = rng() % (n - 7) + 1, r = l + rng() % 8, k = rng() % 11, sum = 0;
      for (int i = l; i <= r; ++i)
      {
        int v = a[i];
        for (int j = 0; j < k; ++j) v *= i - l + 1;
        sum += v;
      }
      CHECK(t.weighted_sum(l, r, k) == sum);
    }
  }
  {
    // 长链。
    int n = 50000;
    LinkCutTree<> s(n);
    fast::LinkCutTree<> t(n);
    for (int i = 1; i < n; ++i) CHECK(s.link(i, i + 1) && t.link(i, i + 1));
    CHECK(t.lca(1, n / 2) == n / 2 && t.path_size(1, n) == n);
    mt19937_64 rng(3);
    forest(rng, s, t, n, 1000, 0);
  }
  {
    // 大规模有序集合：反复减半会大量交错合并。删空后再减、再插。
    mt19937_64 rng(11);
    OrderedTreap s(3);
    fast::OrderedTreap t(4);
    for (int turn = 0; turn < 3; ++turn)
    {
      int n = turn ? 3000 : 20000;
      for (int i = 0; i < n; ++i)
      {
        int x = (int)(rng() % 1200000001) - 200000000;
        CHECK(s.insert(x) == t.insert(x));
      }
      for (int c = 1000000000; c; c /= 2)
      {
        s.subtract_ge(c), t.subtract_ge(c);
        for (int q = 0; q < 20; ++q)
        {
          int k = rng() % n + 1, x = rng() % (2 * c);
          CHECK(s.kth(k) == t.kth(k) && s.rank(x) == t.rank(x));
          CHECK(s.predecessor(x) == t.predecessor(x));
          CHECK(s.successor(x) == t.successor(x));
        }
      }
      CHECK(s.subtraction_counts() == t.subtraction_counts());
      while (s.size())
      {
        int x = *s.kth(rng() % s.size() + 1);
        CHECK(s.erase(x) && t.erase(x));
      }
      CHECK(!t.size() && !t.kth(1) && !t.successor(-5) && !t.predecessor(5));
      for (int c : {0, 1, 5}) s.subtract_ge(c), t.subtract_ge(c);
    }
    CHECK(s.subtraction_counts() == t.subtraction_counts());
  }
  {
    // 从空序列开始一直插到两万项，混合全部操作，最后删空再插。
    mt19937_64 rng(12);
    for (int mod : {0, 1000000007})
    {
      SequenceTreap<> s({}, mod, 1);
      fast::SequenceTreap<> t({}, mod, 2);
      CHECK(t.size() == 0 && t.position(0) == 0);
      for (int i = 1; i <= 20000; ++i)
      {
        int p = rng() % i + 1, v = (int)(rng() % 2000000001) - 1000000000;
        CHECK(s.insert(p, v) == i && t.insert(p, v) == i);
        int l = rng() % i + 1, r = rng() % i + 1, op = i % 4;
        if (l > r) swap(l, r);
        if (op == 0) s.reverse(l, r), t.reverse(l, r);
        if (op == 1) s.add(l, r, v), t.add(l, r, v);
        if (op == 2) s.set(l, v), t.set(l, v);
        CHECK(s.weighted_sum(l, r) == t.weighted_sum(l, r));
        CHECK(s.maximum(p, i) == t.maximum(p, i) && s.position(r) == t.position(r));
      }
      while (s.size())
      {
        int i = rng() % s.size() + 1;
        CHECK(s.at(i) == t.at(i));
        s.erase(i), t.erase(i);
      }
      CHECK(t.size() == 0 && t.position(1) == 0);
      CHECK(t.insert(1, -7) == 20001 && t.at(1) == -7 && t.position(20001) == 1);
      CHECK(t.weighted_sum(1, 1) == (mod ? mod - 7 : -7));
    }
  }
  {
    // 长序列上翻很短的区间，两头来回取值。
    int n = 50000;
    mt19937_64 rng(13);
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = (int)(rng() % 2000000001) - 1000000000;
    fast::SplaySequence t(a);
    for (int q = 0; q < 20000; ++q)
    {
      int l = rng() % n + 1, r = min<int>(n, l + rng() % 5), i = rng() % 9 + 1;
      t.reverse(l, r);
      std::reverse(a.begin() + l, a.begin() + r + 1);
      CHECK(t.at(i) == a[i] && t.at(n + 1 - i) == a[n + 1 - i] && t.at(r) == a[r]);
    }
    CHECK(t.values() == a);
  }
  {
    // 模数 20 亿的长链，点值、乘数、加数都取最大。
    constexpr int n = 50000, mod = 2000000000;
    vector<int> a(n + 1, mod - 1);
    LinkCutTree<> s(a, mod);
    fast::LinkCutTree<> t(a, mod);
    for (int i = 1; i < n; ++i) CHECK(s.link(i, i + 1) && t.link(i, i + 1));
    for (int q = 0; q < 5; ++q)
    {
      CHECK(s.path_affine(1, n, mod - 1, mod - 1) &&
            t.path_affine(1, n, mod - 1, mod - 1));
      CHECK(s.path_affine(n / 3, n, mod - 1, -1) && t.path_affine(n / 3, n, mod - 1, -1));
      CHECK(s.query(1, n) == t.query(1, n) && s.query(n / 2, 9) == t.query(n / 2, 9));
    }
    mt19937_64 rng(14);
    forest(rng, s, t, n, 1000, mod);
  }
  {
    // 另两种版本，随机大树。大部分点挂在前面不远处，树很深。
    int n = 20000;
    mt19937_64 rng(15);
    vector<int> a(n + 1);
    for (int& x : a) x = (int)(rng() % 2000000001) - 1000000000;
    auto run = [&](auto s, auto t)
    {
      for (int i = 2; i <= n; ++i)
      {
        int p = max<int>(1, i - 1 - rng() % 3);
        CHECK(s.link(i, p) && t.link(i, p));
      }
      forest(rng, s, t, n, 1000, 0);
    };
    run(LinkCutXor(a), fast::LinkCutXor(a));
    run(LinkCutMin(a), fast::LinkCutMin(a));
  }

  stress("fast_splay_sequence",
         [](auto& rng)
         {
           int n = rnd(rng, 0, rnd(rng, 0, 1) ? 5 : 70);
           int V = rnd(rng, 0, 1) ? 2 : 1000000000;
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -V, V);
           record_case(a);
           SplaySequence s(a);
           fast::SplaySequence t(a);
           CHECK(s.values() == t.values());
           for (int q = 0; n && q < 40; ++q)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n), i = rnd(rng, 1, n);
             record_case(l, r, i);
             s.reverse(l, r), t.reverse(l, r);
             CHECK(s.at(i) == t.at(i));
             if (q % 13 == 0) CHECK(s.values() == t.values());
           }
           CHECK(s.values() == t.values());
         });

  stress("fast_ordered_treap",
         [](auto& rng)
         {
           int V = array{3, 30, 1000, 1000000000}[rnd(rng, 0, 3)];
           // 有时全是非负数，有时正负都有。
           int L = rnd(rng, 0, 1) ? 0 : -V;
           OrderedTreap s(rng());
           fast::OrderedTreap t(rng());
           CHECK(!t.kth(1) && !t.erase(0) && t.rank(0) == 1);
           for (int q = 0; q < 100; ++q)
           {
             int op = rnd(rng, 0, 6), x = rnd(rng, L, V);
             record_case(op, x);
             if (op <= 2) CHECK(s.insert(x) == t.insert(x));
             if (op == 3) CHECK(s.erase(x) == t.erase(x));
             if (op == 4 && s.size())
             {
               x = *s.kth(rnd(rng, 1, s.size()));
               CHECK(s.erase(x) && t.erase(x));
             }
             if (op == 5)
             {
               int c = rnd(rng, 0, rnd(rng, 0, 1) ? V : V / 10 + 1);
               record_case(c);
               s.subtract_ge(c), t.subtract_ge(c);
             }
             CHECK(s.size() == t.size() && s.rank(x) == t.rank(x));
             CHECK(s.predecessor(x) == t.predecessor(x));
             CHECK(s.successor(x) == t.successor(x));
             int k = rnd(rng, -1, s.size() + 2);
             CHECK(s.kth(k) == t.kth(k));
             if (q % 20 == 0) CHECK(s.subtraction_counts() == t.subtraction_counts());
           }
           CHECK(s.subtraction_counts() == t.subtraction_counts());
           for (int k = 1; k <= s.size(); ++k) CHECK(s.kth(k) == t.kth(k));
         });

  stress("fast_sequence_treap",
         [](auto& rng)
         {
           int n = rnd(rng, 0, rnd(rng, 0, 1) ? 4 : 40);
           int mod = array{0, 1, 1000000007, 2000000000}[rnd(rng, 0, 3)];
           int V = rnd(rng, 0, 1) ? 3 : 1000000000;
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -V, V);
           record_case(a, mod);
           SequenceTreap<> s(a, mod, rng());
           fast::SequenceTreap<> t(a, mod, rng());
           int ids = n;
           for (int q = 0; q < 60; ++q)
           {
             int op = rnd(rng, 0, 7), v = rnd(rng, -V, V);
             if (!n || op == 0)
             {
               int i = rnd(rng, 1, n + 1);
               record_case(op, i, v);
               CHECK(s.insert(i, v) == ++ids && t.insert(i, v) == ids);
               ++n;
             }
             else
             {
               int l = rnd(rng, 1, n), r = rnd(rng, l, n);
               record_case(op, l, r, v);
               if (op == 1) s.erase(l), t.erase(l), --n;
               if (op == 2) s.set(l, v), t.set(l, v);
               if (op == 3 || op == 4) s.reverse(l, r), t.reverse(l, r);
               if (op == 5 || op == 6) s.add(l, r, v), t.add(l, r, v);
             }
             CHECK(s.size() == t.size());
             if (ids)
             {
               int id = rnd(rng, 1, ids);
               CHECK(s.position(id) == t.position(id));
             }
             if (!n) continue;
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             CHECK(s.maximum(l, r) == t.maximum(l, r) && s.at(l) == t.at(l));
             CHECK(s.weighted_sum(l, r) == t.weighted_sum(l, r));
           }
           for (int i = 1; i <= ids; ++i) CHECK(s.position(i) == t.position(i));
           for (int i = 1; i <= n; ++i) CHECK(s.at(i) == t.at(i));
         });

  stress("fast_weighted_treap",
         [](auto& rng)
         {
           int n = rnd(rng, 0, 15);
           int mod = array{0, 1, 1000000007, 2000000000}[rnd(rng, 0, 3)];
           if (rnd(rng, 0, 1)) weighted<10>(rng, n, mod, 20);
           else weighted<1>(rng, n, mod, 30);
         });

  stress("fast_link_cut_tree",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 14), V = rnd(rng, 0, 1) ? 3 : 1000000000;
           int mod = array{0, 1, 998244353, 2000000000}[rnd(rng, 0, 3)];
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -V, V);
           record_case(a, mod);
           LinkCutTree<> s(a, mod);
           fast::LinkCutTree<> t(a, mod);
           forest(rng, s, t, n, 60, mod);
           LinkCutXor sx(a);
           fast::LinkCutXor tx(a);
           forest(rng, sx, tx, n, 30, 0);
           LinkCutMin sm(a);
           fast::LinkCutMin tm(a);
           forest(rng, sm, tm, n, 30, 0);
         });
}
