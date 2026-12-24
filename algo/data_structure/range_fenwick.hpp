#ifndef ACM_DATA_STRUCTURE_RANGE_FENWICK
#define ACM_DATA_STRUCTURE_RANGE_FENWICK
struct RangeFenwick {
    int n;
    vector<array<u64, 2>> bit;
    explicit RangeFenwick(int n) : n(n), bit((n + 1) / 2) {}
    void add(int l, int r, int v) {
        assert(1 <= l && l <= r && r <= n);
        u64 w = v;
        for (int p : {l - 1, r}) {
            for (int i = p / 2; i < ssize(bit); i |= i + 1) {
                bit[i][0] += w;
                bit[i][1] += w * p;
            }
            w = -w;
        }
    }
    int sum(int x) const {
        // 两个差分点一组。奇数前缀多取的点恰好乘零。
        u64 s = 0;
        for (int i = (x + 1) / 2; i > 0; i &= i - 1)
            s += bit[i - 1][0] * x - bit[i - 1][1];
        return s;
    }
    int sum(int l, int r) const { return sum(r) - (u64)sum(l - 1); }
};
#endif
