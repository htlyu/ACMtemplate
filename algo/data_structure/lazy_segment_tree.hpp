#ifndef ACM_DATA_STRUCTURE_LAZY_SEGMENT_TREE
#define ACM_DATA_STRUCTURE_LAZY_SEGMENT_TREE
// 通用懒标记线段树。Info 是一段的答案，Tag 是要做的修改，两个都由你写。
template <class Info, class Tag> struct LazySegmentTree
{
  // 第 i 项放在 t[size + i]，节点 p 的孩子是 2p 和 2p + 1。
  // n 是元素个数，size 是叶子数（2 的幂），h 是层数。
  int n, size, h;
  vector<Info> t;
  // z[p] 是已作用在 p 上、还没传给孩子的修改。
  vector<Tag> z;

  // a[0] 不用。头尾各留一个空位，区间两端就不必特判。
  LazySegmentTree(const vector<Info>& a)
      : n(a.size() - 1), size(bit_ceil(a.size() + 1)), h(countr_zero((u64)size)),
        t(2 * size), z(size)
  {
    copy(a.begin() + 1, a.end(), t.begin() + size + 1);
    for (int p = size - 1; p; --p) pull(p);
  }

  void pull(int p) { t[p] = t[2 * p] + t[2 * p + 1]; }
  void apply(int p, const Tag& x)
  {
    t[p].apply(x);
    if (p < size) z[p].apply(x);
  }
  void push(int p)
  {
    apply(2 * p, z[p]);
    apply(2 * p + 1, z[p]);
    z[p] = Tag();
  }
  // l、r 换成区间外侧两片叶子的编号，再把它们祖先的标记从上往下传。
  void prepare(int& l, int& r)
  {
    l += size - 1, r += size + 1;
    for (int i = h; i; --i)
    {
      push(l >> i);
      if (l >> i != r >> i) push(r >> i);
    }
  }

  // 单点改成新信息。先下传旧标记，再覆盖叶子，最后更新祖先。
  void set(int i, const Info& x)
  {
    int p = size + i;
    for (int j = h; j; --j) push(p >> j);
    t[p] = x;
    while (p /= 2) pull(p);
  }
  void update(int l, int r, const Tag& x)
  {
    if (l > r) return;
    prepare(l, r);
    // 两端一起往上爬，夹在中间的兄弟节点整段修改。
    // a ^ b ^ 1 为 0 说明两端已是同一个父亲的左右孩子，可以停了。
    for (int a = l, b = r; a ^ b ^ 1; a /= 2, b /= 2)
    {
      if (a % 2 == 0) apply(a + 1, x);
      if (b % 2) apply(b - 1, x);
    }
    // 两端的祖先从下往上重算。
    for (l /= 2, r /= 2; l; l /= 2, r /= 2)
    {
      pull(l);
      if (l != r) pull(r);
    }
  }
  Info query(int l, int r)
  {
    if (l > r) return Info();
    prepare(l, r);
    // 左右分开累计，保证总是按从左到右的次序合并。
    Info a{}, b{};
    for (; l ^ r ^ 1; l /= 2, r /= 2)
    {
      if (l % 2 == 0) a = a + t[l + 1];
      if (r % 2) b = t[r - 1] + b;
    }
    return a + b;
  }

  // 树上二分：最小的 r，使第 l 到 r 项合并后满足 f，没有返回 n + 1。
  // f 要有单调性：一段满足了，再变长也一定满足。
  int find_first(int l, auto f)
  {
    l += size;
    for (int i = h; i; --i) push(l >> i);
    // s 是已经收下的部分，l 是接着要试的节点。
    Info s{};
    while (true)
    {
      // 左孩子换成父亲，起点不变，一次能试更长的一段。
      while (l % 2 == 0) l /= 2;
      Info x = s + t[l];
      if (f(x)) break;
      // 整段收下还不够，去试右边紧挨着的一段。
      // 编号变成 2 的幂，说明已经走出这一层的末尾。
      s = x;
      ++l;
      if (has_single_bit((u64)l)) return n + 1;
    }
    // 答案在 l 这一段里。往下走，左半不够就收下它，改去右半。
    while (l < size)
    {
      push(l);
      l *= 2;
      Info x = s + t[l];
      if (!f(x)) s = x, ++l;
    }
    return l - size;
  }
  // 往左找：最大的 l，使第 l 到 r 项合并后满足 f，没有返回 0。
  int find_last(int r, auto f)
  {
    r += size;
    for (int i = h; i; --i) push(r >> i);
    Info s{};
    while (true)
    {
      while (r % 2) r /= 2;
      Info x = t[r] + s;
      if (f(x)) break;
      // 编号是 2 的幂，说明这一段在本层最左边，前面没有了。
      s = x;
      if (has_single_bit((u64)r)) return 0;
      --r;
    }
    while (r < size)
    {
      push(r);
      r = 2 * r + 1;
      Info x = t[r] + s;
      if (!f(x)) s = x, --r;
    }
    return r - size;
  }
};
#endif
