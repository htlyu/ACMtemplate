#ifndef ACM_DATA_STRUCTURE_FENWICK_2D
#define ACM_DATA_STRUCTURE_FENWICK_2D
struct Fenwick2D {
    int n, m;
    vector<u64> bit;
    Fenwick2D(int n, int m) : n(n), m(m), bit(n * m) {}
    void add(int x, int y, int v) {
        assert(x > 0 && y > 0);
        for (int i = x - 1; i < n; i |= i + 1)
            for (int j = y - 1; j < m; j |= j + 1) bit[i * m + j] += v;
    }
    int sum(int a, int b, int c, int d) const {
        // 先清到最高不同位，再清另一端。剩余路径重合，正负抵消。
        auto walk = [](u64 l, u64 r, auto f) {
            u64 s = 0;
            while (r > l) s += f(r - 1), r &= r - 1;
            while (l > r) s -= f(l - 1), l &= l - 1;
            return s;
        };
        return walk(a - 1, c, [&](int i) {
            return walk(b - 1, d, [&](int j) { return bit[i * m + j]; });
        });
    }
    int sum(int x, int y) const { return sum(1, 1, x, y); }
};
#endif
