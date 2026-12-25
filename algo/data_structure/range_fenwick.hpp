#ifndef ACM_DATA_STRUCTURE_RANGE_FENWICK
#define ACM_DATA_STRUCTURE_RANGE_FENWICK
// 树状数组：区间每项加 v，求区间和。
struct RangeFenwick
{
  int n;
  // 差分点 p 上有增量 w，表示第 p+1 项起每项加 w。
  // 每格管一段差分点，[0] 存 w 的和，[1] 存 w*p 的和。
  vector<array<int, 2>> bit;
  explicit RangeFenwick(int n) : n(n), bit((n + 1) / 2) {}
  void add(int l, int r, int v)
  {
    // 从第 l 项起加 v，再从第 r+1 项起减掉 v。
    for (int p : {l - 1, r})
    {
      // 点 0 和 1 合用第 0 格，点 2 和 3 合用第 1 格，依此类推。
      // 格子从 0 编号，i |= i + 1 跳到下一个包含它的格子。
      for (int i = p / 2; i < ssize(bit); i |= i + 1)
      {
        bit[i][0] += v;
        bit[i][1] += v * p;
      }
      v = -v;
    }
  }
  int sum(int x) const
  {
    // 点 p 让前 x 项的和增加 (x-p)*w，拆成 x*w - p*w。
    // x 为奇数时会多读到 p=x 的点，它乘的是 0，没有影响。
    int s = 0;
    for (int i = (x + 1) / 2; i > 0; i &= i - 1) s += bit[i - 1][0] * x - bit[i - 1][1];
    return s;
  }
  int sum(int l, int r) const { return sum(r) - sum(l - 1); }
};
#endif
