#ifndef ACM_MATH_INVERSES
#define ACM_MATH_INVERSES
// p 是质数，0 ≤ n < p。每轮先偶后奇。
inline vector<int> inverses(int n, int p) {
    assert(0 <= n && n < p && p >= 2);
    vector<int> inv(n + 1);
    if (n) inv[1] = 1;
    int m = min(n, p / 2);
    for (int i = 2, q = 0, r = -1; i <= m; i++) {
        u64 x = inv[i / 2];
        inv[i] = (x + (x & 1) * p) >> 1;
        if (++i > m) break;
        // 相邻奇数相差 2。新余数非负时商不变。
        if ((r -= 2 * q) < 0) q = p / i, r = p % i;
        inv[i] = p - (p <= UINT32_MAX ? u64(q) * inv[r] % p : u128(q) * inv[r] % p);
    }
    for (int i = m + 1; i <= n; i++) inv[i] = p - inv[p - i];
    return inv;
}
#endif
