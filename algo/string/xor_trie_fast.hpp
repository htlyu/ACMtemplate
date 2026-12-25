#ifndef ACM_STRING_XOR_TRIE_FAST
#define ACM_STRING_XOR_TRIE_FAST
namespace fast
{
// 可增删的 01 字典树：求最大异或，以及 minimax（见下面同名函数）。
struct XorTrie
{
  // 叶子：x 是数本身，c 是出现次数的相反数。c 为 0 表示空树。
  // 分叉：x 是这棵子树的 minimax，c 是左孩子下标 * 64 + 分叉位。
  // 左孩子这一位是 0，右孩子是 1。两者下标相邻，p ^ 1 就是兄弟。
  struct Node
  {
    u64 x;
    int c;
  };
  // 1 号是根，0 号不用。
  vector<Node> tr{{}, {}};
  // mask 的低 bits 位全为 1，用来只保留低位。
  u64 mask;
  // spare 是一对空闲节点中靠左的下标，0 表示没有。
  // 该节点的 c 记着下一对空闲节点。
  int spare = 0;
  explicit XorTrie(int bits = 64) : mask(~0ULL >> (64 - bits)) {}
  // 任选一个 y，让它与各数异或的最大值尽量小，返回这个最小值。
  u64 minimax(int p = 1) const { return tr[p].c > 0 ? tr[p].x : 0; }
  // 只看分叉位往下走，返回到达的叶子和经过的分叉数。
  // path 记下沿途的分叉，供之后往上更新。
  pair<int, int> find(u64 x, int* path = nullptr) const
  {
    int p = 1, h = 0;
    while (tr[p].c > 0)
    {
      if (path) path[h++] = p;
      int i = tr[p].c;
      p = (i >> 6) + ((x >> (i & 63)) & 1);
    }
    return {p, h};
  }
  // d 为 1 是插入一份，为 -1 是删除一份。
  bool add(u64 x, int d = 1)
  {
    int path[64];
    x &= mask;
    auto [p, h] = find(x, path);
    // 树是空的，或叶子正好是 x：只需改次数。
    if (!tr[p].c || tr[p].x == x)
    {
      if (!tr[p].c && d < 0) return false;
      // 次数存成负数，所以加一份是减 d。
      tr[p] = {x, tr[p].c - d};
      // 还有剩余，或整棵树只有这一个叶子，就不用改形状。
      if (tr[p].c || !h) return true;
      // x 被删光：让兄弟顶替父亲，空出的一对节点留着复用。
      int q = path[--h], i = tr[q].c >> 6;
      tr[q] = tr[p ^ 1];
      tr[i].c = exchange(spare, i);
    }
    else
    {
      if (d < 0) return false;
      // b 是 x 与叶子不同的最高位，新分叉就在这一位。
      u64 b = bit_floor(x ^ tr[p].x);
      // 分叉的 minimax 最高位就是分叉位，比 b 小说明它更低。
      // 更低的分叉都要挂到新分叉下面，所以继续往上走。
      while (h && tr[path[h - 1]].x < b) p = path[--h];
      if (!spare)
      {
        spare = tr.size();
        tr.resize(spare + 2);
      }
      // 取出一对空节点，x 占其中一个，原来的子树占另一个。
      int i = exchange(spare, tr[spare].c), j = i + bool(x & b);
      tr[j] = {x, -1};
      tr[j ^ 1] = tr[p];
      tr[p] = {b, (i << 6) | countr_zero(b)};
    }
    // 往上重算 minimax。某一层没变，更上面也不会变。
    while (h)
    {
      auto& [s, c] = tr[path[--h]];
      int i = c >> 6;
      u64 v = (1ULL << (c & 63)) + min(minimax(i), minimax(i + 1));
      if (s == v) break;
      s = v;
    }
    return true;
  }
  int count(u64 x) const
  {
    auto a = tr[find(x).first];
    return a.x == (x & mask) ? -a.c : 0;
  }
  // 每个分叉都走与 x 相反的一侧，走到的数与 x 异或最大。
  optional<u64> max_xor(u64 x) const
  {
    if (!tr[1].c) return nullopt;
    return (tr[find(~x).first].x ^ x) & mask;
  }
};
} // namespace fast
#endif
