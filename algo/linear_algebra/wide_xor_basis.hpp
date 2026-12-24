#ifndef ACM_LINEAR_ALGEBRA_WIDE_XOR_BASIS
#define ACM_LINEAR_ALGEBRA_WIDE_XOR_BASIS
struct WideXorBasis {
    int bits, words, rank = 0;
    vector<vector<u64>> row;
    explicit WideXorBasis(int bits) : bits(bits), words(bits / 64 + (bits % 64 != 0)) {
        if (bits < 0) throw invalid_argument("basis width");
    }
    // 新行所有旧主元位都为零，按插入序贪心即可。
    void reduce(vector<u64>& x) const {
        for (auto& y : row) {
            int i = ssize(y) - 1;
            if ((x[i] ^ y[i]) < x[i])
                for (int k = 0; k <= i; ++k) x[k] ^= y[k];
        }
    }
    bool insert(vector<u64> x) {
        if (ssize(x) != words) throw invalid_argument("basis width");
        if (rank == bits) return false;
        if (bits % 64) x.back() &= (1ULL << (bits % 64)) - 1;
        reduce(x);
        while (!x.empty() && !x.back()) x.pop_back();
        if (x.empty()) return false;
        row.emplace_back(x.begin(), x.end());
        ++rank;
        return true;
    }
    vector<u64> max_xor() const {
        vector<u64> x(words, ~0ULL);
        reduce(x);
        for (auto& w : x) w = ~w;
        return x;
    }
};
#endif
