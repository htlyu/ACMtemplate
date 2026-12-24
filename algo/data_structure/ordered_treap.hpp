#ifndef ACM_DATA_STRUCTURE_ORDERED_TREAP
#define ACM_DATA_STRUCTURE_ORDERED_TREAP
struct OrderedTreap {
    // 高字为次数，低字为值。只存与父亲的差。减法不会让非负值变为负数。
    struct Node {
        int c[2], size;
        u64 priority;
        u128 value;
    };
    vector<Node> tr{{}};
    int root = 0, neg = 0, hi = -1, lo = LLONG_MAX;
    mt19937_64 rng;
    explicit OrderedTreap(
        u64 seed = chrono::steady_clock::now().time_since_epoch().count())
        : rng(seed) {}
    int size() const { return tr[root].size + tr[neg].size; }
    int cut(int x, int d) {
        int p = tr[x].c[d];
        tr[p].value += tr[x].value;
        return p;
    }
    array<int, 2> split(int p, int x, int id = 0) {
        // 下行借 size 记来路，向右走时取反。回溯时恢复大小。
        int s = 0;
        while (p) {
            int d = pair{(int)tr[p].value, p} < pair{x, id};
            tr[p].size = d ? ~s : s;
            s = exchange(p, cut(p, d));
        }
        array<int, 2> z{};
        while (s) {
            auto& t = tr[s];
            int prev = t.size, d = prev < 0;
            if (id < 0 && (int)t.value == x)
                id = 0, z[1] = cut(s, 1);
            else {
                tr[t.c[d] = z[!d]].value -= t.value;
                t.size = 1 + tr[t.c[0]].size + tr[t.c[1]].size;
                z[!d] = s;
            }
            s = d ? ~prev : prev;
        }
        return z;
    }
    int unite(int a, int b, bool ordered = false) {
        // 只递归合并较小的另一半，长边界沿 link 接下去。
        int out, *link = &out;
        u128 base = 0;
        while (a && b) {
            if (tr[a].priority < tr[b].priority) swap(a, b);
            auto& t = tr[*link = a];
            t.size += tr[b].size;
            int d;
            if (ordered || tr[b].size == 1)
                d = pair{(int)t.value, a} < pair{(int)tr[b].value, b};
            else {
                auto z = split(b, (int)t.value, a);
                d = tr[z[0]].size < tr[z[1]].size;
                if (z[!d]) {
                    t.c[!d] = unite(cut(a, !d), z[!d]);
                    tr[t.c[!d]].value -= t.value;
                }
                b = z[d];
            }
            link = &t.c[d];
            a = cut(a, d);
            base = exchange(t.value, t.value - base);
        }
        tr[*link = a | b].value -= base;
        return out;
    }
    int insert(int x) {
        hi = max(hi, x);
        if (x >= 0) lo = min(lo, x);
        int p = tr.size();
        tr.push_back({{}, 1, rng(), (u64)x});
        int& r = x < 0 ? neg : root;
        r = unite(r, p);
        return p;
    }
    // 按 (值,编号) 比较，固定删除最早插入的同值项。
    bool erase(int x) {
        int& r = x < 0 ? neg : root;
        int n = tr[r].size;
        auto [a, b] = split(r, x, -1);
        r = unite(a, b, true);
        return tr[r].size != n;
    }
    // K 按秩，P 找严格前驱并累计小于 x 的个数，S 找严格后继。
    template <char op> pair<int, optional<int>> walk(int x) const {
        int m = tr[neg].size;
        bool left = op == 'K' ? x <= m : x < 0;
        int k = left ? 1 : m + 1;
        optional<int> ans;
        u64 v = 0;
        for (int p = left ? neg : root; p;) {
            auto& t = tr[p];
            v += t.value;
            int r = k + tr[t.c[0]].size;
            if (op == 'K' && r == x) return {r, (int)v};
            int d = op == 'K' ? r < x : op == 'P' ? (int)v < x : (int)v <= x;
            if (op != 'K' && d == (op == 'P')) ans = v;
            if (d) k = r + 1;
            p = t.c[d];
        }
        if (op != 'K' && !ans && left == (op == 'S')) ans = kth(m + (op == 'S'));
        return {k, ans};
    }
    int rank(int x) const { return walk<'P'>(x).first; }
    optional<int> kth(int k) const { return walk<'K'>(k).second; }
    optional<int> predecessor(int x) const { return walk<'P'>(x).second; }
    optional<int> successor(int x) const { return walk<'S'>(x).second; }
    void subtract_ge(int c) {
        assert(c >= 0);
        if (c > hi) return;
        hi -= c;
        u128 step = (u128{1} << 64) - c;
        if (c <= lo) {
            lo -= c;
            tr[root].value += step;
            return;
        }
        lo = 0;
        hi = max(hi, c - 1);
        auto [a, b] = split(root, c);
        tr[b].value += step;
        if (hi < c) {
            root = unite(a, b);
            return;
        }
        auto [u, v] = split(b, c);
        root = unite(unite(a, u), v, true);
    }
    vector<int> subtraction_counts() const {
        vector<int> ans(tr.size(), -1);
        // ans 暂存回程父亲，左右都访问过时换成次数。
        ans[0] = 0;
        for (int start : {root, neg}) {
            int prev = 0, p = start;
            u128 v = 0;
            while (p) {
                auto& t = tr[p];
                if (ans[p] < 0) ans[p] = prev, v += t.value;
                int q = t.c[ans[t.c[0]] >= 0];
                if (ans[q] >= 0) q = exchange(ans[p], v >> 64), v -= t.value;
                prev = exchange(p, q);
            }
        }
        return ans;
    }
};
#endif
