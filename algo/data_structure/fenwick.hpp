#ifndef ACM_DATA_STRUCTURE_FENWICK
#define ACM_DATA_STRUCTURE_FENWICK
// 树状数组：单点加，求前缀和或区间和。
struct Fenwick
{
  int n;
  // bit[i] 存以 i 结尾的一段的和，段长是 i 最低位的 1。
  vector<int> bit;
  explicit Fenwick(int n) : n(n), bit(n + 1) {}

  // 用 a[1..n] 线性建树。按下标递增，把每格的整段和交给父格。
  explicit Fenwick(vector<int> a) : n(max<int>(0, ssize(a) - 1)), bit(move(a))
  {
    for (int i = 1; i <= n; ++i)
      if (int j = i + (i & -i); j <= n) bit[j] += bit[i];
  }

  void add(int i, int v)
  {
    // i & -i 取出最低位的 1，加上它就到下一个包含 i 的格子。
    for (; i <= n; i += i & -i) bit[i] += v;
  }
  int sum(int i) const
  {
    int s = 0;
    // 去掉最低位的 1，就跳到前面相邻的一段。
    for (; i > 0; i &= i - 1) s += bit[i];
    return s;
  }
  int sum(int l, int r) const { return sum(r) - sum(l - 1); }
  // 找首个前缀和达到 k 的位置，要求各项非负，无解返回 n+1。
  int lower_bound(int k) const
  {
    int p = 0;
    // 步长 d 从大到小，跳过去仍不够 k 就跳，并扣掉这段的和。
    for (int d = bit_floor((u64)n); d; d >>= 1)
      if (p + d <= n && bit[p + d] < k)
      {
        p += d;
        k -= bit[p];
      }
    return p + 1;
  }
};
#endif
