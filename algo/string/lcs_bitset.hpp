#ifndef ACM_STRING_LCS_BITSET
#define ACM_STRING_LCS_BITSET
// 最长公共子序列的长度。a、b 是字符串或整数数组，元素在 [0,k) 内。
int lcs_bitset(const auto& a, const auto& b, int k = 128)
{
  int n = a.size(), ans = 0;
  // 把 a 每 512 个切成一段，每段用 8 个 u64 表示。
  // pos[c] 按位记录 c 在这一段的哪些位置。
  vector<array<u64, 8>> pos(k);
  // carry[j]：处理 b[j] 时，上一段的加法往这一段进的位。
  vector<char> carry(b.size());
  for (int l = 0; l < n; l += 512)
  {
    int r = min(n, l + 512);
    for (int i = l; i < r; ++i) pos[a[i]][(i - l) / 64] |= 1ULL << (i % 64);
    // 第 i 位为 0 表示答案在位置 i 处增加 1。开始时没有增加。
    array<u64, 8> v;
    v.fill(~0ULL);
    for (int j = 0; j < ssize(b); ++j)
    {
      auto& p = pos[b[j]];
      u64 c = carry[j];
      for (int x = 0; x < 8; ++x)
      {
        // 加法让每一组里最低的匹配位变 0，原来的 0 变 1。
        u64 u = v[x] & p[x], t = v[x] + u, s = t + c;
        // 加完反而变小，就是最高位进了位，留给下一个 u64。
        c = (t < u) | (s < t);
        // 其余的 1 被加法弄乱了，用或运算补回来。
        v[x] = s | (v[x] ^ u);
      }
      carry[j] = c;
    }
    for (u64 x : v) ans += popcount(~x);
    for (int i = l; i < r; ++i) pos[a[i]] = {};
  }
  return ans;
}
#endif
