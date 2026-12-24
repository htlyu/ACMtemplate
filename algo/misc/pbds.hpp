#pragma push_macro("int")
#undef int
#include <ext/pb_ds/assoc_container.hpp>
#pragma pop_macro("int")

#ifndef ACM_MISC_PBDS
#define ACM_MISC_PBDS
// 每个表各取一次扰动，乘积的高位先参与寻址。
struct SaltedHash {
    u64 salt = chrono::steady_clock::now().time_since_epoch().count();
    size_t operator()(u64 x) const {
        return __builtin_bswap64(x * ((salt * 0x9e3779b97f4a7c15ULL) | 1));
    }
};
using PbdsMap = __gnu_pbds::cc_hash_table<int, int, SaltedHash>;
#endif
