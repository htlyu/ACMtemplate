#pragma push_macro("int")
#undef int
#include <ext/pb_ds/assoc_container.hpp>
#pragma pop_macro("int")

#ifndef ACM_MISC_PBDS
#define ACM_MISC_PBDS
// 决定键放进哪个桶。用取自时间的 salt 打乱，别人难以造数据卡它。
struct SaltedHash
{
  u64 salt = chrono::steady_clock::now().time_since_epoch().count();
  size_t operator()(u64 x) const
  {
    // 乘奇数打乱键，再倒转 8 个字节，因为选桶看低位，而高位更乱。
    return __builtin_bswap64(x * ((salt * 0x9e3779b97f4a7c15ULL) | 1));
  }
};
// 键和值都是整数的哈希表，用法接近 unordered_map。
using PbdsMap = __gnu_pbds::cc_hash_table<int, int, SaltedHash>;
#endif
