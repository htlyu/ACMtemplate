#ifndef ACM_DP_SUBMASK
#define ACM_DP_SUBMASK
// 从大到小枚举 mask 的所有子集，最后一个是空集 0。
// 减一后再和 mask 取与，得到下一个更小的子集。
inline void for_each_submask(u64 mask, auto visit)
{
  for (u64 s = mask;; s = (s - 1) & mask)
  {
    visit(s);
    // 必须先访问 0 再停。0 减一会绕回最大值，又从头开始。
    if (!s) break;
  }
}
#endif
