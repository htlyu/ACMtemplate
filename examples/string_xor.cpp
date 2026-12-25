// 读 q 次操作。+ x 插入，- x 删除一次（不存在则忽略），? x 输出与 x 异或的最大值。
// 初始集合为空，空集询问输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

// 可增删的 01 字典树：求最大异或，以及 minimax（见下面同名函数）。
struct XorTrie
{
  // ch 是 0、1 两个孩子，siz 是子树里有几个数，0 表示空。
  // f 是只看子树里的数时 minimax 的答案。
  // 节点很多，孩子和个数用 32 位整数省内存。
  struct Node
  {
    int32_t ch[2]{}, siz = 0;
    u64 f = 0;
  };
  // 1 号是根，0 号是空节点，它的孩子也是 0。
  vector<Node> tr = vector<Node>(2);
  // 只看每个数的低 bits 位。
  int bits;
  explicit XorTrie(int bits = 64) : bits(bits) {}
  // 由两个孩子算出 p，p 的孩子按第 b 位分开。
  void pull(int p, int b)
  {
    auto &l = tr[tr[p].ch[0]], &r = tr[tr[p].ch[1]];
    // 换题改这里：只有一侧有数就照抄，两侧都有就必须付出 2^b。
    if (!l.siz) tr[p].f = r.f;
    else if (!r.siz) tr[p].f = l.f;
    else tr[p].f = (1ULL << b) + min(l.f, r.f);
  }
  // d 为 1 是插入一份，为 -1 是删除一份。
  bool add(u64 x, int d = 1)
  {
    if (d < 0 && !count(x)) return false;
    // path[b] 是按第 b 位选孩子之前所在的节点。
    int path[64], p = 1;
    for (int b = bits - 1; b >= 0; --b)
    {
      path[b] = p;
      tr[p].siz += d;
      int c = x >> b & 1;
      if (!tr[p].ch[c])
      {
        tr[p].ch[c] = tr.size();
        tr.emplace_back();
      }
      p = tr[p].ch[c];
    }
    tr[p].siz += d;
    // 从叶子往根重算经过的节点。
    for (int b = 0; b < bits; ++b) pull(path[b], b);
    return true;
  }
  int count(u64 x) const
  {
    int p = 1;
    for (int b = bits - 1; b >= 0; --b) p = tr[p].ch[x >> b & 1];
    return tr[p].siz;
  }
  // 选一个数，使它与 x 的异或最大。
  optional<u64> max_xor(u64 x) const
  {
    if (!tr[1].siz) return nullopt;
    int p = 1;
    u64 ans = 0;
    for (int b = bits - 1; b >= 0; --b)
    {
      // 换题改这里：c 是想走的一侧，现在取与 x 这一位相反的。
      int c = ~x >> b & 1;
      // 那一侧没有数，只好走另一侧。
      if (!tr[tr[p].ch[c]].siz) c ^= 1;
      ans |= ((x >> b & 1) ^ c) << b;
      p = tr[p].ch[c];
    }
    return ans;
  }
  // 任选一个 y，让它与各数异或的最大值尽量小，返回这个最小值。
  u64 minimax() const { return tr[1].f; }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  XorTrie trie;
  int q;
  cin >> q;
  while (q--)
  {
    char op;
    u64 x;
    cin >> op >> x;
    if (op == '+') trie.add(x);
    else if (op == '-') trie.add(x, -1);
    else
    {
      auto ans = trie.max_xor(x);
      if (ans) cout << *ans << '\n';
      else cout << "-1\n";
    }
  }
}
