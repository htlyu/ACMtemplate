#ifndef ACM_MISC_DYNAMIC_BITSET
#define ACM_MISC_DYNAMIC_BITSET
struct DynamicBitset {
    using B = DynamicBitset;
    int n;
    vector<u64> w;
    explicit DynamicBitset(int n = 0, bool value = false) : n(n) {
        if (n < 0) throw invalid_argument("negative bitset size");
        w.assign((u64(n) + 63) / 64, value ? ~0ULL : 0);
        trim();
    }
    B& trim() {
        if (n % 64) w.back() &= (1ULL << (n % 64)) - 1;
        return *this;
    }
    int size() const { return n; }
    bool test(int i) const {
        if (u64(i) >= u64(n)) throw out_of_range("bit index");
        return w[i / 64] >> (i % 64) & 1;
    }
    bool operator[](int i) const { return test(i); }
    B& set(int i, bool value = true) {
        w[i / 64] ^= u64(test(i) != value) << (i % 64);
        return *this;
    }
    B& flip(int i) { return set(i, !test(i)); }
    B& reset(int i) { return set(i, false); }
    B& reset() {
        ranges::fill(w, 0);
        return *this;
    }
    B& set() {
        ranges::fill(w, ~0ULL);
        return trim();
    }
    B& flip() {
        for (auto& x : w) x = ~x;
        return trim();
    }
    // [i,i+64) 的最低位是 i，越界按零。
    u64 window(int i) const {
        if (i >= n || i <= -64) return 0;
        int j = i >> 6;
        u128 x = j < 0 ? 0 : w[j];
        if (j + 1 < ssize(w)) x |= u128(w[j + 1]) << 64;
        return x >> (i & 63);
    }
    B& operator<<=(int k) {
        if (k >= n || k <= -n) return reset();
        int d = abs(k) / 64, r = abs(k) % 64, m = ssize(w) - d;
        if (!r) {
            if (k > 0)
                shift_right(w.begin(), w.end(), d);
            else
                shift_left(w.begin(), w.end(), d);
        } else if (k > 0) {
            for (int i = m; i--;) w[i + d] = w[i] << r | (i ? w[i - 1] >> (64 - r) : 0);
        } else {
            for (int i = 0; i < m; i++)
                w[i] = w[i + d] >> r | (i + 1 < m ? w[i + d + 1] << (64 - r) : 0);
        }
        fill_n(w.begin() + (k > 0 ? 0 : m), d, 0);
        return trim();
    }
    // 经无符号数取反，最小负数也会先在超宽分支清零。
    B& operator>>=(int k) { return *this <<= -u64(k); }
    B& combine(const B& b, auto op) {
        if (n != b.n) throw invalid_argument("bitset size mismatch");
        for (int i = 0; i < ssize(w); ++i) w[i] = op(w[i], b.w[i]);
        return *this;
    }
    B& operator&=(const B& b) { return combine(b, bit_and<>()); }
    B& operator|=(const B& b) { return combine(b, bit_or<>()); }
    B& operator^=(const B& b) { return combine(b, bit_xor<>()); }
    friend auto operator&(B a, const B& b) { return move(a &= b); }
    friend auto operator|(B a, const B& b) { return move(a |= b); }
    friend auto operator^(B a, const B& b) { return move(a ^= b); }
    friend auto operator<<(B a, int k) { return move(a <<= k); }
    friend auto operator>>(B a, int k) { return move(a >>= k); }
    friend auto operator~(B a) { return move(a.flip()); }
    bool operator==(const B&) const = default;
    bool any() const { return ranges::any_of(w, identity{}); }
    bool none() const { return !any(); }
    int count() const {
        int cnt = 0;
        // 每两位、四位、八位并计，乘重复字节 01 横向求和。
        constexpr u64 z = ~0ULL;
        for (u64 x : w) {
            x -= (x >> 1) & (z / 3);
            x = (x & (z / 5)) + ((x >> 2) & (z / 5));
            cnt += ((x + (x >> 4)) & (z / 17)) * (z / 255) >> 56;
        }
        return cnt;
    }
    int find_next(int i) const {
        if (i >= n - 1) return n;
        i = max(i + 1, 0LL);
        u64 m = ~0ULL << (i % 64);
        for (int j = i / 64; j < ssize(w); ++j, m = ~0ULL)
            if (u64 x = w[j] & m) return j * 64 + countr_zero(x);
        return n;
    }
    int find_first() const { return find_next(-1); }
};
#endif
