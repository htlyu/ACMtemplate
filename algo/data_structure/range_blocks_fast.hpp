#ifndef ACM_DATA_STRUCTURE_RANGE_BLOCKS_FAST
#define ACM_DATA_STRUCTURE_RANGE_BLOCKS_FAST
namespace fast
{
// 分块：区间加一个数，数区间内有几个数严格小于 x。
struct RangeBlocks
{
  // n 是项数，b 是块长，约为根号 n。
  int n, b;
  // 真实值是 a[i] 加所在块的 tag。
  vector<int> a, tag;
  // id 在每块内按值从小到大存下标，t 是临时队列。
  vector<int> id, t;
  RangeBlocks(const vector<int>& v)
      : n(ssize(v) - 1), b(sqrt(v.size()) + 1), a(v), tag(n / b + 1), id(n + 1), t(b)
  {
    iota(id.begin(), id.end(), 0LL);
    for (int i = 1; i <= n; i += b)
      sort(id.begin() + i, id.begin() + min(n + 1, i + b),
           [&](int x, int y) { return a[x] < a[y]; });
  }
  // 第 l 到 r 项都加上 x。[i, j) 是第 k 块的下标范围。
  void add(int l, int r, int x)
  {
    for (int i = (l - 1) / b * b + 1, k = i / b; i <= r; i += b, ++k)
    {
      int j = min(n + 1, i + b);
      // 整块都被选中，只改标记，块内大小顺序不变。
      if (l <= i && j <= r + 1)
      {
        tag[k] += x;
        continue;
      }
      // 下面是散块（只选中一部分）。x 为负时，先给整块减，
      // 再给没选中的加回来，这样总是只有一组数变大。
      if (x < 0) tag[k] += x;
      // 变大的数依次进队列，它们加的一样多，仍然从小到大。
      // 遇到不变的数，先写出队列里比它小的，再写它。
      // 已写出的个数不超过已读的个数，所以可以直接写回 id。
      int p = 0, q = 0, u = i;
      for (int h = i; h < j; ++h)
      {
        int z = id[h];
        if ((l <= z && z <= r) == (x >= 0))
        {
          a[z] += abs(x);
          t[q++] = z;
        }
        else
        {
          while (p < q && a[t[p]] < a[z]) id[u++] = t[p++];
          id[u++] = z;
        }
      }
      while (p < q) id[u++] = t[p++];
    }
  }
  // 数第 l 到 r 项里严格小于 x 的个数。
  int count_less(int l, int r, int x) const
  {
    int ans = 0;
    for (int i = (l - 1) / b * b + 1, k = i / b; i <= r; i += b, ++k)
    {
      int j = min(n + 1, i + b);
      // 不加标记，改成把阈值减去标记。
      int y = x - tag[k];
      if (l <= i && j <= r + 1)
      {
        // 先看块内最小和最大值，都不能定论时才二分。
        if (a[id[i]] >= y) continue;
        if (a[id[j - 1]] < y) ans += j - i;
        else
          ans += partition_point(id.begin() + i, id.begin() + j,
                                 [&](int z) { return a[z] < y; }) -
                 (id.begin() + i);
      }
      else
        for (int h = max(l, i); h < min(j, r + 1); ++h) ans += a[h] < y;
    }
    return ans;
  }
};
} // namespace fast
#endif
