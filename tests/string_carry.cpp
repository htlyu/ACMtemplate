#include "tests/test.hpp"
#include "algo/string/carry_trie.hpp"
void test()
{
  CarryTrie<64> t;
  int r = 0, w = 0;
  t.insert(r, 0);
  t.insert(r, 1);
  CHECK(t.count(r, 0) == 1 && t.count(r, 1) == 1);
  t.increment(r);
  CHECK(t.sum(r) == 3 && t.count(r, 2) == 1);
  CHECK(t.erase(r, 1) && !t.erase(r, 1) && t.count(r, 2) == 1);
  for (u64 x : {0ULL, 1ULL, 1ULL}) t.insert(w, x);
  t.increment(w);
  CHECK(t.sum(w) == 1);
  t.merge(r, w);
  CHECK(!w && t.sum(r) == 3 && t.count(r, 2) == 3);
  // 回收首对后，内部的第 0 个槽可以是最高分叉的真儿子。
  CarryTrie<64> first;
  int a0 = 0, b0 = 0;
  u64 hi = 1ULL << 63;
  first.insert(a0, ~0ULL);
  first.insert(b0, hi - 1);
  first.insert(b0, hi - 1);
  first.merge(b0, a0);
  CHECK(!a0 && first.tr.size() == 4);
  CHECK(first.count(b0, hi - 1) == 2 && first.count(b0, ~0ULL) == 1);
  first.increment(b0);
  CHECK(first.count(b0, 0) == 1 && first.count(b0, hi) == 2 && first.sum(b0) == 0);
  CHECK(first.erase(b0, 0) && first.erase(b0, hi) && first.sum(b0) == hi);
  CHECK(first.erase(b0, hi) && !b0);
  CarryTrie<64> big;
  int x = 0, y = 0;
  for (int i = 0; i < 1024; ++i)
  {
    big.insert(x, i);
    big.insert(y, (1ULL << 63) + i);
  }
  big.merge(x, y);
  CHECK(!y && !big.sum(x));
  CHECK(big.tr.size() == 4096);
}
