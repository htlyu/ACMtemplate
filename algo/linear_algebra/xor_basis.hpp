#ifndef ACM_LINEAR_ALGEBRA_XOR_BASIS
#define ACM_LINEAR_ALGEBRA_XOR_BASIS
// 线性基：用至多 64 个数代表一堆数能异或出的所有值。
struct XorBasis
{
  // p[b] 是最高位的 1 在第 b 位的那个数，0 表示还没有。
  // p[b] 不为 0 时，别的数在第 b 位上都是 0。
  array<u64, 64> p{};
  // rank 是 p 里存了几个数。
  int rank = 0;
  // 放进来的数里，能否选出至少一个使异或和为 0。
  bool dependent = false;
  // 把 x 能消的位都消成 0。最后剩 0，说明能异或出 x。
  // x 的第 b 位是 1，异或 p[b] 才会变小，所以取 min。
  u64 reduce(u64 x) const
  {
    for (int b = bit_width(x) - 1; b >= 0; --b) x = min(x, x ^ p[b]);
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
    // x 归第 t 位管，把更高的那些数在第 t 位上的 1 消掉。
    int t = bit_width(x) - 1;
    for (int b = t + 1; b < 64; ++b) p[b] = min(p[b], p[b] ^ x);
    p[t] = x;
    ++rank;
    return true;
  }
  bool contains(u64 x) const { return !reduce(x); }
  // 从高位到低位，异或后变大就异或。
  // 换题改这里：想让结果最小，把 max 换成 min。
  u64 max_xor(u64 seed = 0) const
  {
    for (int b = 63; b >= 0; --b) seed = max(seed, seed ^ p[b]);
    return seed;
  }
  optional<u64> min_xor() const { return kth(1); }
  optional<u64> kth(u128 index, bool allow_empty = false) const
  {
    // 能取到 0 时它排第一，减 1 后，编号 0 就对应 0。
    if (!index) return nullopt;
    index -= allow_empty || dependent;
    // 这时 k 最大是 2 的 rank 次方减 1，超过就没有。
    if (index >> rank) return nullopt;
    // 满秩且允许 0 时有 2^64 种，扣掉 0 后的编号才一定放得进 u64。
    u64 k = index;
    // k 的二进制从低到高，依次决定 p 里从小到大的数选不选。
    u64 x = 0;
    for (int b = 0; k; ++b)
    {
      if (!p[b]) continue;
      if (k & 1) x ^= p[b];
      k >>= 1;
    }
    return x;
  }
};
#endif
