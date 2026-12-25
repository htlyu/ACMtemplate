#ifndef ACM_DATA_STRUCTURE_FENWICK_2D
#define ACM_DATA_STRUCTURE_FENWICK_2D
// 二维树状数组：单格加，求子矩形的和。
struct Fenwick2D
{
  int n, m;
  // 把 n 行 m 列的格子连续存成一维。
  vector<int> bit;
  Fenwick2D(int n, int m) : n(n), m(m), bit(n * m) {}
  void add(int x, int y, int v)
  {
    // 内部从 0 编号，i |= i + 1 跳到下一个包含它的格子。
    for (int i = x - 1; i < n; i |= i + 1)
      for (int j = y - 1; j < m; j |= j + 1) bit[i * m + j] += v;
  }
  int sum(int x1, int y1, int x2, int y2) const
  {
    // 求第 l+1 到 r 个的和，也就是前 r 个减前 l 个。
    // f(i) 给出从 0 编号的第 i 格的值。
    // 两条路走到同一个数后，剩下的部分完全相同，提前停下。
    auto walk = [](int l, int r, auto f)
    {
      int s = 0;
      for (; r > l; r &= r - 1) s += f(r - 1);
      for (; l > r; l &= l - 1) s -= f(l - 1);
      return s;
    };
    // 行和列各做一次。正负号相乘，正好是四个角的加加减减。
    return walk(x1 - 1, x2, [&](int i)
                { return walk(y1 - 1, y2, [&](int j) { return bit[i * m + j]; }); });
  }
  int sum(int x, int y) const { return sum(1, 1, x, y); }
};
#endif
