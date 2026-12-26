#ifndef ACM_DATA_STRUCTURE_RANGE_ADD_TREE_FAST
#define ACM_DATA_STRUCTURE_RANGE_ADD_TREE_FAST
// 线段树：区间加、单点赋值，查区间和、最大值。没有懒标记。
struct RangeAddTree
{
  // loss 是 区间长*最大值-区间和。
  // g[0]、g[1] 是本段最大值比左、右半段最大值多多少。
  struct Node
  {
    // 和与最大值乘长度可各自合法，差却超出带符号范围。
    u64 loss;
    int g[2];
  };
  int n;
  // 整个数组的最大值。往下走时减去 g，就得到每一段的最大值。
  int mx = 0;
  // 每个分界 m 只出现一次，直接拿它当节点编号。叶子不用存。
  vector<Node> tr;
  explicit RangeAddTree(const vector<int>& a) : n(ssize(a) - 1), tr(a.size())
  {
    u64 sum = 0;
    // 建一段并返回它的最大值，sum 顺便累加走过的数。
    auto build = [&](auto&& f, int L, int R) -> int
    {
      if (L == R)
      {
        sum += a[L];
        return a[L];
      }
      u64 before = sum;
      int m = (L + R) / 2;
      int x = f(f, L, m), y = f(f, m + 1, R), z = max(x, y);
      tr[m] = {(u64)z * (R - L + 1) - (sum - before), z - x, z - y};
      return z;
    };
    if (n > 0) mx = build(build, 1, n);
  }
  // point 为真时是单点赋值，v 是新值。否则给 [l,r] 每项加 v。
  template <bool point = false> void add(int l, int r, int v)
  {
    if (l > r) return;
    // 节点管 [L,R]，z 是这一段原来的最大值，返回修改后的最大值。
    // 整段一起加时，loss 和 g 都不变，不用进去改。
    auto go = [&](auto&& f, int L, int R, int z) -> int
    {
      if (l <= L && R <= r)
      {
        // 赋值走到叶子才知道旧值，把 v 换成新旧之差，当作加法。
        if (point) v -= z;
        return z + v;
      }
      int m = (L + R) / 2;
      auto& u = tr[m];
      int x = z - u.g[0], y = z - u.g[1];
      if (l <= m) x = f(f, L, m, x);
      if (m < r) y = f(f, m + 1, R, y);
      int h = max(x, y);
      // 最大值从 z 变成 h，和增加了 v 乘以被改的个数。
      int len = point ? 1 : min(r, R) - max(l, L) + 1;
      u.loss += (u64)(h - z) * (R - L + 1) - (u64)v * len;
      u.g[0] = h - x, u.g[1] = h - y;
      return h;
    };
    mx = go(go, 1, n, mx);
  }
  void set(int i, int v) { add<true>(i, i, v); }
  // 从左到右把 [l,r] 拆成整段，依次交给 accept(和, 最大值)。
  // 整段被拒绝就拆开再试，单个数被拒绝就停。返回最后接受的位置。
  int walk(int l, int r, auto accept) const
  {
    if (l > r) return l - 1;
    int last = r;
    // last 不是 r 就表示已经停下。这时 go 返回 false，后面的段不再看。
    auto go = [&](auto&& f, int L, int R, int z) -> bool
    {
      while (L < R)
      {
        int m = (L + R) / 2;
        auto& u = tr[m];
        if (l <= L && R <= r && accept((int)((u64)z * (R - L + 1) - u.loss), z))
          return true;
        if (r <= m) R = m, z -= u.g[0];
        else
        {
          if (l <= m && !f(f, L, m, z - u.g[0])) return false;
          L = m + 1, z -= u.g[1];
        }
      }
      // 这里已是单个数，和与最大值都是 z。
      if (!accept(z, z)) last = L - 1;
      return last == r;
    };
    go(go, 1, n, mx);
    return last;
  }
  int sum(int l, int r) const
  {
    u64 s = 0;
    walk(l, r, [&](int x, int) { return s += x, true; });
    return s;
  }
  int maximum(int l, int r) const
  {
    int z = -inf;
    walk(l, r, [&](int, int x) { return z = max(z, x), true; });
    return z;
  }
  // 预算是 k，从 l 往右最多能买到哪里。能整段买下就扣掉这段的和。
  int max_right(int l, int r, int k) const
  {
    auto buy = [&](int x, int)
    {
      if (x > k) return false;
      k -= x;
      return true;
    };
    return walk(l, r, buy);
  }
};
#endif
