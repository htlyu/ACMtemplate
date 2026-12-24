#ifndef ACM_DATA_STRUCTURE_VISIBLE_SLOPES
#define ACM_DATA_STRUCTURE_VISIBLE_SLOPES
struct VisibleSlopes {
    struct Node {
        int x, c;
    };
    int n;
    vector<int> h;
    vector<Node> t;
    explicit VisibleSlopes(int size)
        : n(bit_ceil((u64)size)), h(n + 2), t(n, {n + 1, 0}) {}
    Node get(int p) const {
        if (p < n) return t[p];
        int x = p - n + 1;
        return {x, h[x] > 0};
    }
    int visible() const { return get(1).c; }
    bool higher(int x, int y) const { return (i128)h[x] * y > (i128)h[y] * x; }
    void set(int x, int y) {
        assert(y >= 0);
        int bound = max(y, exchange(h[x], y));
        for (int p = x + n - 1, w = 1; p > 1; w *= 2) {
            auto [a, c] = get(p & ~1);
            if ((p & 1) && (i128)bound * a <= (i128)h[a] * x) break;
            int i = p | 1;
            auto [b, d] = get(i);
            p /= 2;
            t[p] = {a, c};
            if (!higher(b, a)) continue;
            if (!c || higher(i * w - n + 1, a))
                c += d;
            else {
                ++c;
                while (i < n && t[i].c > 1) {
                    auto u = get(i * 2);
                    if (higher(u.x, a))
                        c += t[i].c - u.c, i *= 2;
                    else
                        i = i * 2 + 1;
                }
            }
            t[p] = {b, c};
        }
    }
};
#endif
