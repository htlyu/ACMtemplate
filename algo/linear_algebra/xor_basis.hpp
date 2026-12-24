#ifndef ACM_LINEAR_ALGEBRA_XOR_BASIS
#define ACM_LINEAR_ALGEBRA_XOR_BASIS
struct XorBasis {
    array<u64, 64> row{};
    int rank = 0;
    bool dependent = false;
    u64 reduce(u64 x) const {
        if (rank == 64) return 0;
        for (int i = 0; i < rank; ++i) x = min(x, x ^ row[i]);
        return x;
    }
    bool insert(u64 x) {
        x = reduce(x);
        if (!x) {
            dependent = true;
            return false;
        }
        // 主元从低到高，每个主元位只在自己那行是 1。
        int i = rank++;
        while (i && row[i - 1] > x) {
            u64 y = row[--i];
            row[i + 1] = min(y, y ^ x);
        }
        row[i] = x;
        return true;
    }
    bool contains(u64 x) const { return !reduce(x); }
    u64 max_xor(u64 seed = 0) const { return ~reduce(~seed); }
    optional<u64> min_xor() const { return kth(1); }
    optional<u64> kth(u128 k, bool allow_empty = false) const {
        if (!k) return nullopt;
        k -= allow_empty || dependent;
        if (k >> rank) return nullopt;
        if (rank == 64) return u64(k);
        u64 x = 0;
        for (u64 z = k; z; z &= z - 1) x ^= row[countr_zero(z)];
        return x;
    }
};
#endif
