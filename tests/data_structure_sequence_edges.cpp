#include "tests/test.hpp"
#include "algo/data_structure/sequence_treap.hpp"
void test()
{
  // 多次整段加叠在同一个标记里，向下传时必须还原每个元素。
  constexpr int M = 1000000000, L = -M - 1, n = 17;
  SequenceTreap<> tiny(vector<int>(4, L), 0, 3);
  for (int rep = 0; rep < 2; ++rep) tiny.add(1, 3, M);
  for (int i = 1; i <= 3; ++i) CHECK(tiny.at(i) == M - 1);
  SequenceTreap<> t(vector<int>(n + 1, L), 0, 41333);
  t.add(1, n, M);
  t.add(1, n, M);
  t.reverse(1, n);
  t.add(2, n - 1, L);
  t.reverse(2, n - 1);
  for (int i = 1; i <= n; ++i) CHECK(t.position(i) == (i == 1 || i == n ? n - i + 1 : i));
  CHECK(t.weighted_sum(1, n) == 2 * (M - 1) - 2 * (n - 2));
  CHECK(t.maximum(2, n - 1) == -2);
  CHECK(t.at(1) == M - 1 && t.at(n) == M - 1);
  {
    // 整段加 2×10⁵ 次才下传。标记乘子树大小会超过 long long，要先取模。
    constexpr int len = 200000, mod = 1000000007;
    SequenceTreap<> many(vector<int>(len + 1), mod, 5);
    for (int rep = 0; rep < len; ++rep) many.add(1, len, M);
    int x = len * M;
    CHECK(many.weighted_sum(1, len) == x % mod * len % mod);
    CHECK(many.weighted_sum(2, len) == x % mod * (len - 1) % mod);
    CHECK(many.maximum(2, len) == x);
  }
  {
    // 32 的十次方为 2^50。低五个 1024 进制数位都取 1023。
    SequenceTreap<10> powers(vector<int>(33), 0, 4101);
    powers.set(32, -(1LL << 3));
    CHECK(powers.weighted_sum(1, 32, 10) == -(1LL << 53));
    powers.set(32, (1LL << 3) - 1);
    for (int i = 1; i <= 16; i *= 2) powers.set(i, 1023);
    CHECK(powers.weighted_sum(1, 32, 10) == (1LL << 53) - 1);
    powers.insert(1, L);
    CHECK(powers.weighted_sum(2, 33, 10) == (1LL << 53) - 1);
    powers.erase(1);
    CHECK(powers.position(32) == 32);
  }
  constexpr int binom[] = {1, -11, 55, -165, 330, -462, 462, -330, 165, -55, 11, -1};
  // 不取模时缩短序列、去掉倍数 c，让十次加权和在 long long 内。
  for (auto [mod, d, c] : {array<int, 3>{0, 36, 1},
                           {2000000000, 1200, M / 462 - 100},
                           {1000000007, 1200, M / 462 - 100}})
  {
    vector<int> a(d + 1);
    for (int i = 1; i <= d; ++i) a[i] = c * binom[(i - 1) % 12];
    SequenceTreap<10> f(a, mod, 41222);
    CHECK(f.weighted_sum(1, d, 10) == 0);
    f.set(31, a[31] + 1);
    i128 z = 1;
    for (int k = 0; k <= 10; ++k)
    {
      CHECK(f.weighted_sum(1, d, k) == (mod ? z % mod : z));
      z *= 31;
    }
  }
}
