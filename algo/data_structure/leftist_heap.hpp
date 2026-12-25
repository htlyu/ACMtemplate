#ifndef ACM_DATA_STRUCTURE_LEFTIST_HEAP
#define ACM_DATA_STRUCTURE_LEFTIST_HEAP
// 左偏树：很多个小根堆，能把两堆合成一堆，也能给整堆加一个数。
struct LeftistHeap
{
  // 每个点的 val 不大于两个孩子的 val，所以堆顶最小。
  // add 是还没告诉孩子的加数。
  // dis 是一直往右走能经过几个点，规定左孩子的 dis 不小于右孩子。
  // fa 只用来找堆顶，和并查集一样。堆顶的 fa 是自己。
  // 编号用 32 位存，省内存也更快。
  struct Node
  {
    int val = 0, add = 0;
    int32_t ls = 0, rs = 0, dis = 0, fa = 0;
  };
  // 0 号表示空堆。
  vector<Node> t;
  // a[1] 到 a[n] 各自成为一堆。
  explicit LeftistHeap(const vector<int>& a) : t(a.size())
  {
    for (int i = 1; i < ssize(a); ++i) t[i] = {a[i], 0, 0, 0, 1, (int32_t)i};
  }

  // 找 x 所在堆的堆顶编号。
  int find(int x)
  {
    while (x != t[x].fa)
    {
      // 边走边把 fa 改成上级的上级，让以后的路变短。
      t[x].fa = t[t[x].fa].fa;
      x = t[x].fa;
    }
    return x;
  }
  int top(int x) { return t[find(x)].val; }

  // 换题改这里：给以 x 为顶的整棵子树打标记。
  void apply(int x, int v)
  {
    t[x].val += v;
    t[x].add += v;
  }
  void push(int x)
  {
    if (!t[x].add) return;
    if (t[x].ls) apply(t[x].ls, t[x].add);
    if (t[x].rs) apply(t[x].rs, t[x].add);
    t[x].add = 0;
  }

  // 合并堆顶为 x、y 的两堆，返回新堆顶。这里不管 fa。
  int meld(int x, int y)
  {
    // 有一堆是空的（编号 0），x + y 就是另一堆的编号。
    if (!x || !y) return x + y;
    // 让 x 当堆顶，值相同时选编号小的。
    // 换成大根堆就把下面第一个小于号改成大于号。
    if (t[y].val < t[x].val || (t[y].val == t[x].val && y < x)) swap(x, y);
    push(x);
    // y 并进右孩子，右边太长就左右交换。
    t[x].rs = meld(t[x].rs, y);
    if (t[t[x].ls].dis < t[t[x].rs].dis) swap(t[x].ls, t[x].rs);
    t[x].dis = t[t[x].rs].dis + 1;
    return x;
  }
  // 合并后让两个旧堆顶都指向新堆顶。
  // x 或 y 可能是 0，所以最后把 0 号的 fa 改回 0。
  int link(int x, int y)
  {
    int r = meld(x, y);
    t[x].fa = t[y].fa = r;
    t[0].fa = 0;
    return r;
  }

  int merge(int x, int y)
  {
    x = find(x);
    y = find(y);
    return x == y ? x : link(x, y);
  }
  void add(int x, int v) { apply(find(x), v); }
  // 删掉 x 所在堆的堆顶，返回新堆顶。
  int pop(int x)
  {
    x = find(x);
    push(x);
    int r = link(t[x].ls, t[x].rs);
    // 旧堆顶也要指向新堆顶，因为别的点的 fa 可能还是它。
    t[x] = {t[x].val, 0, 0, 0, 1, (int32_t)r};
    return r;
  }
  // 把 x 所在堆的堆顶的值改成 v，返回新堆顶。
  int replace_top(int x, int v)
  {
    x = find(x);
    int r = pop(x);
    t[x].val = v;
    return link(x, r);
  }
};
#endif
