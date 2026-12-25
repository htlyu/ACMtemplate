#ifndef ACM_DATA_STRUCTURE_VISIBLE_SLOPES
#define ACM_DATA_STRUCTURE_VISIBLE_SLOPES
// 横坐标 x 处有一根高 h[x] 的杆，数从原点能看到几根杆的顶端。
struct VisibleSlopes
{
  // x 是区间内斜率（高度除以横坐标）最大的位置，并列取靠左的。
  // c 是只看这个区间时可见的个数。
  struct Node
  {
    int x, c;
  };
  // size 是叶子数，由 n 补成 2 的幂。
  // t 只存内部节点，叶子由高度 h 直接算出。
  // 位置 size + 1 的高度一直是 0，t 一开始全填它来占位。
  int size;
  vector<int> h;
  vector<Node> t;
  explicit VisibleSlopes(int n)
      : size(bit_ceil((u64)n)), h(size + 2), t(size, {size + 1, 0})
  {
  }
  Node get(int p) const
  {
    if (p < size) return t[p];
    int x = p - size + 1;
    return {x, h[x] > 0};
  }
  int visible() const { return get(1).c; }
  // x 处的斜率 h[x] / x 是否比 y 处的大。交叉相乘，避免小数。
  bool higher(int x, int y) const { return h[x] * y > h[y] * x; }
  // 把 x 处的高度改成 v。
  void set(int x, int v)
  {
    int bound = max(h[x], v);
    h[x] = v;
    // 从叶子往上更新，w 是当前节点管几个位置。
    for (int p = size + x - 1, w = 1; p > 1; w *= 2)
    {
      // p 和它的兄弟是一左一右两个节点，左边编号是偶数，右边是奇数。
      // a、b 是左右两边斜率最大的位置，c、d 是左右两边的可见数。
      int i = p | 1;
      auto [a, c] = get(i - 1);
      auto [b, d] = get(i);
      // x 在右边，新旧高度都被左边挡住，上面的节点就不会变。
      if (p == i && bound * a <= h[a] * x) break;
      // 走到父亲，合并左右两边。右边最高的也被挡住时，只剩左边的。
      p /= 2;
      t[p] = {a, c};
      if (!higher(b, a)) continue;
      // 左边全为 0，或右边首个位置就超过左边：右边的计数照搬。
      if (!c || higher(i * w - size + 1, a)) c += d;
      else
      {
        // 右边斜率最大的一定可见，先算上，再往下找其余的。
        ++c;
        while (i < size && t[i].c > 1)
        {
          Node u = get(i * 2);
          // 左孩子能超过 a：右孩子的贡献不变，加上后进左孩子。
          // 否则左孩子全被挡住，只看右孩子。
          if (higher(u.x, a)) c += t[i].c - u.c, i *= 2;
          else i = i * 2 + 1;
        }
      }
      t[p] = {b, c};
    }
  }
};
#endif
