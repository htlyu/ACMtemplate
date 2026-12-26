#ifndef ACM_DATA_STRUCTURE_SEGMENT_TREE_MERGE
#define ACM_DATA_STRUCTURE_SEGMENT_TREE_MERGE
// 很多棵动态开点线段树，可以合并和分裂。每棵树是一张 键 → 信息 的表。
// 换题只改 Info：默认值表示空，加号是左段拼右段，join 是同键相加。
template <class Info> struct SegTreeMerge
{
  // 只留叶子和左右都有东西的分叉，叶子的 a 为 0。
  // 叶子的 x 是键。分叉的 x 是分界：小于 x 的键在左边，其余在右边。
  struct Node
  {
    int x, a, b;
    Info v;
  };
  // 0 号是空树。spare 是废节点链表的开头，用 a 串起来。
  vector<Node> t{Node{}};
  int spare = 0;

  Info all(int p) const { return t[p].v; }
  // 设 w 是 x 最低位的 1，分叉管 [x-w, x+w-1]，这里返回 2w-1。
  // 返回值越大，管的范围越大。叶子返回 0。
  u64 mask(int p) const { return t[p].a ? t[p].x ^ (t[p].x - 1) : 0; }
  // 新建一片叶子，有废节点就先拿来用。
  int make(int x, const Info& v)
  {
    int p = spare;
    spare = t[p].a;
    if (!p) p = t.size(), t.emplace_back();
    t[p] = {x, 0, 0, v};
    return p;
  }
  // 回收节点 p，挂到废节点链表的开头。
  void drop(int p) { t[p].a = exchange(spare, p); }
  // 把 p 的左右孩子设成 a、b。有一边空就不用分叉了，直接返回另一边。
  int pull(int p, int a, int b)
  {
    if (!a || !b) return drop(p), a + b;
    t[p] = {t[p].x, a, b, t[a].v + t[b].v};
    return p;
  }

  int add(int p, int x, const Info& v) { return merge(p, make(x, v)); }
  int merge(int p, int q)
  {
    if (!p || !q) return p + q;
    // 让 p 是范围较大的那棵。
    if (mask(p) < mask(q)) swap(p, q);
    auto [x, a, b, v] = t[p];
    auto [y, c, d, w] = t[q];
    // 范围不相交：新建分叉，分界由最高的不同二进制位决定。
    if (u64 diff = x ^ y; diff > mask(p))
    {
      if (x > y) swap(p, q);
      return pull(make(max(x, y) & -bit_floor(diff), {}), p, q);
    }
    // 范围相同：q 不再需要，叶子直接相加，分叉左右分别合并。
    // 否则 q 整个落在 p 的某一边，只往那边走。
    if (mask(p) == mask(q))
    {
      drop(q);
      if (!a)
      {
        t[p].v.join(w);
        return p;
      }
      a = merge(a, c);
      b = merge(b, d);
    }
    else if (y < x) a = merge(a, q);
    else b = merge(b, q);
    return pull(p, a, b);
  }
  // 返回 {键不超过 k 的树, 其余的树}。分叉归到没被切开的那一边。
  pair<int, int> split(int p, int k)
  {
    auto [x, a, b, v] = t[p];
    if (!a) return k < x ? pair(0LL, p) : pair(p, 0LL);
    if (k < x)
    {
      auto [l, r] = split(a, k);
      return {l, pull(p, r, b)};
    }
    auto [l, r] = split(b, k);
    return {pull(p, a, l), r};
  }
  Info query(int p, int l, int r) const
  {
    auto [x, a, b, v] = t[p];
    // 某一端不再受限就放宽成无穷，两端都不受限就整棵都要。
    if (l == -inf && r == inf) return v;
    if (!a) return l <= x && x <= r ? v : Info();
    if (r < x) return query(a, l, r);
    if (l >= x) return query(b, l, r);
    return query(a, l, inf) + query(b, -inf, r);
  }
  // 从小到大累加信息，返回第一个让 ok(累加结果) 成立的键。
  int find(int p, auto ok) const
  {
    Info s{};
    while (t[p].a)
    {
      Info w = s + t[t[p].a].v;
      if (ok(w)) p = t[p].a;
      else s = w, p = t[p].b;
    }
    return t[p].x;
  }
};
#endif
