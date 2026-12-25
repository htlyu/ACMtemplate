#ifndef ACM_DATA_STRUCTURE_SPARSE_TABLE_2D
#define ACM_DATA_STRUCTURE_SPARSE_TABLE_2D
// 二维稀疏表：矩阵不修改，O(1) 查询子矩形最大值。
struct SparseTable2D
{
  // 表里存的类型。数值小时改成 int32_t 或 int16_t，能省内存。
  using T = int;
  // st[i][j] 存所有高 2^i、宽 2^j 的矩形的最大值。
  // 左上角是第 x 行第 y 列的矩形，放在下标 x * W + y。
  // 20 层够行数、列数到 10⁶。
  vector<T> st[20][20];
  int W = 0;

  // 换题改这里：求最小值改成 min，求最大公约数改成 gcd。
  static T best(T x, T y) { return max(x, y); }

  SparseTable2D(const vector<vector<int>>& a)
  {
    int n = ssize(a) - 1;
    if (n < 1) return;
    int m = ssize(a[1]) - 1;
    W = m + 1;
    // 1×1 的矩形就是原矩阵。
    st[0][0].resize((n + 1) * W);
    for (int x = 1; x <= n; ++x) copy(a[x].begin(), a[x].end(), st[0][0].begin() + x * W);
    for (int i = 0; (1 << i) <= n; ++i)
      for (int j = 0; (1 << j) <= m; ++j)
      {
        if (!i && !j) continue;
        int h = 1 << i, w = 1 << j;
        // 宽大于 1 就由左右两半拼成，否则由上下两半拼成。
        // p 是半块所在的表，d 是两半在 p 中的下标差。
        auto& p = j ? st[i][j - 1] : st[i - 1][0];
        int d = j ? w / 2 : h / 2 * W;
        auto& t = st[i][j];
        t.resize((n - h + 2) * W);
        for (int x = 1; x + h - 1 <= n; ++x)
          for (int k = x * W + 1; k <= x * W + m - w + 1; ++k)
            t[k] = best(p[k], p[k + d]);
      }
  }

  int query(int x1, int y1, int x2, int y2) const
  {
    // 两个方向上各取放得下的最大的 2 的幂。
    int i = bit_width((u64)(x2 - x1 + 1)) - 1;
    int j = bit_width((u64)(y2 - y1 + 1)) - 1;
    auto& t = st[i][j];
    // 四个角各放一块，x2、y2 改成靠下、靠右那块的起点。
    x2 -= (1 << i) - 1;
    y2 -= (1 << j) - 1;
    return best(best(t[x1 * W + y1], t[x1 * W + y2]),
                best(t[x2 * W + y1], t[x2 * W + y2]));
  }
};
#endif
