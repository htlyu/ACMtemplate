#ifndef ACM_LINEAR_ALGEBRA_RANGE_XOR_FAST
#define ACM_LINEAR_ALGEBRA_RANGE_XOR_FAST
namespace fast
{
// 一次读入所有询问，求每个区间里选若干个数的最大异或值。
inline vector<u64> range_xor_max(const vector<u64>& a,
                                 const vector<pair<int, int>>& queries)
{
  // head[r] 是右端为 r 的一条询问的编号加一，0 表示没有。
  // left 先存每四个右端点里最小的左端点。
  vector<int> head(a.size()), left(a.size() / 4 + 1, ssize(a));
  vector<u64> ans(queries.size());
  for (int i = 0; i < ssize(queries); ++i)
  {
    auto [l, r] = queries[i];
    // 同一右端的询问串成链，ans[i] 暂时存链上的下一条。
    ans[i] = head[r];
    head[r] = i + 1;
    left[r / 4] = min(left[r / 4], l);
  }
  // 从后往前取最小值，得到这一组及以后所有询问的最小左端点。
  for (int g = ssize(left) - 1; g > 0; --g) left[g - 1] = min(left[g - 1], left[g]);
  // row[b] 存最高位是 b 的一个值，以及拼出它用到的最早下标。
  // all 是前 r 个数按位或。first 若非 0，表示从 first 到 r
  // 的数能异或出 all。
  array<pair<u64, int>, 64> row{};
  int first = 0;
  u64 all = 0;
  for (int r = 1; r < ssize(a); ++r)
  {
    // 出现新的二进制位，all 变大，以前的 first 就不能用了。
    if ((a[r] | all) != all) first = 0;
    all |= a[r];
    pair z{a[r], r};
    // 插入 a[r]。下标早于这个最小左端点的值再也用不到，丢掉。
    while (z.first && z.second >= left[r / 4])
    {
      auto& y = row[bit_width(z.first) - 1];
      // 下标更靠右的留在这一行，较旧的异或后继续往低位放。
      if (y.second < z.second) swap(y, z);
      z.first ^= y.first;
    }
    for (int i = head[r]; i;)
    {
      // 先取出下一条的编号，ans[j] 才能改存真正的答案。
      int j = i - 1, l = queries[j].first;
      i = ans[j];
      u64 x = all;
      // l 不超过 first 时答案就是 all。否则从高位到低位，
      // 只用下标不小于 l 的行，异或后变大就异或。
      if (l > first)
      {
        x = 0;
        for (auto [y, t] : views::reverse(row))
          if (t >= l) x = max(x, x ^ y);
        if (x == all) first = l;
      }
      ans[j] = x;
    }
  }
  return ans;
}
} // namespace fast
#endif
