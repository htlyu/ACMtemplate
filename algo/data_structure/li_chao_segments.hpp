#ifndef ACM_DATA_STRUCTURE_LI_CHAO
#define ACM_DATA_STRUCTURE_LI_CHAO
struct RealLine {
    long double k, b;
    long double operator()(int x) const { return k * x + b; }
};
template <class Line = RealLine> struct LiChao {
    struct Node {
        int a, b, id;
    };
    vector<Node> tr{{}};
    vector<Line> f;
    vector<array<int, 2>> range;
    auto bounds(int i) const { return i < ssize(range) ? range[i] : array{lo, hi}; }
    int lo, hi, root = 0;
    bool minimum;
    LiChao(int l, int r, bool minimum = false) : lo(l), hi(r), minimum(minimum) {}
    auto value(int i, int x) const { return f[i - 1](x); }
    bool better(int i, int j, int x) const {
        if (!i || !j) return i > j;
        auto a = value(i, x), b = value(j, x);
        // 同值取小编号。i 编号小时，只问对方能否严格胜出。
        bool tie = i < j;
        return (tie == minimum ? b < a : a < b) != tie;
    }
    int add(Line z) { return add(z, lo, hi); }
    int add(Line z, int l, int r) {
        assert(lo <= l && l <= r && r <= hi);
        f.push_back(z);
        if (l > lo || r < hi) {
            range.resize(f.size(), {lo, hi});
            range.push_back({l, r});
        }
        root = insert(root, lo, hi, f.size());
        return f.size();
    }
    int insert(int p, int l, int r, int i) {
        if (!p) return -i;
        int m = midpoint(l, r);
        if (p < 0) {
            auto [x, y] = bounds(-p);
            tr.push_back(x <= l && r <= y ? Node{0, 0, -p}
                                          : Node{x <= m ? p : 0, y > m ? p : 0, 0});
            p = tr.size() - 1;
        }
        auto& [a, b, j] = tr[p];
        auto [x, y] = bounds(i);
        bool u = x <= m, v = m < y;
        if (x <= l && r <= y) {
            bool left = better(i, j, l);
            // 右边界、右枝未展开或有局部段时，多比右端可免下探。
            if (!j || l == r ||
                ((r == hi || b <= 0 || !range.empty()) && left == better(i, j, r))) {
                if (left) j = i;
                return p;
            }
            bool w = l == m ? left : better(i, j, m);
            if (w) swap(i, j);
            u = left != w;
            v = !u;
        } else if (j && !better(i, j, max(x, l)) && !better(i, j, min(y, r)))
            return p;
        if (u) tr[p].a = insert(a, l, m, i);
        if (v) tr[p].b = insert(tr[p].b, m + 1, r, i);
        return p;
    }
    int query(int x) const {
        int p = root, l = lo, r = hi, ans = 0;
        while (p > 0) {
            auto [a, b, i] = tr[p];
            if (better(i, ans, x)) ans = i;
            int m = midpoint(l, r);
            if (x <= m)
                p = a, r = m;
            else
                p = b, l = m + 1;
        }
        auto [a, b] = bounds(-p);
        return a <= x && x <= b && better(-p, ans, x) ? -p : ans;
    }
};
#endif

#ifndef ACM_DATA_STRUCTURE_LI_CHAO_SEGMENTS
#define ACM_DATA_STRUCTURE_LI_CHAO_SEGMENTS
struct LiChaoSegments {
    struct Fraction {
        i128 num, den;
        bool operator<(Fraction t) const {
            // 128 × 64 的有符号乘积，分成高 128 位与低 64 位。
            auto mul = [](i128 x, u64 d) {
                u128 p = (u128)(u64)x * d;
                return pair{(x >> 64) * d + (i128)(p >> 64), (u64)p};
            };
            return mul(num, t.den) < mul(t.num, den);
        }
    };
    struct Line {
        int l, a, b;
        u64 d;
        Fraction operator()(int x) const {
            i128 k = (i128)x - l;
            return {(d - k) * a + k * b, d};
        }
    };
    LiChao<Line> tree;
    LiChaoSegments(int l, int r, bool minimum = false) : tree(l, r, minimum) {}
    int add(int x, int a, int y, int b) {
        if (x > y) swap(x, y), swap(a, b);
        if (x == y) a = b = tree.minimum ? min(a, b) : max(a, b);
        return tree.add({x, a, b, max(1ULL, (u64)y - x)}, x, y);
    }
    int query(int x) const { return tree.query(x); }
    Fraction value(int id, int x) const { return tree.value(id, x); }
};
#endif
