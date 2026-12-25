#ifndef ACM_DATA_STRUCTURE_ORDERED_TREAP
#define ACM_DATA_STRUCTURE_ORDERED_TREAP
// 有序多重集合：能查排名，还能把不小于 c 的数一起减 c。
struct OrderedTreap
{
  // ls、rs 是左右孩子，siz 是子树点数，pri 是随机优先级，大的在上。
  // val 是当前值，cnt 是被减了几次。
  // sub、times 是懒标记：孩子们还欠着减 sub，次数还欠着加 times。
  struct Node
  {
    int ls = 0, rs = 0, siz = 0, pri = 0, val = 0, cnt = 0, sub = 0, times = 0;
  };
  // 编号 0 是空点。
  vector<Node> tr{{}};
  int root = 0;
  mt19937_64 rng;
  explicit OrderedTreap(u64 seed = chrono::steady_clock::now().time_since_epoch().count())
      : rng(seed)
  {
  }
  int size() const { return tr[root].siz; }
  // 换题改这里：子树要存和、最大值等，在 pull 里用两个孩子重算。
  // 存最大值时，要先把 0 号空点的最大值设成 -inf。
  void pull(int p) { tr[p].siz = tr[tr[p].ls].siz + tr[tr[p].rs].siz + 1; }
  // 换题改这里：整棵子树 p 减 x，次数加 k，孩子先欠着。
  void apply(int p, int x, int k)
  {
    if (!p) return;
    tr[p].val -= x;
    tr[p].cnt += k;
    tr[p].sub += x;
    tr[p].times += k;
  }
  // 把欠着的标记交给两个孩子，往下走之前调用。
  void push(int p)
  {
    if (!tr[p].times) return;
    apply(tr[p].ls, tr[p].sub, tr[p].times);
    apply(tr[p].rs, tr[p].sub, tr[p].times);
    tr[p].sub = tr[p].times = 0;
  }
  // 按 (值,编号) 拆成两棵：小于 (x,id) 的归 a，其余归 b。
  // id 传 0 时，等于 x 的数都归 b。
  void split(int p, int x, int id, int& a, int& b)
  {
    if (!p)
    {
      a = b = 0;
      return;
    }
    push(p);
    if (tr[p].val < x || (tr[p].val == x && p < id))
    {
      a = p;
      split(tr[p].rs, x, id, tr[p].rs, b);
    }
    else
    {
      b = p;
      split(tr[p].ls, x, id, a, tr[p].ls);
    }
    pull(p);
  }
  // 合并两棵树，要求 a 里的数都排在 b 前面。返回新根。
  int merge(int a, int b)
  {
    if (!a || !b) return a ? a : b;
    int p = tr[a].pri > tr[b].pri ? a : b;
    push(p);
    if (p == a) tr[p].rs = merge(tr[p].rs, b);
    else tr[p].ls = merge(a, tr[p].ls);
    pull(p);
    return p;
  }
  // 把单独的点 x 放进树里。效果等于按 x 拆开再合并两次，但快得多。
  // q 指向存着当前子树根的那个变量。
  void place(int x)
  {
    int v = tr[x].val;
    int* q = &root;
    // 优先级比 x 大的点留在上面，往下走一层，子树多一个点。
    // 换题时子树若还存了和、最大值，也要在 ++t.siz 旁边算上 v。
    while (*q && tr[*q].pri > tr[x].pri)
    {
      push(*q);
      auto& t = tr[*q];
      ++t.siz;
      q = t.val < v || (t.val == v && *q < x) ? &t.rs : &t.ls;
    }
    // x 取代这棵子树的根，原来的点拆开当它的左右孩子。
    split(*q, v, x, tr[x].ls, tr[x].rs);
    pull(x);
    *q = x;
  }
  // 把子树 p 的点逐个放进树里。p 的孩子会被改掉，先记下。
  void place_all(int p)
  {
    if (!p) return;
    push(p);
    int l = tr[p].ls, r = tr[p].rs;
    place(p);
    place_all(l);
    place_all(r);
  }
  // 返回新点编号，从 1 开始，按插入顺序递增。
  int insert(int x)
  {
    int p = tr.size();
    tr.push_back({.siz = 1, .pri = (int)rng(), .val = x});
    place(p);
    return p;
  }
  // 删一个当前值为 x 的数，多个时删最早插入的。没有则返回 false。
  bool erase(int x)
  {
    // 找等于 x 的数里最靠左的点 p，它的编号最小。
    int p = 0, a, b, c;
    for (int q = root; q;)
    {
      push(q);
      if (tr[q].val == x) p = q;
      q = tr[q].val < x ? tr[q].rs : tr[q].ls;
    }
    if (!p) return false;
    // 拆成 p 之前、p、p 之后三段，丢掉中间。
    split(root, x, p, a, b);
    split(b, x, p + 1, b, c);
    root = merge(a, c);
    return true;
  }
  // 小于 x 的个数加 1。
  int rank(int x)
  {
    int k = 1;
    for (int p = root; p;)
    {
      push(p);
      if (tr[p].val < x)
      {
        k += tr[tr[p].ls].siz + 1;
        p = tr[p].rs;
      }
      else p = tr[p].ls;
    }
    return k;
  }
  // 第 k 小，k 不在 1 到 size() 之间时返回空。
  optional<int> kth(int k)
  {
    if (k < 1 || k > size()) return nullopt;
    int p = root;
    while (true)
    {
      push(p);
      int m = tr[tr[p].ls].siz + 1;
      if (k == m) return tr[p].val;
      if (k < m) p = tr[p].ls;
      else
      {
        k -= m;
        p = tr[p].rs;
      }
    }
  }
  // 比 x 小的共 rank(x)-1 个，其中最大的就排第 rank(x)-1。
  optional<int> predecessor(int x) { return kth(rank(x) - 1); }
  // 不超过 x 的都小于 x+1，所以 rank(x+1) 就是下一个数的排名。
  optional<int> successor(int x) { return kth(rank(x + 1)); }
  // 所有不小于 c 的数减 c，它们的次数各加 1。
  void subtract_ge(int c)
  {
    // b 是要减的数，打上标记。
    int b, mid;
    split(root, c, 0, root, b);
    apply(b, c, 1);
    // 减完小于 c 的归 mid，会和 root 交错，要逐个放回。
    // 其余的仍比 root 里的都大，直接接在后面。
    split(b, c, 0, mid, b);
    place_all(mid);
    root = merge(root, b);
  }
  // 把子树 p 里每个点被减的次数写进 ans。
  void collect(int p, vector<int>& ans)
  {
    if (!p) return;
    push(p);
    ans[p] = tr[p].cnt;
    collect(tr[p].ls, ans);
    collect(tr[p].rs, ans);
  }
  // 第 i 个插入的数被减了几次，已删除的为 -1。
  vector<int> subtraction_counts()
  {
    // 删掉的点已经不在树里，走不到，所以先全填 -1。
    vector<int> ans(tr.size(), -1);
    ans[0] = 0;
    collect(root, ans);
    return ans;
  }
};
#endif
