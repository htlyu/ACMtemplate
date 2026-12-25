#ifndef ACM_DATA_STRUCTURE_ORDERED_TREAP_FAST
#define ACM_DATA_STRUCTURE_ORDERED_TREAP_FAST
namespace fast
{
// 有序多重集合：能查排名，还能把不小于 c 的数一起减 c。
struct OrderedTreap
{
  // ch 是左右孩子，siz 是子树点数，pri 是随机优先级，大的在上。
  // value 用 128 位把两个数拼在一起，做一次加法就能同时改：
  // 高 64 位是被减次数，低 64 位是当前值。
  // value 只存与父亲的差，改一个点就等于改了整棵子树。
  struct Node
  {
    int ch[2], siz;
    u64 pri;
    u128 value;
  };
  vector<Node> tr{{}};
  // root 树放非负数，neg 树放负数，编号 0 是空点。
  // 非负数都在 lo 到 hi 之间，这两个界可以不紧。
  int root = 0, neg = 0, hi = -1, lo = inf;
  mt19937_64 rng;
  explicit OrderedTreap(u64 seed = chrono::steady_clock::now().time_since_epoch().count())
      : rng(seed)
  {
  }
  int size() const { return tr[root].siz + tr[neg].siz; }
  // 取出 x 的孩子（d=0 左，d=1 右），把它的 value 还原成真实值。
  // x 里的孩子编号没清掉，由调用处重新填。
  int cut(int x, int d)
  {
    int p = tr[x].ch[d];
    tr[p].value += tr[x].value;
    return p;
  }
  // 按 (值,编号) 拆成两棵：小于 (x,id) 的在前，其余在后。
  // id 默认 0，等于 x 的数都归后一棵。
  // id 传 -1 时，再顺便去掉值为 x 且编号最小的点。
  array<int, 2> split(int p, int x, int id = 0)
  {
    // 不用递归：往下走时借 siz 记上一个点 s。
    // 向右走时存 ~s，它一定是负数，回来时就知道走的是哪边。
    int s = 0;
    while (p)
    {
      int d = pair{(int)tr[p].value, p} < pair{x, id};
      tr[p].siz = d ? ~s : s;
      s = p;
      p = cut(p, d);
    }
    // z 是已拼好的两棵。沿来路往回走，逐点接上并恢复 siz。
    array<int, 2> z{};
    while (s)
    {
      auto& t = tr[s];
      int prev = t.siz, d = prev < 0;
      // 往回最先遇到的等值点编号最小，丢掉它，只留右子树。
      if (id < 0 && (int)t.value == x)
      {
        id = 0;
        z[1] = cut(s, 1);
      }
      else
      {
        t.ch[d] = z[!d];
        tr[z[!d]].value -= t.value;
        t.siz = 1 + tr[t.ch[0]].siz + tr[t.ch[1]].siz;
        z[!d] = s;
      }
      s = d ? ~prev : prev;
    }
    return z;
  }
  // 合并两棵树，值的范围可以交错。
  // ordered 表示一棵整体排在另一棵前面，此时不用拆，更快。
  int unite(int a, int b, bool ordered = false)
  {
    // link 指向下一个要填的孩子位置，base 是上一个根的真实值。
    int out, *link = &out;
    u128 base = 0;
    while (a && b)
    {
      // 让 a 是优先级大的根，它就是合并后的根。
      if (tr[a].pri < tr[b].pri) swap(a, b);
      *link = a;
      auto& t = tr[a];
      t.siz += tr[b].siz;
      // d 是接下来继续合并的那一侧。
      int d;
      if (ordered || tr[b].siz == 1)
        d = pair{(int)t.value, a} < pair{(int)tr[b].value, b};
      else
      {
        // 用根把 b 拆开。小的一半递归，大的留给循环，栈就不深。
        auto z = split(b, (int)t.value, a);
        d = tr[z[0]].siz < tr[z[1]].siz;
        if (z[!d])
        {
          t.ch[!d] = unite(cut(a, !d), z[!d]);
          tr[t.ch[!d]].value -= t.value;
        }
        b = z[d];
      }
      link = &t.ch[d];
      a = cut(a, d);
      // t 改成只存与上一个根的差，自己的真实值留给下一轮。
      u128 real = t.value;
      t.value -= base;
      base = real;
    }
    // 有一棵空了，剩下的整棵接上。
    int rest = a ? a : b;
    *link = rest;
    tr[rest].value -= base;
    return out;
  }
  // 返回新点编号，从 1 开始，按插入顺序递增。
  int insert(int x)
  {
    hi = max(hi, x);
    if (x >= 0) lo = min(lo, x);
    int p = tr.size();
    tr.push_back({{}, 1, rng(), (u64)x});
    int& r = x < 0 ? neg : root;
    r = unite(r, p);
    return p;
  }
  // 删一个当前值为 x 的数，多个时删最早插入的。没有则返回 false。
  bool erase(int x)
  {
    int& r = x < 0 ? neg : root;
    int n = tr[r].siz;
    auto [a, b] = split(r, x, -1);
    r = unite(a, b, true);
    return tr[r].siz != n;
  }
  // 从根往下查找，三种查询共用。K：找第 x 小。
  // P：找小于 x 的最大数和 x 的排名。S：找不小于 x 的最小数。
  template <char op> pair<int, optional<int>> walk(int x) const
  {
    // left 表示先查负数树，k 是当前子树最小数的排名。
    int m = tr[neg].siz;
    bool left = op == 'K' ? x <= m : x < 0;
    int k = left ? 1 : m + 1;
    optional<int> ans;
    u64 v = 0;
    for (int p = left ? neg : root; p;)
    {
      auto& t = tr[p];
      v += t.value;
      // v 一路累加差值得到真实值，r 是当前点的排名。
      int r = k + tr[t.ch[0]].siz;
      if (op == 'K' && r == x) return {r, (int)v};
      // d 为 1 往右走。P 在往右走时更新答案，S 在往左走时更新。
      int d = op == 'K' ? r < x : (int)v < x;
      if (op != 'K' && d == (op == 'P')) ans = v;
      if (d) k = r + 1;
      p = t.ch[d];
    }
    // 本树没找到：前驱取最大的负数，后继取最小的非负数。
    if (op != 'K' && !ans && left == (op == 'S')) ans = kth(m + (op == 'S'));
    return {k, ans};
  }
  int rank(int x) const { return walk<'P'>(x).first; }
  optional<int> kth(int k) const { return walk<'K'>(k).second; }
  optional<int> predecessor(int x) const { return walk<'P'>(x).second; }
  // 大于 x 就是不小于 x+1。
  optional<int> successor(int x) const { return walk<'S'>(x + 1).second; }
  // 所有不小于 c 的数减 c，它们的次数各加 1。
  void subtract_ge(int c)
  {
    if (c > hi) return;
    hi -= c;
    // 加上 step，高位次数加 1，低位值减 c。
    u128 step = (u128{1} << 64) - c;
    // 非负数全都要减，只改根。
    if (c <= lo)
    {
      lo -= c;
      tr[root].value += step;
      return;
    }
    // 拆出不小于 c 的 b，只对它减。
    lo = 0;
    hi = max(hi, c - 1);
    auto [a, b] = split(root, c);
    tr[b].value += step;
    // 减完全都小于 c，直接与 a 合并。
    if (hi < c)
    {
      root = unite(a, b);
      return;
    }
    // 减完仍不小于 c 的 v 都比 a 大，只有 u 要与 a 交错合并。
    auto [u, v] = split(b, c);
    root = unite(unite(a, u), v, true);
  }
  // 把子树 p 里每个点被减的次数写进 ans，v 是父亲的真实值。
  void collect(int p, u128 v, vector<int>& ans) const
  {
    if (!p) return;
    v += tr[p].value;
    ans[p] = v >> 64;
    collect(tr[p].ch[0], v, ans);
    collect(tr[p].ch[1], v, ans);
  }
  // 第 i 个插入的数被减了几次，已删除的为 -1。
  vector<int> subtraction_counts() const
  {
    vector<int> ans(tr.size(), -1);
    ans[0] = 0;
    collect(root, 0, ans);
    collect(neg, 0, ans);
    return ans;
  }
};
} // namespace fast
#endif
