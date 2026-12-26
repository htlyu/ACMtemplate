#ifndef ACM_DATA_STRUCTURE_SEQUENCE_TREAP_FAST
#define ACM_DATA_STRUCTURE_SEQUENCE_TREAP_FAST
// 用随机平衡的二叉树存序列，中序遍历（左、根、右）就是序列顺序。
// K 是求和时位置权重的最高次数，区间加和翻转只有 K=0 能用。
// Sum 为加权和的返回类型，默认 int，需要大整数时指定 i128。
template <int K = 0, class Sum = int> struct SequenceTreap
{
  // 每个节点存序列里的一项，节点编号按创建先后从 1 开始，0 是空节点。
  struct Node
  {
    // c 是左右孩子，fa 是父亲，siz 是子树点数，删掉的点 siz 为 0。
    // 用 32 位存，省内存也更快。
    array<int32_t, 2> c{};
    int32_t fa = 0, siz = 0;
    // val 是本项的值，mx 是子树最大值，都不含祖先还欠着的加法。
    int val = 0, mx = -inf;
    // rev 表示整棵子树要翻转，但两个孩子还没交换。
    bool rev = false;
    // pri 是随机优先级，父亲的不小于孩子的，树因此不会太深。
    u64 pri;
    // s[k] 是子树内 值×位置ᵏ 的和，位置在子树内从 1 数。
    // 存 128 位是为了少取模：先攒着，数很大了才做一次除法。
    array<u128, K + 1> s{};
  };
  vector<Node> tr{{}};
  int root = 0, mod;
  mt19937_64 rng;
  // C[i][j] 是组合数，从 i 个里选 j 个的方案数。
  int C[K + 1][K + 1]{};
  explicit SequenceTreap(
      const vector<int>& a = {}, int mod = 0,
      u64 seed = chrono::steady_clock::now().time_since_epoch().count())
      : mod(mod), rng(seed)
  {
    for (int i = 0; i <= K; ++i)
      for (int j = 0; j <= i; ++j) C[i][j] = j ? C[i - 1][j - 1] + C[i - 1][j] : 1;
    tr.reserve(a.size() * 2);
    // 线性建树。p 是最后加入的点，沿父亲往上就是最右边的一条链。
    // 新点挤掉链尾优先级更小的点，被挤掉的整段成为它的左孩子。
    int p = 0;
    for (int i = 1; i < ssize(a); ++i)
    {
      make(a[i]);
      while (p && tr[p].pri < tr[i].pri)
      {
        tr[i].c[0] = pull(p);
        p = tr[p].fa;
      }
      tr[p].c[1] = i;
      tr[i].fa = p;
      p = i;
    }
    for (; p; p = tr[p].fa) root = pull(p);
  }
  int size() const { return tr[root].siz; }
  // 新建一个节点，返回编号。
  int make(int v)
  {
    auto& t = tr.emplace_back();
    t.val = v;
    t.pri = rng();
    return tr.size() - 1;
  }
  // 子树 p 前面多出 d 个位置，即位置 j 变成 d+j，求新的 k 次和。
  // v 是紧挨在 p 前面那一项的值，它的位置是 d，会一起算进去。
  u128 shift(int p, int k, int d, u128 v = 0) const
  {
    auto& s = tr[p].s;
    if (!d && k) return s[k];
    u128 z = s[0] + v;
    if constexpr (K)
      for (int i = 1; i <= k; ++i) z = norm(z) * d + C[k][i] * s[i];
    return z;
  }
  // 有模数且 K>0 时，把负数变成除以 mod 余数相同的非负数。
  u128 lift(int x) const { return K && mod && x < 0 ? x % mod + mod : x; }
  // x 右移 96 位不为 0，说明它达到 2 的 96 次方，这时才取模。
  // 更小的数再乘加一次也不会溢出，所以能省下大部分除法。
  u128 norm(u128 x) const { return K && mod && (x >> 96) ? x % mod : x; }
  // 用孩子重算 x 的大小、最大值和加权和，返回 x。
  // 给了 i 表示只有子树内第 i 个位置多了 v，加权和直接补上差值。
  int pull(int x, int i = 0, u128 v = 0)
  {
    auto& t = tr[x];
    auto& [l, r] = t.c;
    auto &a = tr[l], &b = tr[r];
    a.fa = b.fa = x;
    t.siz = a.siz + b.siz + 1;
    t.mx = max({a.mx, b.mx, t.val});
    // 没有右孩子时，x 就是接在左子树末尾的一项，也只补这一项。
    if (!i && !r)
    {
      t.s = a.s;
      i = t.siz;
      v = lift(t.val);
    }
    // 补差值时 v 依次变成 v·i、v·i²，正好是各次幂要补的量。
    if (i)
      for (auto& w : t.s)
      {
        w = norm(w + v);
        v = norm(v * i);
      }
    else
    {
      u128 w = lift(t.val);
      for (int k = 0; k <= K; ++k) t.s[k] = norm(a.s[k] + shift(r, k, a.siz + 1, w));
    }
    return x;
  }
  // 整棵子树加 v，先只改最大值与和，各项的值以后再改。
  void apply(int p, int v)
  {
    if (!p) return;
    auto& t = tr[p];
    t.mx += v;
    // v 可能攒了很多次加法，乘点数会超过 long long，所以用 128 位。
    t.s[0] += (u128)v * t.siz;
  }
  // 把欠着的加法和翻转交给两个孩子，往下走之前调用。
  void push(int p)
  {
    if constexpr (!K)
    {
      auto& t = tr[p];
      auto& [l, r] = t.c;
      // 欠账时 mx 已经加过，本项的 val 和两个孩子还没加。
      // 新旧最大值之差就是欠着的量，不用另存标记。
      int d = t.mx - max({tr[l].mx, tr[r].mx, t.val});
      if (d)
      {
        t.val += d;
        apply(l, d);
        apply(r, d);
      }
      if (t.rev)
      {
        swap(l, r);
        for (int v : t.c) tr[v].rev ^= 1;
        t.rev = false;
      }
    }
  }
  // 把子树 p 拆成前 k 项和其余项，返回两棵树的根。
  array<int32_t, 2> split(int32_t p, int k)
  {
    if (!k) return {0, p};
    if (k == tr[p].siz) return {p, 0};
    push(p);
    auto& c = tr[p].c;
    // m 是根在子树内的位置。d 为 1 表示根归前半，去右边继续拆。
    int m = tr[c[0]].siz + 1, d = k >= m;
    auto ans = split(c[d], k - d * m);
    // 拆出的两棵里，和根同一半的接回根下面，根再代表这一半。
    c[d] = ans[!d];
    ans[!d] = p;
    pull(p);
    return ans;
  }
  // 把 b 整段接到 a 后面，优先级大的当根，返回新根。
  int merge(int a, int b)
  {
    if (!a || !b) return a ? a : b;
    // d 为 1 表示 a 当根，b 往它的右边接。为 0 则反过来。
    int d = tr[a].pri > tr[b].pri, p = d ? a : b;
    push(p);
    auto& v = tr[p].c[d];
    v = d ? merge(v, b) : merge(a, v);
    return pull(p);
  }
  // 编号为 p 的项现在排第几，已删除返回 0。
  int position(int p) const
  {
    if (!tr[p].siz) return 0;
    int k = tr[tr[p].c[0]].siz + 1;
    for (;;)
    {
      // 有翻转标记，第 k 个就变成倒数第 k 个。
      if (tr[p].rev) k = tr[p].siz + 1 - k;
      if (p == root) return k;
      int f = tr[p].fa;
      // p 是右孩子，前面还有父亲和父亲的左子树。
      if (tr[f].c[1] == p) k += tr[tr[f].c[0]].siz + 1;
      p = f;
    }
  }
  // 所有单点和区间操作共用的递归。op 是操作的种类：
  // I 插入，D 删除，C 改值，A 区间加，M 最大值，S 加权和。
  // v 是新值或增量，op 为 S 时是次数 k。
  template <char op> i128 walk(int l, int r, int v = 0)
  {
    int x = op == 'I' ? make(v) : 0;
    // 插入时 ans 就是新点编号。求和时途中没取模，所以用 128 位。
    i128 ans = op == 'M' ? -inf : x;
    // go 处理子树 p，返回处理后的根。参数 f 就是 go 自己，用来递归。
    // l、r 换算成子树 p 内的位置，l 可以是 0 或负数。
    // l 不大于 1 时，p 的第一项在询问里排第 2-l，前面有 1-l 项。
    auto go = [&](auto&& f, int p, int l, int r) -> int
    {
      auto& t = tr[p];
      // 新点优先级更大就在这里当根，原子树拆开做它的左右孩子。
      if (op == 'I' && (!p || t.pri < tr[x].pri))
      {
        tr[x].c = split(p, l - 1);
        return pull(x);
      }
      // 整棵子树都在区间里，直接用存好的结果。
      if (l <= 1 && t.siz <= r)
      {
        if (op == 'A') apply(p, v);
        if (op == 'M') ans = max<i128>(ans, t.mx);
        if (op == 'S') ans = norm(ans + shift(p, v, 1 - l));
        if (op == 'A' || op == 'M' || op == 'S') return p;
      }
      push(p);
      auto& [a, b] = t.c;
      int i = tr[a].siz + 1;
      // 当前根在区间里，单独处理。改值时 ans 记下新旧之差。
      if (l <= i && i <= r)
      {
        if (op == 'D')
        {
          t.siz = 0;
          return merge(a, b);
        }
        if (op == 'C')
        {
          ans = lift(v - t.val);
          t.val = v;
        }
        if (op == 'A') t.val += v;
        if (op == 'M') ans = max<i128>(ans, t.val);
        if (op == 'S') ans = norm(ans + shift(0, v, i - l + 1, lift(t.val)));
      }
      // 区间碰到哪边就走哪边，右边的位置要减去 i。
      // 插到第 i 位就是排在当前根前面，所以插入时 l 等于 i 也走左边。
      if (l < i + (op == 'I')) a = f(f, a, l, r);
      if (i < r) b = f(f, b, l - i, r - i);
      // 查询没改内容，不用重算。改值时只补差值。
      return op == 'M' || op == 'S' ? p : pull(p, op == 'C' ? l : 0, ans);
    };
    root = go(go, root, l, r);
    return op == 'S' && mod ? (ans % mod + mod) % mod : ans;
  }
  // 以下位置都从 1 开始。insert 让新项排在第 i，返回它的编号。
  int insert(int i, int v) { return walk<'I'>(i, i, v); }
  void erase(int i) { walk<'D'>(i, i); }
  void set(int i, int v) { walk<'C'>(i, i, v); }
  // 末尾的 requires 表示 K 等于 0 时才有这个函数。
  void add(int l, int r, int v)
    requires(K == 0)
  {
    walk<'A'>(l, r, v);
  }
  void reverse(int l, int r)
    requires(K == 0)
  {
    // 切成三段，中间那段打上翻转标记，再按原顺序接回。
    auto [a, b] = split(root, l - 1);
    auto [p, c] = split(b, r - l + 1);
    tr[p].rev ^= 1;
    root = merge(merge(a, p), c);
  }
  int maximum(int l, int r) { return walk<'M'>(l, r); }
  int at(int i) { return maximum(i, i); }
  // 区间内第 1、2、3 项依次乘 1ᵏ、2ᵏ、3ᵏ，再求和。
  Sum weighted_sum(int l, int r, int k = 0) { return walk<'S'>(l, r, k); }
};
#endif
