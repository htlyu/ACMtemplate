#ifndef ACM_DATA_STRUCTURE_RANGE_FENWICK
#define ACM_DATA_STRUCTURE_RANGE_FENWICK
// 树状数组：区间每项加 v，求区间和。
struct RangeFenwick
{
  int n;
  // 差分点 p 上有增量 w，表示第 p+1 项起每项加 w。
  // 每格管一段差分点，[0] 存 w 的和，[1] 存 w*p 的和。
  // 中间量只参与加减乘，按 2^64 取低位，避免坐标乘积先溢出。
  vector<array<u64, 2>> bit;
  explicit RangeFenwick(int n) : n(n), bit((n + 1) / 2) {}
  // a[0] 占位。先装每个差分，后从小到大把整格并给父格。
  explicit RangeFenwick(const vector<int>& a) : RangeFenwick(max<int>(0, ssize(a) - 1))
  {
    for (int i = 0; i < n; ++i)
    {
      u64 v = (u64)a[i + 1] - (i ? a[i] : 0);
      bit[i / 2][0] += v;
      bit[i / 2][1] += v * i;
    }
    for (int i = 0; i < ssize(bit); ++i)
      if (int j = i | (i + 1); j < ssize(bit))
        for (int k : {0, 1}) bit[j][k] += bit[i][k];
  }
  void add(int l, int r, int v)
  {
    u64 w = v;
    // 从第 l 项起加 v，再从第 r+1 项起减掉 v。
    for (int p : {l - 1, r})
    {
      // 点 0 和 1 合用第 0 格，点 2 和 3 合用第 1 格，依此类推。
      // 格子从 0 编号，i |= i + 1 跳到下一个包含它的格子。
      for (int i = p / 2; i < ssize(bit); i |= i + 1)
      {
        bit[i][0] += w;
        bit[i][1] += w * p;
      }
      w = -w;
    }
  }
  int sum(int x) const
  {
    // 点 p 让前 x 项的和增加 (x-p)*w，拆成 x*w - p*w。
    // x 为奇数时会多读到 p=x 的点，它乘的是 0，没有影响。
    u64 s = 0;
    for (int i = (x + 1) / 2; i > 0; i &= i - 1) s += bit[i - 1][0] * x - bit[i - 1][1];
    return s;
  }
  int sum(int l, int r) const { return (u64)sum(r) - sum(l - 1); }

  // 当前每项非负时，求前缀和首次达到 k 的下标。无解返回 n+1。
  int lower_bound(int k) const
  {
    int p = 0;
    u64 a = 0, b = 0;
    // 每格两个差分，先只在偶数位置跳。a、b 是已经收下的两个和。
    for (int d = bit_floor((u64)n / 2); d; d >>= 1)
      if (int q = p + d; q <= n / 2)
      {
        auto [x, y] = bit[q - 1];
        if ((int)((a + x) * (2 * q) - b - y) < k) p = q, a += x, b += y;
      }
    // 只剩下一对位置，检查其中的奇数位即可。
    int x = 2 * p + 1;
    return x + (x <= n && sum(x) < k);
  }
};
#endif
