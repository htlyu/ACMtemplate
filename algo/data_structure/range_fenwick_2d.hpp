#ifndef ACM_DATA_STRUCTURE_RANGE_FENWICK_2D
#define ACM_DATA_STRUCTURE_RANGE_FENWICK_2D
struct RangeFenwick2D {
    int n, m, w;
    static int half(int x) { return (u64(x) + 1) / 2; }
    vector<array<u64, 4>> bit;
    // 宽矩阵用奇数跨度，减少按列访问时的缓存冲突。
    RangeFenwick2D(int n, int m) : n(n), m(m), w(half(m) | (m > 4)), bit(half(n) * w) {}
    void add(int a, int b, int c, int d, int v) {
        assert(1 <= a && a <= c && c <= n && 1 <= b && b <= d && d <= m);
        for (int x : {a - 1, c})
            for (int y : {b - 1, d}) {
                u64 u = (x == c) ^ (y == d) ? 0ULL - v : v;
                array<u64, 4> z{u, u * x, u * y, u * x * y};
                for (int i = x / 2; i < half(n); i |= i + 1)
                    for (int j = y / 2; j < w; j |= j + 1) {
                        auto& t = bit[i * w + j];
                        for (int k = 0; k < 4; ++k) t[k] += z[k];
                    }
            }
    }
    int sum(int x, int y) const {
        // 差分点按 2×2 分组。多取的行或列各有一个为零的因子。
        array<u64, 4> s{};
        for (int i = half(x); i > 0; i &= i - 1)
            for (int j = half(y); j > 0; j &= j - 1) {
                auto& t = bit[(i - 1) * w + j - 1];
                for (int k = 0; k < 4; ++k) s[k] += t[k];
            }
        return (s[0] * x - s[1]) * y - s[2] * x + s[3];
    }
    int sum(int a, int b, int c, int d) const {
        return (u64)sum(c, d) - sum(a - 1, d) - sum(c, b - 1) + sum(a - 1, b - 1);
    }
};
#endif
