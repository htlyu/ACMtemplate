#include "tests/test.hpp"
#include "algo/data_structure/link_cut_tree.hpp"
#include "algo/data_structure/sequence_treap.hpp"
#include "algo/data_structure/splay_sequence.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/data_structure/splay_sequence_fast.hpp"
} // namespace fast

template <class T>
concept HasAffine = requires(T& t) { t.path_affine(1, 2, 3, 4); };
static_assert(HasAffine<LinkCutTree<>> && !HasAffine<LinkCutXor> &&
              !HasAffine<LinkCutMin>);

// 不同随机种子建出的带权序列对拍：插入、删除、改值、查加权和与最大值。
template <int K> void weighted(mt19937_64& rng, int n, int mod, int steps)
{
  int V = mod ? 1000000000 : 15;
  record_case(K, n, mod);
  vector<int> a(n + 1);
  for (int& x : a) x = rnd(rng, -V, V);
  SequenceTreap<K> s(a, mod, 1);
  SequenceTreap<K> t(a, mod, rng());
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
    // 整段加 2×10⁵ 次才下传，加的总量乘点数超过 long long。
    constexpr int n = 200000, M = 1000000000, mod = 1000000007;
    SequenceTreap<> t(vector<int>(n + 1), mod, 5);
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
    SequenceTreap<10> t(a, 0, 1);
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
    LinkCutTree<> t(n);
    for (int i = 1; i < n; ++i) CHECK(t.link(i, i + 1));
    CHECK(t.lca(1, n / 2) == n / 2 && t.path_size(1, n) == n);
    CHECK(t.path_kth(n, 1, n) == 1);
    CHECK(t.cut(n / 2, n / 2 + 1) && !t.connected(1, n));
    CHECK(t.component_size(n) == n / 2);
  }
  {
    // 从空序列开始一直插到两万项，混合全部操作，最后删空再插。
    mt19937_64 rng(12);
    for (int mod : {0, 1000000007})
    {
      SequenceTreap<> s({}, mod, 1);
      SequenceTreap<> t({}, mod, 2);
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
    LinkCutTree<> t(a, mod);
    for (int i = 1; i < n; ++i) CHECK(t.link(i, i + 1));
    for (int q = 0; q < 5; ++q)
    {
      CHECK(t.path_affine(1, n, mod - 1, mod - 1));
      CHECK(t.path_affine(n / 3, n, mod - 1, -1));
      for (int i = 1; i < n / 3; ++i) a[i] = mod - 1 - a[i];
      CHECK(t.query(1, n) == accumulate(a.begin() + 1, a.end(), 0LL) % mod);
      CHECK(t.query(n / 2, 9) ==
            accumulate(a.begin() + 9, a.begin() + n / 2 + 1, 0LL) % mod);
    }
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

  stress("sequence_treap_seeds",
         [](auto& rng)
         {
           int n = rnd(rng, 0, rnd(rng, 0, 1) ? 4 : 40);
           int mod = array{0, 1, 1000000007, 2000000000}[rnd(rng, 0, 3)];
           int V = rnd(rng, 0, 1) ? 3 : 1000000000;
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -V, V);
           record_case(a, mod);
           SequenceTreap<> s(a, mod, rng());
           SequenceTreap<> t(a, mod, rng());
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

  stress("weighted_treap_seeds",
         [](auto& rng)
         {
           int n = rnd(rng, 0, 15);
           int mod = array{0, 1, 1000000007, 2000000000}[rnd(rng, 0, 3)];
           if (rnd(rng, 0, 1)) weighted<10>(rng, n, mod, 20);
           else weighted<1>(rng, n, mod, 30);
         });

  stress("lct_chain_updates",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 40);
           vector<int> a(n + 1);
           for (int& x : a) x = rnd(rng, -1000, 1000);
           LinkCutTree<> sum(a);
           LinkCutXor xr(a);
           LinkCutMin mn(a);
           for (int i = 1; i < n; ++i)
             CHECK(sum.link(i, i + 1) && xr.link(i, i + 1) && mn.link(i, i + 1));
           for (int q = 0; q < 50; ++q)
           {
             int i = rnd(rng, 1, n), x = rnd(rng, -1000, 1000);
             record_case(i, x);
             a[i] = x;
             sum.set(i, x);
             xr.set(i, x);
             mn.set(i, x);
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             auto b = a.begin() + l, e = a.begin() + r + 1;
             CHECK(sum.query(l, r) == accumulate(b, e, 0LL));
             CHECK(xr.query(r, l) == accumulate(b, e, 0LL, bit_xor<>()));
             CHECK(mn.query(l, r) == *min_element(b, e));
           }
         });
}
