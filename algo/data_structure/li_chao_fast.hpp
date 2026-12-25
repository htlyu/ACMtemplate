#ifndef ACM_DATA_STRUCTURE_LI_CHAO_FAST
#define ACM_DATA_STRUCTURE_LI_CHAO_FAST
namespace fast
{
// 默认的函数类型：直线 kx + b。
struct RealLine
{
  long double k, b;
  long double operator()(int x) const { return k * x + b; }
};
// 李超树：不断加入直线或线段，查询某个 x 处谁最高（或最低）。
// Line 可换成自己的函数类型，要能用 f(x) 求值，结果能用 < 比较。
template <class Line = RealLine> struct LiChao
{
  // ls、rs 是左右孩子，id 是留在这个区间的函数编号。
  // 孩子为正是节点下标，为 0 是空，为 -i 表示那边只有函数 i。
  // 用 32 位存，省内存也更快。
  struct Node
  {
    int32_t ls, rs, id;
  };
  vector<Node> tr{{}};
  vector<Line> f;
  // range[i] 是函数 i 的定义范围，没记录的都是整个区间。
  vector<array<int, 2>> range;
  auto bounds(int i) const { return i < ssize(range) ? range[i] : array{lo, hi}; }
  int lo, hi, root = 0;
  bool minimum;
  LiChao(int l, int r, bool minimum = false) : lo(l), hi(r), minimum(minimum) {}
  auto value(int i, int x) const { return f[i - 1](x); }
  // 在 x 处，函数 i 是否胜过函数 j。
  bool better(int i, int j, int x) const
  {
    // 编号 0 表示这里还没有函数，有函数的一方赢。
    if (!i || !j) return i > j;
    auto a = value(i, x), b = value(j, x);
    // 值相同时小编号胜。所以 i 较小时，只要 j 没有严格更好，i 就胜。
    bool tie = i < j;
    return (tie == minimum ? b < a : a < b) != tie;
  }
  int add(Line z) { return add(z, lo, hi); }
  int add(Line z, int l, int r)
  {
    f.push_back(z);
    if (l > lo || r < hi)
    {
      range.resize(f.size(), {lo, hi});
      range.push_back({l, r});
    }
    root = insert(root, lo, hi, f.size());
    return f.size();
  }
  // 子树 p 管 [L,R]，把函数 i 放进去，返回新的子树。
  int insert(int p, int L, int R, int i)
  {
    if (!p) return -i;
    // 右移是向下取整，坐标为负时也对。
    int m = (L + R) >> 1;
    // 这里原来只有一条函数，现在才真正建节点。
    // 它盖满区间就留在本节点，否则分给两个孩子。
    if (p < 0)
    {
      auto [l, r] = bounds(-p);
      Node t{};
      if (l <= L && R <= r) t.id = -p;
      else
      {
        if (l <= m) t.ls = p;
        if (r > m) t.rs = p;
      }
      tr.push_back(t);
      p = tr.size() - 1;
    }
    auto& [ls, rs, j] = tr[p];
    auto [l, r] = bounds(i);
    // 接下来是否要进入左孩子、右孩子。
    bool go_left = l <= m, go_right = m < r;
    if (l <= L && R <= r)
    {
      bool left = better(i, j, L);
      // 本节点空着、只剩一个位置，或两端同一方胜，胜者直接留下。
      // 比右端要多算一次，所以估计划算时才比，不比也不影响答案。
      if (!j || L == R ||
          ((R == hi || rs <= 0 || !range.empty()) && left == better(i, j, R)))
      {
        if (left) j = i;
        return p;
      }
      // 中点的胜者留下，i 变成败者。
      // 左端和中点胜负不同，败者只可能在左边翻盘，否则去右边。
      bool win = L == m ? left : better(i, j, m);
      if (win) i = exchange(j, i);
      go_left = left != win;
      go_right = !go_left;
    }
    else if (j && !better(i, j, max(l, L)) && !better(i, j, min(r, R)))
      // i 只盖住一部分，且在重叠处两端都输，不用再往下放。
      return p;
    // 递归时 tr 可能搬家，ls、rs 会失效，所以重新从 tr[p] 里取。
    if (go_left) tr[p].ls = insert(tr[p].ls, L, m, i);
    if (go_right) tr[p].rs = insert(tr[p].rs, m + 1, R, i);
    return p;
  }
  // 从根走到 x 所在的位置，沿途的函数逐个比较。
  int query(int x) const
  {
    int p = root, L = lo, R = hi, ans = 0;
    while (p > 0)
    {
      auto [ls, rs, i] = tr[p];
      if (better(i, ans, x)) ans = i;
      int m = (L + R) >> 1;
      if (x <= m) p = ls, R = m;
      else p = rs, L = m + 1;
    }
    // 停在负编号时，还有一条函数没比，先看它的范围是否含 x。
    auto [l, r] = bounds(-p);
    return l <= x && x <= r && better(-p, ans, x) ? -p : ans;
  }
};
} // namespace fast
#endif
