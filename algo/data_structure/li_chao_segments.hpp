#ifndef ACM_DATA_STRUCTURE_LI_CHAO
#define ACM_DATA_STRUCTURE_LI_CHAO
// 默认的函数类型：直线 kx + b。
// 换题改这里：改成员和求值公式，就能放别的函数。
struct RealLine
{
  long double k, b;
  long double operator()(int x) const { return k * x + b; }
};
// 李超树：不断加入直线或线段，查询某个 x 处谁最高（或最低）。
// Line 可换成自己的函数类型，要能用 f(x) 求值，结果能用 < 比较。
template <class Line = RealLine> struct LiChao
{
  // ls、rs 是左右孩子，0 表示空。
  // id 是留在这个区间的函数编号，它在整个区间都有效。
  // 节点很多，用 32 位存，省内存。
  struct Node
  {
    int32_t ls, rs, id;
  };
  vector<Node> tr{{}};
  vector<Line> f;
  int lo, hi, root = 0;
  bool minimum;
  LiChao(int l, int r, bool minimum = false) : lo(l), hi(r), minimum(minimum) {}
  auto value(int i, int x) const { return f[i - 1](x); }
  // 在 x 处，函数 i 是否胜过函数 j。
  // 换题改这里：值相同时留谁，由最后一行决定。
  bool better(int i, int j, int x) const
  {
    // 编号 0 表示这里还没有函数，有函数的一方赢。
    if (!i || !j) return i > j;
    auto a = value(i, x), b = value(j, x);
    if (a < b) return minimum;
    if (b < a) return !minimum;
    return i < j;
  }
  int add(Line z) { return add(z, lo, hi); }
  int add(Line z, int l, int r)
  {
    f.push_back(z);
    root = insert(root, lo, hi, l, r, f.size());
    return f.size();
  }
  // p 管 [L,R]，把只在 [l,r] 上有效的函数 i 放进去，返回节点编号。
  int insert(int p, int L, int R, int l, int r, int i)
  {
    if (!p) p = tr.size(), tr.push_back({});
    // 右移是向下取整，坐标为负时也对。
    int m = (L + R) >> 1, j = tr[p].id;
    if (l <= L && R <= r)
    {
      // 中点的胜者留在本节点，换完后 i 是败者。
      if (better(i, j, m)) tr[p].id = i, swap(i, j);
      if (!i || L == R) return p;
      // 败者在哪一端还能赢，就送去哪一侧。两端都输就丢掉。
      if (better(i, j, L)) tr[p].ls = insert(tr[p].ls, L, m, l, r, i);
      else if (better(i, j, R)) tr[p].rs = insert(tr[p].rs, m + 1, R, l, r, i);
      return p;
    }
    // 只盖住一部分。这部分的两端都输给本节点的函数，就整条丢掉。
    if (!better(i, j, max(L, l)) && !better(i, j, min(R, r))) return p;
    // 否则像线段树那样拆给左右孩子。
    if (l <= m) tr[p].ls = insert(tr[p].ls, L, m, l, r, i);
    if (r > m) tr[p].rs = insert(tr[p].rs, m + 1, R, l, r, i);
    return p;
  }
  // 从根走到 x 所在的位置，沿途的函数逐个比较。
  int query(int x) const
  {
    int p = root, L = lo, R = hi, ans = 0;
    while (p)
    {
      if (better(tr[p].id, ans, x)) ans = tr[p].id;
      int m = (L + R) >> 1;
      if (x <= m) p = tr[p].ls, R = m;
      else p = tr[p].rs, L = m + 1;
    }
    return ans;
  }
};
#endif

#ifndef ACM_DATA_STRUCTURE_LI_CHAO_SEGMENTS
#define ACM_DATA_STRUCTURE_LI_CHAO_SEGMENTS
// 加入整数端点的线段，查询某个 x 处最高或最低的是哪条，不丢精度。
struct LiChaoSegments
{
  // 高度可能不是整数，用分数 num / den 表示，den 总为正。
  struct Fraction
  {
    int num, den;
    // 交叉相乘比大小。num 到 2e18，den 到 2e9，乘积要用 i128。
    bool operator<(Fraction t) const { return (i128)num * t.den < (i128)t.num * den; }
  };
  // 换题改这里：一条线段怎么存，在 x 处的高度怎么算。
  // 左端点横坐标 l，左右端点高度 a、b，横向长度 d。
  struct Line
  {
    int l, a, b, d;
    Fraction operator()(int x) const
    {
      // k 是离左端的距离。离哪端越近，哪端的高度占比越大。
      int k = x - l;
      return {(d - k) * a + k * b, d};
    }
  };
  LiChao<Line> tree;
  LiChaoSegments(int l, int r, bool minimum = false) : tree(l, r, minimum) {}
  int add(int x1, int y1, int x2, int y2)
  {
    // 保证左端在前。竖线只留更优的一端，长度当作 1，避免除以 0。
    if (x1 > x2) swap(x1, x2), swap(y1, y2);
    if (x1 == x2) y1 = y2 = tree.minimum ? min(y1, y2) : max(y1, y2);
    return tree.add({x1, y1, y2, max(1LL, x2 - x1)}, x1, x2);
  }
  int query(int x) const { return tree.query(x); }
  Fraction value(int id, int x) const { return tree.value(id, x); }
};
#endif
