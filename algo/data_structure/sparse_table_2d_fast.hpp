#ifndef ACM_DATA_STRUCTURE_SPARSE_TABLE_2D_FAST
#define ACM_DATA_STRUCTURE_SPARSE_TABLE_2D_FAST
namespace fast
{
// 二维稀疏表：矩阵不修改，O(1) 查询子矩形最大值。
struct SparseTable2D
{
  // 表里存的类型。数值小时改成 int32_t 或 int16_t，能省内存。
  using T = int;
  // m 是列数。st[i][j] 存所有高 4^i、宽 4^j 的矩形的最大值，
  // 按左上角逐行排成一维，行列从 0 数。
  int m = 0;
  vector<vector<vector<T>>> st;

  SparseTable2D(const vector<vector<int>>& a)
  {
    int n = ssize(a) - 1;
    if (n < 1) return;
    m = ssize(a[1]) - 1;
    for (int h = 1, i = 0; h <= n; h *= 4, ++i)
    {
      auto& row = st.emplace_back();
      for (int w = 1, j = 0; w <= m; w *= 4, ++j)
      {
        // r 行 c 列，是左上角能放的位置数。
        int r = n - h + 1, c = m - w + 1;
        auto& t = row.emplace_back(r * c);
        // 1×1 的矩形就是原矩阵。
        if (!i && !j)
        {
          for (int x = 0; x < n; ++x) copy_n(a[x + 1].begin() + 1, m, t.begin() + x * m);
          continue;
        }
        // 宽大于 1 就横着拼四块，否则竖着拼四块。
        // d 是相邻两块在 p 中的距离，stride 是 p 每行的长度。
        auto& p = j ? row[j - 1] : st[i - 1][0];
        int d = j ? w / 4 : m * h / 4, stride = j ? m - w / 4 + 1 : m;
        for (int x = 0; x < r; ++x)
          for (int y = 0; y < c; ++y)
          {
            int k = x * stride + y;
            t[x * c + y] = max({p[k], p[k + d], p[k + 2 * d], p[k + 3 * d]});
          }
      }
    }
  }

  int query(int x1, int y1, int x2, int y2) const
  {
    // h 和 w 是两个方向上放得下的最大段长。
    int i = (bit_width((u64)(x2 - x1 + 1)) - 1) / 2, h = 1LL << (2 * i);
    int j = (bit_width((u64)(y2 - y1 + 1)) - 1) / 2, w = 1LL << (2 * j);
    // a、b 是首尾两段的起始行，l、r 是起始列，都从 0 数。
    int a = x1 - 1, b = x2 - h, l = y1 - 1, r = y2 - w;
    // 起始行固定为 x，横着取两段，盖不满再补中间两段。
    auto row = [&](int x)
    {
      auto p = st[i][j].data() + x * (m - w + 1);
      T ans = max(p[l], p[r]);
      return r - l <= w ? ans : max({ans, p[l + w], p[r - w]});
    };
    // 竖着也一样，先取首尾，盖不满再补中间。
    T ans = max(row(a), row(b));
    return b - a <= h ? ans : max({ans, row(a + h), row(b - h)});
  }
};
} // namespace fast
#endif
