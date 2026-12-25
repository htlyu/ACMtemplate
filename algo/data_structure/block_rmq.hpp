#ifndef ACM_DATA_STRUCTURE_BLOCK_RMQ
#define ACM_DATA_STRUCTURE_BLOCK_RMQ
// 省内存的区间最小值查询，数组不能修改。
struct BlockRmq
{
  vector<int> a;
  // mask[r] 的第 j 位为 1，表示右端点是 r 时，
  // 位置 r-j 还可能是答案。
  // 必须用无符号 32 位，左移时太旧的位置才会自动被挤掉。
  vector<uint32_t> mask;
  // st[k][x] 是从第 x 块起、连续 2^k 块的最小值，块从 0 数。
  vector<vector<int>> st;

  BlockRmq(vector<int> v) : a(move(v)), mask(a.size()), st(1)
  {
    uint32_t s = 0;
    for (int i = 1; i < ssize(a); ++i)
    {
      // i 前进一格，旧位置都左移一位，超出 32 位的被挤掉。
      s <<= 1;
      // 最低位的 1 是最近留下的位置。它不比 a[i] 小，就扔掉。
      while (s && a[i - countr_zero(s)] >= a[i]) s &= s - 1;
      s |= 1;
      mask[i] = s;
      // 凑满 32 个数，记下这一块的最小值。
      if (i % 32 == 0) st[0].push_back(inside(i - 31, i));
    }
    // 对各块的最小值建稀疏表。
    int n = st[0].size();
    for (int d = 1, k = 1; 2 * d <= n; d *= 2, ++k)
    {
      auto& t = st.emplace_back(n - 2 * d + 1);
      auto& p = st[k - 1];
      for (int i = 0; i < ssize(t); ++i) t[i] = min(p[i], p[i + d]);
    }
  }

  // 长度不超过 32 的区间：左移挤掉 l 之前的位置，
  // 剩下的最高位就是最早留下的位置，那里的数最小。
  int inside(int l, int r) const { return a[l + countl_zero(mask[r] << (31 - r + l))]; }
  int query(int l, int r) const
  {
    if (r - l < 32) return inside(l, r);
    // 两端各查 32 个，中间剩下的完整块是第 x 到 y-1 块。
    int x = (l - 1) / 32 + 1, y = (r - 1) / 32;
    int ans = min(inside(l, l + 31), inside(r - 31, r));
    if (x >= y) return ans;
    int k = bit_width((u64)(y - x)) - 1;
    return min({ans, st[k][x], st[k][y - (1LL << k)]});
  }
};
#endif
