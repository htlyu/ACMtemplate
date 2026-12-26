#ifndef ACM_DATA_STRUCTURE_RANGE_FENWICK_2D
#define ACM_DATA_STRUCTURE_RANGE_FENWICK_2D
// 二维树状数组：子矩形每格加 v，求子矩形的和。
struct RangeFenwick2D
{
  // n 是行数。相邻两行两列的差分点合成一组，w 是每行的组数。
  int n, w;
  // x 除以 2，向上取整。
  static int half(int x) { return (x + 1) / 2; }
  // 每组四个数，依次是 u、u*p、u*q、u*p*q 的和。
  // 差分点 (p,q) 有增量 u，表示行号大于 p、列号大于 q 的格都加 u。
  // 展开时先乘坐标再相减，按 2^64 计算，最终答案仍用有符号数。
  vector<array<u64, 4>> bit;
  // 列数大于 4 时让 w 为奇数，减少缓存冲突，只影响速度。
  RangeFenwick2D(int n, int m) : n(n), w(half(m) | (m > 4)), bit(half(n) * w) {}
  void add(int x1, int y1, int x2, int y2, int v)
  {
    // 矩形加拆成四个角的增量，两个角加 v，另两个角减 v。
    for (int x : {x1 - 1, x2})
      for (int y : {y1 - 1, y2})
      {
        u64 u = (x == x2) == (y == y2) ? (u64)v : -(u64)v;
        array<u64, 4> z{u, u * x, u * y, u * x * y};
        // 组号从 0 开始，i |= i + 1 走到下一个包含这一组的格子。
        for (int i = x / 2; i < half(n); i |= i + 1)
          for (int j = y / 2; j < w; j |= j + 1)
          {
            auto& t = bit[i * w + j];
            for (int k = 0; k < 4; ++k) t[k] += z[k];
          }
      }
  }
  int sum(int x, int y) const
  {
    // 先累加四种和。x 或 y 为奇数时会多读一行或一列，
    // 它们乘的系数是 0，没有影响。
    array<u64, 4> s{};
    for (int i = half(x); i > 0; i &= i - 1)
      for (int j = half(y); j > 0; j &= j - 1)
      {
        auto& t = bit[(i - 1) * w + j - 1];
        for (int k = 0; k < 4; ++k) s[k] += t[k];
      }
    // 把 (x-p)*(y-q)*u 展开成四项，再代入。
    return (s[0] * x - s[1]) * y - s[2] * x + s[3];
  }
  int sum(int x1, int y1, int x2, int y2) const
  {
    return (u64)sum(x2, y2) - sum(x1 - 1, y2) - sum(x2, y1 - 1) + sum(x1 - 1, y1 - 1);
  }
};
#endif
