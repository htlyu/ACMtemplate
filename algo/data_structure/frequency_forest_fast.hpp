#ifndef ACM_DATA_STRUCTURE_FREQUENCY_FOREST_FAST
#define ACM_DATA_STRUCTURE_FREQUENCY_FOREST_FAST
// 放节点的数组，平时就是 vector。
// 要保留旧树时节点很多，改用 deque：它一块一块地加长，
// 不像 vector 那样搬家，最多时占的内存约少一半。
template <class T, bool Persistent> struct NodePool : vector<T>
{
  using vector<T>::vector;
};
template <class T> struct NodePool<T, true> : deque<T>
{
  using deque<T>::deque;
};
// 一片压缩的二进制树，每棵树存一袋可重复的数（下面叫键）。
// Persistent 为 true 时，操作后旧树仍能用。
template <bool Persistent = false> struct FrequencyForest
{
  struct Node
  {
    // 叶子的 x 是键。分叉的 x 是分界：键小于 x 走左边，否则走右边。
    int x;
    // ls、rs 是左右孩子，cnt 是总个数，mx 是最高出现次数。
    // 用 32 位存，省内存也更快。所以键和总个数不能超过 20 亿。
    int32_t ls, rs, cnt, mx;
    // 设 w 是 x 最低位的 1，分叉管 [x-w, x+w-1]，这里返回 2w-1。
    // 叶子返回 0。x & ~mask 和 x | mask 就是范围的两端。
    int mask() const { return ls ? x ^ (x - 1) : 0; }
  };
  // 编号为正是真节点，0 是空树。
  // 编号 -x 表示只有一个键 x 且只出现一次，不占节点。
  NodePool<Node, Persistent> tr;
  // sums[p] 是出现次数最高的那些键之和，不需要时为空。
  NodePool<int, Persistent> sums;
  // spare 是废节点链表的开头，链表借用节点的 ls 相连。
  int spare = 0;
  // 第一个参数是键的上限，这里用不到，留着是为了和正常版写法一样。
  explicit FrequencyForest(int, bool sum = true) : tr(1), sums(sum) {}
  // 取出节点的一份副本。编号为负时现场拼一片叶子。
  Node get(int p) const { return p < 0 ? Node{-p, 0, 0, 1, 1} : tr[p]; }
  int total(int p) const { return get(p).cnt; }
  int mode_sum(int p) const { return p < 0 ? -p : sums[p]; }
  pair<int, int> mode(int p) const { return {get(p).mx, mode_sum(p)}; }
  // 回收废节点。要保留旧树时不能回收。
  void drop(int p)
  {
    if (!Persistent && p > 0) tr[p].ls = exchange(spare, p);
  }
  // 写好一个节点并返回编号，p 是可以重复利用的旧节点。
  // x 不为 0 是写叶子，存 cnt 个 x。x 为 0 是由孩子 a、b 写分叉。
  // 拆成写叶子、写分叉两个函数，实测慢近一成，所以合着写。
  int put(int p, int32_t a, int32_t b, int x = 0, int32_t cnt = 0)
  {
    // 分叉少了一边就不需要它，返回另一边。叶子减到 0 次就成了空树。
    if (!cnt && (!a || !b))
    {
      drop(p);
      return a + b;
    }
    // 只出现一次的键不占节点。
    if (cnt == 1)
    {
      drop(p);
      return -x;
    }
    int sum = x;
    int32_t mx = cnt;
    if (!x)
    {
      auto l = get(a), r = get(b);
      // 新分叉的分界由左右两边最高的不同二进制位决定。
      x = p ? tr[p].x : r.x & -bit_floor(u64(r.x ^ l.x));
      cnt = l.cnt + r.cnt;
      mx = max(l.mx, r.mx);
      if (!sums.empty())
        sum = (l.mx == mx ? mode_sum(a) : 0) + (r.mx == mx ? mode_sum(b) : 0);
    }
    // 不能原地改时，先取一个废节点，没有再新开。
    if (Persistent || p <= 0) p = exchange(spare, tr[spare].ls);
    if (!p)
    {
      p = tr.size();
      tr.emplace_back();
      if (!sums.empty()) sums.emplace_back();
    }
    tr[p] = {x, a, b, cnt, mx};
    if (!sums.empty()) sums[p] = sum;
    return p;
  }
  int add(int p, int x, int d = 1) { return d ? merge(p, -x, d) : p; }
  // 合并两棵树。参数 d 只给 add 用：q 为负时，表示键 -q 加 d 个。
  int merge(int p, int q, int d = 1)
  {
    if (!q || (!p && q > 0)) return p + q;
    auto t = get(p), u = get(q);
    int c = q < 0 ? d : u.cnt;
    // 让 t 是范围较大的那棵。
    if (t.mask() < u.mask()) swap(t, u), swap(p, q);
    // 两棵的范围不相交，新建分叉，键小的放左边。
    if ((t.x ^ u.x) > t.mask())
    {
      // 只加 1 个时，编号 q 本身就代表它，不用写节点。
      if (q < 0 && d != 1) q = put(0, 0, 0, -q, d);
      if (u.x < t.x) swap(p, q);
      return put(0, p, q);
    }
    // 范围相同就左右分别合并，叶子则次数相加。
    // 否则 u 整个落在 t 的某一边，只往那一边走。
    if (t.mask() == u.mask())
    {
      drop(q);
      if (!t.ls) return put(p, 0, 0, t.x, t.cnt + c);
      t.ls = merge(t.ls, u.ls);
      t.rs = merge(t.rs, u.rs);
    }
    else if (u.x < t.x) t.ls = merge(t.ls, q, d);
    else t.rs = merge(t.rs, q, d);
    return put(p, t.ls, t.rs);
  }
  // 取出 [l, r] 内的键，返回 {留下的树, 取出的树}。
  pair<int, int> split(int p, int l, int r)
  {
    auto t = get(p);
    // 节点管 [L, R]。不相交就全留下，全包含就全取出。
    int L = t.x & ~t.mask(), R = t.x | t.mask();
    if (R < l || r < L) return {p, 0};
    if (l <= L && R <= r) return {0, p};
    // a、b 是两边留下的，c、d 是两边取出的。
    auto [a, c] = split(t.ls, l, r);
    auto [b, d] = split(t.rs, l, r);
    // 全取出或全留下时，原来的节点直接能用。
    if (!a && !b) return {0, p};
    if (!c && !d) return {p, 0};
    p = put(p, a, b);
    return {p, put(0, c, d)};
  }
  // 顺着最高次数往下走。last 为 true 时，次数相同就优先走右边。
  int mode_key(int p, bool last = true) const
  {
    auto t = get(p);
    if (!t.ls) return t.x;
    // 先看优先的那边，它达到最高次数就走它，否则走另一边。
    if (last) swap(t.ls, t.rs);
    return mode_key(get(t.ls).mx == t.mx ? t.ls : t.rs, last);
  }
  // 返回 [l, r] 内的 {总个数, 最高次数, 达到该次数的最小键}。
  array<int, 3> query(int p, int l, int r) const
  {
    // q 是最高次数所在的节点，次数相同时留靠左的。
    int cnt = 0, mx = 0, q = 0;
    auto go = [&](auto&& self, int p) -> void
    {
      auto t = get(p);
      int L = t.x & ~t.mask(), R = t.x | t.mask();
      if (l <= L && R <= r)
      {
        cnt += t.cnt;
        if (t.mx > mx) mx = t.mx, q = p;
      }
      else if (t.ls)
      {
        if (l < t.x) self(self, t.ls);
        if (r >= t.x) self(self, t.rs);
      }
    };
    go(go, p);
    return {cnt, mx, mode_key(q, false)};
  }
  // 按重数从小到大找第 k 个键，k 越界返回 0。
  int kth(int p, int k) const
  {
    if (k < 1 || k > total(p)) return 0;
    auto t = get(p);
    while (t.ls)
    {
      int c = total(t.ls);
      if (k <= c) t = get(t.ls);
      else k -= c, t = get(t.rs);
    }
    return t.x;
  }
  // 从小到大访问每个键，调用 visit(键, 出现次数)。
  void for_each(int p, auto&& visit) const
  {
    auto t = get(p);
    if (t.ls)
    {
      for_each(t.ls, visit);
      for_each(t.rs, visit);
    }
    else if (p) visit(t.x, (int)t.cnt);
  }
};
#endif
