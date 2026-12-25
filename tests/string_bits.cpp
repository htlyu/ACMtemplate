#include "tests/test.hpp"
#include "algo/string/xor_trie.hpp"
#include "algo/string/persistent_trie.hpp"

void test()
{
  XorTrie trie(2);
  trie.add(0);
  trie.add(1);
  CHECK(trie.max_xor(0) == 1);
  trie.add(2);
  CHECK(trie.add(4, -1) && !trie.count(0) && !trie.add(0, -1));
  CHECK(trie.minimax() == 2);
  CHECK(trie.add(5, -1) && trie.add(2, -1) && !trie.max_xor(3));
  XorTrie full;
  PersistentTrie p;
  full.add(0);
  p.append(0);
  for (int i = 0; i < 64; ++i)
  {
    full.add(1ULL << i);
    p.append(1ULL << i);
  }
  CHECK(full.minimax() == (1ULL << 63));
  full.add(0);
  p.append(0);
  CHECK(p.count(2, 66, 0) == 1);
  CHECK(p.max_xor(66, 66, 0) == 0);
  CHECK(p.max_xor(1, 2, 0) == 1);
  auto slots = p.tr.size();
  for (int i = 1; i <= 20000; ++i) p.append(0);
  // 每次追加正好新建 65 个节点：一个根加 64 位各一个。
  CHECK(p.tr.size() == slots + 20000 * 65 && p.count(66, 20066, 0) == 20001);
  for (int j = 1; j <= 2048; ++j)
  {
    p.append(j & 1);
    int k = 20066 + j;
    CHECK(p.max_xor(k, k, 0) == u64(j & 1));
    CHECK(p.count(20067, k, 0) == j / 2 && p.count(20067, k, 1) == (j + 1) / 2);
    CHECK(p.max_xor(1, k, 0) == (1ULL << 63));
  }
  CHECK(p.count(1, 66, 0) == 2 && p.max_xor(67, 20066, 0) == 0);
  for (int i = 0; i < 64; ++i) CHECK(full.add(1ULL << i, -1));
  for (int i = 1; i <= 10000; ++i)
  {
    full.add(i);
    CHECK(full.add(i, -1));
  }
  CHECK(full.count(0) == 2 && full.minimax() == 0);
  // 除 0 号空节点外，每个出现过的不同前缀正好一个节点，删除不回收。
  int nodes = 1;
  for (int b = 0; b <= 64; ++b)
  {
    set<u64> prefix;
    for (int i = 0; i <= 10000; ++i) prefix.insert(b < 64 ? u64(i) >> b : 0);
    for (int i = 0; i < 64; ++i) prefix.insert(b < 64 ? 1ULL << i >> b : 0);
    nodes += prefix.size();
  }
  CHECK(ssize(full.tr) == nodes);
  stress("xor_low_bits",
         [](mt19937_64& rng)
         {
           int b = rnd(rng, 1, 64);
           u64 m = ~0ULL >> (64 - b);
           XorTrie t(b);
           PersistentTrie f(b);
           vector<u64> a;
           for (int i = 0; i < 25; ++i)
           {
             u64 x = rng();
             if (i && (rng() & 1)) x = a[rng() % i] | (x & ~m);
             t.add(x);
             f.append(x);
             a.push_back(x & m);
             int l = rnd(rng, 1, i + 1);
             CHECK(t.count(x) == ranges::count(a, x & m));
             CHECK(f.count(l, i + 1, x) == count(a.begin() + l - 1, a.end(), x & m));
             u64 u = rng(), mx = 0;
             for (int j = l - 1; j <= i; ++j) mx = max(mx, (a[j] ^ u) & m);
             CHECK(f.max_xor(l, i + 1, u) == mx);
           }
           u64 ans = m;
           for (u64 x : a)
           {
             u64 forced = 0;
             for (u64 y : a) forced |= bit_floor(x ^ y);
             ans = min(ans, forced);
           }
           CHECK(t.minimax() == ans);
         });
}
