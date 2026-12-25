#ifndef ACM_STRING_PERSISTENT_TRIE_FAST
#define ACM_STRING_PERSISTENT_TRIE_FAST
namespace fast
{
// 可持久化 01 Trie：数列只在末尾追加，查询任意区间。
struct PersistentTrie
{
  // 第 i 个版本对应前 i 个数，x 是其中最后一个数。
  // 某位的另一侧，指更高位都与 x 相同、这一位相反的数。
  // split 的某位为 1，表示前 i 个数里有这一位的另一侧。
  // 另一侧最近的位置记在 tr 中，从 first 起按高位到低位放。
  // cnt 是 x 在前 i 个数里出现的次数。
  // 位置和次数用 32 位存，省内存也更快。
  struct Version
  {
    u64 x, split;
    int32_t first, cnt;
  };
  vector<Version> v{{}};
  vector<int32_t> tr;
  // 只保留低 bits 位的掩码。
  u64 mask;
  explicit PersistentTrie(int bits = 64, int capacity = 0)
  {
    mask = ~0ULL >> (64 - bits);
    tr.reserve(bits * capacity);
    v.reserve(capacity + 1);
  }
  // 取版本 r 在位 b 上另一侧的最近位置。
  // split & -b 留下不低于 b 的位，数 1 的个数就知道它排第几个。
  int side(int r, u64 b) const { return tr[v[r].first + popcount(v[r].split & -b) - 1]; }
  void append(u64 x)
  {
    int r = ssize(v) - 1;
    x &= mask;
    // 与上一个数相同，直接共用它的整张表。
    if (v.back().x == x)
    {
      v.push_back(v.back());
      ++v.back().cnt;
      return;
    }
    // first 是新版本的表在 tr 里的起点。
    int32_t first = tr.size();
    // left 是还没处理的低位。r 是目前与 x 高位相同的最近版本。
    u64 split = 0, left = mask;

    while (r)
    {
      // b 是 x 与版本 r 的数首次不同的位，为 0 表示两数相等。
      u64 b = bit_floor(x ^ v[r].x);
      // 比 b 高的位上两数相同，另一侧的位置也相同，整段抄过来。
      // -b - b 只留下比 b 高的位。
      u64 same = v[r].split & left;
      if (b) same &= -b - b;
      // k 是这段在 tr 里的起点，len 是段长。
      int k = v[r].first + popcount(v[r].split & ~left);
      int len = popcount(same);
      split |= same | b;
      for (int i = 0; i < len; ++i) tr.push_back(tr[k + i]);
      if (!b) break;
      // 在位 b 上 r 成了 x 的另一侧。再跳到与 x 同侧的版本继续。
      tr.push_back(r);
      r = v[r].split & b ? tr[k + len] : 0;
      left = b - 1;
    }
    v.push_back({x, split, first, v[r].cnt + 1});
  }

  // 在前 i 个数里找 x 最后出现的位置。
  // 没有就返回 0，途中早于 l 也返回 0。x 要先截到低 bits 位。
  int last(int i, u64 x, int l = 1) const
  {
    while (u64 b = bit_floor(v[i].x ^ x))
    {
      if (!(v[i].split & b)) return 0;
      i = side(i, b);
      if (i < l) return 0;
    }
    return i;
  }
  // 数 x 在第 l 到 r 项出现几次：两个前缀的次数相减。
  int count(int l, int r, u64 x) const
  {
    if (l > r) return 0;
    x &= mask;
    int p = last(r, x, l);
    if (p < l) return 0;
    // 总共只出现一次，那一次就在区间里，不用再查前面。
    return v[p].cnt == 1 ? 1 : v[p].cnt - v[last(l - 1, x)].cnt;
  }
  // 在第 l 到 r 项里选一个数，使它与 x 的异或最大。
  optional<u64> max_xor(int l, int r, u64 x) const
  {
    if (l > r) return nullopt;
    u64 left = mask;
    // 从高到低，只看当前数与 x 相同、又有另一侧可换的位。
    // 当前数在某位已与 x 不同，就不用换。
    while (u64 b = bit_floor(v[r].split & ~(v[r].x ^ x) & left))
    {
      int q = side(r, b);
      // 另一侧最近的位置仍在区间内，才能换过去。
      if (q >= l) r = q;
      left = b - 1;
    }
    return (v[r].x ^ x) & mask;
  }
};
} // namespace fast
#endif
