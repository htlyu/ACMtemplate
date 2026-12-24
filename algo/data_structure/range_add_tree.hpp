#ifndef ACM_DATA_STRUCTURE_RANGE_ADD_TREE
#define ACM_DATA_STRUCTURE_RANGE_ADD_TREE
struct RangeAddTree {
    struct Node {
        u128 loss;
        u64 g[2];
    };
    int n;
    i128 mx = 0;
    // 每个切分点 m 只出现一次，恰好对应一个内点。
    vector<Node> tr;
    explicit RangeAddTree(const vector<int>& a) : n(max<int>(0, ssize(a) - 1)), tr(n) {
        i128 sum = 0;
        auto build = [&](auto&& f, int l, int r) -> int {
            if (l == r) return sum += a[l], a[l];
            auto before = sum;
            int m = (l + r) >> 1, x = f(f, l, m), y = f(f, m + 1, r), z = max(x, y);
            tr[m] = {u128(z) * (r - l + 1) - (sum - before), u64(z) - x, u64(z) - y};
            return z;
        };
        if (n) mx = build(build, 1, n);
    }
    // loss=区间长乘区间最大值减去区间和。整段加无需改写节点。
    template <bool point = false> void add(int a, int b, int d) {
        if (a > b) return;
        u128 v = d;
        auto go = [&](auto&& f, int l, int r, i128 z) -> i128 {
            if (a <= l && r <= b) {
                // 点赋值在叶子取到旧值后转成差，回溯时仍是加法。
                if (point) v -= z;
                return z + v;
            }
            int m = (l + r) >> 1;
            auto& u = tr[m];
            i128 x = z - u.g[0], y = z - u.g[1];
            if (a <= m) x = f(f, l, m, x);
            if (m < b) y = f(f, m + 1, r, y);
            i128 h = max(x, y);
            u.loss +=
                (u128(h) - z) * (r - l + 1) - v * (point ? 1 : min(r, b) - max(l, a) + 1);
            u.g[0] = h - x;
            u.g[1] = h - y;
            return h;
        };
        mx = go(go, 1, n, mx);
    }
    void set(int i, int v) { add<true>(i, i, v); }
    int walk(int a, int b, auto accept) const {
        if (a > b) return a - 1;
        auto go = [&](auto&& f, int l, int r, i128 z) -> bool {
            while (l < r) {
                int m = (l + r) >> 1;
                auto& u = tr[m];
                if (a <= l && r <= b && accept(u128(z) * (r - l + 1) - u.loss, z))
                    return true;
                if (b <= m)
                    r = m, z -= u.g[0];
                else {
                    if (a <= m && !f(f, l, m, z - u.g[0])) return false;
                    l = m + 1;
                    z -= u.g[1];
                }
            }
            return accept(z, z) || (b = l - 1, false);
        };
        go(go, 1, n, mx);
        return b;
    }
    i128 sum(int l, int r) const {
        u128 s = 0;
        walk(l, r, [&](i128 x, i128) { return s += x, true; });
        return s;
    }
    int maximum(int l, int r) const {
        i128 z = LLONG_MIN;
        walk(l, r, [&](i128, i128 x) { return z = max(z, x), true; });
        return z;
    }
    int max_right(int l, int r, i128 limit) const {
        if (limit < 0) return l - 1;
        return walk(l, r, [&](i128 x, i128) { return x <= limit && (limit -= x, true); });
    }
};
#endif
