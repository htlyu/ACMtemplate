#ifndef ACM_STRING_WIDE_HASH
#define ACM_STRING_WIDE_HASH
struct WideHash {
    static constexpr int mod = 9000000000032007943LL;
    static constexpr u128 base = 1709;
    vector<int> h, power;
    explicit WideHash(string_view s) : h(s.size() + 1), power(h.size()) {
        power[0] = 1;
        for (int i = 0; i < ssize(s); ++i) {
            h[i + 1] = (h[i] * base + (unsigned char)s[i] + 1) % mod;
            power[i + 1] = power[i] * base % mod;
        }
    }
    int combine(int a, int b, int len) const { return ((u128)a * power[len] + b) % mod; }
    int get(int l, int r) const { return combine(mod - h[l], h[r], r - l); }
};
#endif
