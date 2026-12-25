#ifndef ACM_STRING_PERSISTENT_TRIE
#define ACM_STRING_PERSISTENT_TRIE
// 可持久化 01 Trie：数列只在末尾追加，查询任意区间。
struct PersistentTrie
{
  // ch 是 0、1 两个孩子，siz 是经过这个节点的数有几个。
  // 节点很多，用 32 位整数省内存。0 号是空节点，孩子也是 0。
  struct Node
  {
    int32_t ch[2], siz;
  };
  vector<Node> tr{{}};
  // root[i] 是只含前 i 个数的那棵 Trie 的根，叫第 i 个版本。
  vector<int> root{0};
  // 只看每个数的低 bits 位。
  int bits;
  explicit PersistentTrie(int bits = 64, int capacity = 0) : bits(bits)
  {
    tr.reserve(capacity * (bits + 1) + 1);
    root.reserve(capacity + 1);
  }
  // 从上一个版本复制出 x 经过的那条链，其余节点直接共用。
  void append(u64 x)
  {
    // p 是旧版本里对应的节点，新节点总在 tr 的末尾。
    int p = root.back();
    root.push_back(tr.size());
    tr.push_back(tr[p]);
    ++tr.back().siz;
    for (int b = bits - 1; b >= 0; --b)
    {
      int c = x >> b & 1;
      // 这一侧的孩子换成马上要新建的节点。
      tr.back().ch[c] = tr.size();
      p = tr[p].ch[c];
      tr.push_back(tr[p]);
      ++tr.back().siz;
    }
  }
  // 统计 x 在第 l 到 r 项出现几次：两个版本的叶子次数相减。
  int count(int l, int r, u64 x) const
  {
    if (l > r) return 0;
    int p = root[l - 1], q = root[r];
    for (int b = bits - 1; b >= 0; --b)
    {
      int c = x >> b & 1;
      p = tr[p].ch[c];
      q = tr[q].ch[c];
    }
    return tr[q].siz - tr[p].siz;
  }
  // 在第 l 到 r 项里选一个数，使它与 x 的异或最大。
  optional<u64> max_xor(int l, int r, u64 x) const
  {
    if (l > r) return nullopt;
    int q = root[r];
    u64 ans = 0;
    for (int b = bits - 1; b >= 0; --b)
    {
      // 换题改这里：c 是想走的一侧，现在取与 x 这一位相反的。
      int c = ~x >> b & 1;
      // 编号越大建得越晚。孩子的编号不小于 root[l]，说明它是
      // 追加第 l 项或更晚时建的，区间里有数在这一侧。
      // 否则一个都没有，只好走另一侧。
      if (tr[q].ch[c] < root[l]) c ^= 1;
      ans |= ((x >> b & 1) ^ c) << b;
      q = tr[q].ch[c];
    }
    return ans;
  }
};
#endif
