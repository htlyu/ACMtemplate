#ifndef ACM_LINEAR_ALGEBRA_MATRIX
#define ACM_LINEAR_ALGEBRA_MATRIX
struct Matrix {
    int rows, cols, mod;
    vector<vector<int>> a;
    Matrix(int n, int m, int p) : rows(n), cols(m), mod(p), a(n + 1, vector<int>(m + 1)) {
        assert(p > 0);
    }
    auto& operator[](int i) { return a[i]; }
    auto& operator[](int i) const { return a[i]; }
    Matrix operator*(const Matrix& b) const {
        assert(cols == b.rows && mod == b.mod);
        Matrix c(rows, b.cols, mod);
        // 低 64 位和带符号高半分别累加，内积结束再进位。
        vector<array<i128, 2>> s(b.cols + 1);
        for (int i = 1; i <= rows; ++i) {
            ranges::fill(s, array<i128, 2>{});
            for (int k = 1; k <= cols; ++k)
                if (a[i][k])
                    for (int j = 1; j <= b.cols; ++j) {
                        i128 z = i128(a[i][k]) * b[k][j];
                        s[j][0] += u64(z);
                        s[j][1] += z >> 64;
                    }
            for (int j = 1; j <= b.cols; ++j) {
                auto [lo, hi] = s[j];
                if (!lo && !hi) continue;
                i128 x = ((hi + (lo >> 64)) % mod * (i128(1) << 64) + u64(lo)) % mod;
                c[i][j] = x < 0 ? x + mod : x;
            }
        }
        return c;
    }
    Matrix pow(u64 k) const {
        assert(rows == cols);
        Matrix c(rows, rows, mod), b = *this;
        for (int i = 1; i <= rows; ++i) c[i][i] = 1 % mod;
        while (k) {
            if (k & 1) c = c * b;
            if (k >>= 1) b = b * b;
        }
        return c;
    }
};
#endif
