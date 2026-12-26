#ifndef ACM_LINEAR_ALGEBRA_XOR_BASIS_FAST
#define ACM_LINEAR_ALGEBRA_XOR_BASIS_FAST
// 线性基：用至多 64 个数代表一堆数能异或出的所有值。
struct XorBasis
{
  // row 的前 rank 个数有效，按最高位的 1 从低到高排。
  // 每行最高位的 1 叫主元，其他行在这一位上都是 0。
  array<u64, 64> row{};
  int rank = 0;
  // 放进来的数里，能否选出至少一个使异或和为 0。
  bool dependent = false;
  // 把 x 在各主元位上的 1 都消掉，剩 0 说明能异或出 x。
  // x 在某行的主元位上是 1，异或那行才会变小，所以取 min。
  u64 reduce(u64 x) const
  {
    // 已存满 64 个数，什么都能异或出来，不用再算。
    if (rank == 64) return 0;
    for (int i = 0; i < rank; ++i) x = min(x, x ^ row[i]);
    return x;
  }
  bool insert(u64 x)
  {
    x = reduce(x);
    if (!x)
    {
      dependent = true;
      return false;
    }
    // 主元更高的行后移一格给 x 让位，顺便消掉它们在 x 主元位的 1。
    int i = rank;
    for (; i && row[i - 1] > x; --i) row[i] = min(row[i - 1], row[i - 1] ^ x);
    row[i] = x;
    ++rank;
    return true;
  }
  bool contains(u64 x) const { return !reduce(x); }
  // 全部取反后，求最大就变成求最小。
  u64 max_xor(u64 seed = 0) const { return ~reduce(~seed); }
  optional<u64> min_xor() const { return kth(1); }
  optional<u64> kth(u128 index, bool allow_empty = false) const
  {
    // 能取到 0 时它排第一，减 1 后，编号 0 就对应 0。
    if (!index) return nullopt;
    index -= allow_empty || dependent;
    if (index >> rank) return nullopt;
    // 满秩且允许 0 时有 2^64 种，扣掉 0 后的编号才一定放得进 u64。
    u64 k = index;
    // k 的二进制第 i 位是 1，就选 row[i]。
    // countr_zero 找最低位的 1，k &= k - 1 把它去掉。
    // 只看是 1 的位，比逐位判断快几倍。
    u64 x = 0;
    for (; k; k &= k - 1) x ^= row[countr_zero(k)];
    return x;
  }
};
#endif
