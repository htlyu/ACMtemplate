// 读 n,q、无向树边和点权。操作 1 u 让 u 的所有邻点加一，2 u v 让 u 减去 v，
// 3 u 输出所有邻点的异或和。本例的点权运算对 2^32 取模。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

// 从低位开始分叉的字典树，存多个集合，能整体加一和合并。
template <int Bits = 64> struct CarryTrie
{
  // 存的数只做位运算和加一，用无符号数，Bits = 64 时也能自然进位。
  // 32 位够用时就用 32 位存，省内存也更快。
  using Word = conditional_t<Bits <= 32, unsigned, u64>;
  // 只留低 Bits 位。
  static constexpr Word mask = ~0ULL >> (64 - Bits);
  // 每个节点代表一棵子树，只在各数第一次出现不同的那一位分叉。
  struct Node
  {
    // x 是子树内各数相同的低位。分叉节点再把分叉位置为 1，
    // 所以分叉位就是 x 最高的 1。
    // s 是子树内所有数的异或和。
    // 孩子的 x 和 s 只有比父亲分叉位更高的位可信，其余可能过期。
    Word x, s;
    // child 是 0 侧孩子的下标，为 -1 表示这是叶子，只存一种数。
    // cnt 是子树内有几个数，重复的也算。用 32 位存，省内存。
    int32_t child, cnt;
    // 取出分叉位，叶子返回 0。
    Word bit() const { return child < 0 ? 0 : bit_floor(x); }
  };
  // 所有集合共用这个节点池。兄弟总是相邻，p ^ 1 就是 p 的兄弟。
  // spare 是一对空闲节点的下标，它的 child 记着下一对，0 表示没有。
  vector<Node> tr;
  int spare = 0;
  // 放入一对兄弟，返回 b 所在的奇数下标，a 在它前一格。
  // 根总在奇数格，所以根为 0 可表示空集。
  int make(Node a, Node b)
  {
    int p = spare;
    if (p) spare = tr[p].child;
    else
    {
      p = ssize(tr) + 1;
      tr.resize(p + 1);
    }
    tr[p - 1] = a;
    tr[p] = b;
    return p;
  }
  // 回收 p 和它的兄弟，p | 1 是两者中的奇数下标。
  void drop(int p) { tr[p | 1].child = exchange(spare, p | 1); }
  Word sum(int p) const { return p ? tr[p].s : 0; }
  // 把子树 q 并进节点 k。v 是当前要看的最低位。
  // 比 v 低的位已由祖先比较过，这里不看。
  void join(int k, Node q, Word v = 1)
  {
    auto& p = tr[k];
    Word a = p.bit(), b = q.bit();
    // 让 p 是分叉更低的一方。叶子的 0 减一变成最大值，排最后。
    if (a - 1 > b - 1) swap(p, q), swap(a, b);
    // d 是在 p 的分叉位以下，两边不同的那些位。
    Word d = (p.x ^ q.x) & (a - v);
    if (d)
    {
      // 只留最低的不同位，在这里新建分叉 w。
      d &= -d;
      Node w{(p.x & (d - 1)) | d, p.s ^ q.s, 0, p.cnt + q.cnt};
      // make 返回 q 的下标，p 在它前一格。p 在 0 侧时就取前一格。
      bool front = !(p.x & d);
      w.child = make(p, q) - front;
      // make 可能让数组搬家，引用 p 已失效，要用 tr[k]。
      tr[k] = w;
      return;
    }
    p.s ^= q.s;
    p.cnt += q.cnt;
    // 两边都是叶子，而且是同一个数，不用再往下。
    if (!a) return;
    int u = p.child;
    // q 分叉更高，说明它整个落在 p 的某一侧。
    if (a != b) return join(u ^ bool(q.x & a), q, 2 * a);
    // 分叉位相同：先回收 q 的孩子，再把 0 侧、1 侧分别合并。
    Node x = tr[q.child], y = tr[q.child ^ 1];
    drop(q.child);
    join(u, x, 2 * a);
    join(u ^ 1, y, 2 * a);
  }
  // 把 y 并入 x，然后 y 变成空集。
  void merge(int& x, int& y)
  {
    if (!x) swap(x, y);
    if (!y) return;
    Node q = tr[y];
    drop(y);
    y = 0;
    join(x, q);
  }
  void insert(int& p, Word x)
  {
    x &= mask;
    Node q{x, x, -1, 1};
    if (p) join(p, q);
    else p = make({}, q);
  }
  // v 是递归用的参数，调用时不用传。
  int count(int p, Word x, Word v = 1) const
  {
    if (!p && v == 1) return 0;
    auto& t = tr[p];
    Word b = t.bit();
    // 公共低位对不上，说明子树里没有 x。
    if ((t.x ^ x) & mask & (b - v)) return 0;
    return b ? count(t.child ^ bool(x & b), x, 2 * b) : t.cnt;
  }
  // 删除一份 x，不存在就返回 false。
  bool erase(int& p, Word x, Word v = 1)
  {
    if (!p && v == 1) return false;
    auto& t = tr[p];
    Word b = t.bit();
    if ((t.x ^ x) & mask & (b - v)) return false;
    if (b)
    {
      // q 是 x 所在的一侧，r 是另一侧。
      int q = t.child ^ bool(x & b), r = q ^ 1;
      if (!erase(q, x, 2 * b)) return false;
      // q 删空了，让 r 顶替当前节点。
      // 低位沿用当前节点的，分叉位看留下哪侧，更高位取自 r。
      if (!tr[q].cnt)
      {
        t.x = (t.x ^ (x & b)) | (tr[r].x & -(2 * b));
        t.child = tr[r].child;
        drop(q);
      }
    }
    t.s ^= x & mask;
    --t.cnt;
    // 整个集合删空，归还根。
    if (!t.cnt && v == 1) drop(exchange(p, 0));
    return true;
  }
  // 子树里每个数加上 v，返回异或和变化了哪些位。
  Word increment(int p, Word v = 1)
  {
    if (!p && v == 1) return 0;
    auto& t = tr[p];
    Word b = t.bit(), old = t.x;
    t.x = (t.x + v) & mask;
    // 公共低位一起变。个数是奇数才影响异或和，偶数个会抵消。
    Word d = t.cnt & 1 ? old ^ t.x : 0;
    // 分叉位由 1 变 0，说明进位到了这里，每个数的这一位都翻转。
    if (b && !(t.x & b))
    {
      t.x = b;
      // 于是两侧互换：0 侧孩子换成它的兄弟。
      t.child ^= 1;
      // 原来在 1 侧的数变成 0 并继续进位，只需递归这一侧。
      d = (d & (2 * b - 1)) ^ increment(t.child, 2 * b);
    }
    t.s ^= d;
    return d;
  }
};

// 树上把一个点的所有邻点加一，并查询邻点权值的异或和。
template <int Bits = 64> struct NeighborhoodXor
{
  CarryTrie<Bits> trie;
  // 每个点管理自己的孩子，按度数（邻点个数）分两种存法。
  // 度数不超过 16：first 是第一个孩子，link 是下一个兄弟，
  //   sum 是孩子的异或和。此时 root 和 shift 一直是 0。
  // 度数超过 16：孩子的权值放进 Trie，root 是它的根，
  //   shift 是孩子们一起加过多少。
  // base 加上父亲的 shift 才是点权。权值只保留低 Bits 位。
  struct Node
  {
    int parent, first, link, root;
    u64 sum, shift, base;
  };
  vector<Node> tr;
  NeighborhoodXor(const vector<vector<int>>& g, const vector<u64>& a, int start = 1)
      : tr(g.size())
  {
    // 从根开始一层层往下走，order 是走到各点的先后顺序。
    // 根的父亲是 0 号点，它的权值一直是 0，不影响异或。
    vector<int> order{start};
    for (int i = 0; i < ssize(order); ++i)
    {
      int u = order[i];
      tr[u].base = a[u];
      for (int v : g[u])
        if (v != tr[u].parent)
        {
          order.push_back(v);
          tr[v].parent = u;
          tr[v].link = exchange(tr[u].first, v);
          tr[u].sum ^= a[v];
          if (g[u].size() > 16) trie.insert(tr[u].root, a[v]);
        }
    }
  }
  // u 现在的点权。
  u64 value(int u) const { return (tr[u].base + tr[tr[u].parent].shift) & trie.mask; }
  // 孩子的异或和，再异或上父亲的权值。
  u64 query(int u) const
  {
    u64 s = tr[u].root ? trie.sum(tr[u].root) : tr[u].sum;
    return (s ^ value(tr[u].parent)) & trie.mask;
  }
  // 只改 u 一个点，同时更新父亲存的孩子信息。
  void add(int u, u64 d)
  {
    auto& p = tr[tr[u].parent];
    u64 old = value(u);
    tr[u].base += d;
    // 父亲用 Trie 时，删掉旧权值，再放入新权值。
    if (p.root)
    {
      trie.erase(p.root, old);
      trie.insert(p.root, value(u));
    }
    else p.sum ^= old ^ value(u);
  }
  // u 的每个邻点加一，u 自己不变。
  void increment_neighbors(int u)
  {
    // 先给孩子加一：Trie 整体加一，链则逐个加并重算异或和。
    if (tr[u].root)
    {
      ++tr[u].shift;
      trie.increment(tr[u].root);
    }
    else
    {
      tr[u].sum = 0;
      for (int v = tr[u].first; v; v = tr[v].link) tr[u].sum ^= ++tr[v].base;
    }
    // 父亲也是邻点，单独加一。
    if (tr[u].parent) add(tr[u].parent, 1);
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  vector<vector<int>> g(n + 1);
  for (int i = 1; i < n; ++i)
  {
    int u, v;
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  vector<u64> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  NeighborhoodXor<32> tree(g, a);
  while (q--)
  {
    int op, u;
    cin >> op >> u;
    if (op == 1) tree.increment_neighbors(u);
    else if (op == 2)
    {
      u64 v;
      cin >> v;
      tree.add(u, -v);
    }
    else cout << tree.query(u) << '\n';
  }
}
