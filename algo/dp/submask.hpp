#ifndef ACM_DP_SUBMASK
#define ACM_DP_SUBMASK
inline void for_each_submask(u64 mask, auto visit) {
    for (u64 s = mask;; s = (s - 1) & mask) {
        visit(s);
        if (!s) break;
    }
}
#endif
