#ifndef ACM_DATA_STRUCTURE_HISTORICAL_MAX
#define ACM_DATA_STRUCTURE_HISTORICAL_MAX
struct HistoricalMax {
    // peak 是本轮总峰值，post 是首次赋值后的峰值。
    struct Node {
        int mx, h, peak = LLONG_MIN, post = LLONG_MIN;
        void put(int y, int a, int b) {
            if (post >= mx) b = max(b, a);
            post = max(post, b);
            peak = max({peak, mx, a, b});
            h = max(h, peak);
            mx = y;
        }
    };
    int n;
    vector<Node> tr;
    static void push(Node& t, Node& a, Node& b) {
        if (t.peak == LLONG_MIN) return;
        int old = max(a.mx, b.mx);
        for (auto c : {&a, &b}) {
            u64 d = (u64)c->mx - old;
            c->put(t.post < t.mx ? t.mx + d : t.mx, t.peak + d, t.post);
        }
        t.peak = t.post = LLONG_MIN;
    }
    template <char op> int walk(int l, int r, int v = 0, const int* a = nullptr) {
        int ans = LLONG_MIN;
        auto go = [&](auto self, int p, int x, int y) -> void {
            auto& t = tr[p];
            if (l <= x && y <= r && (op != 'B' || x == y)) {
                if (op == 'B')
                    t = {a[x], a[x]};
                else if (op == 'C')
                    t.put(v, LLONG_MIN, v);
                else if (op == '+')
                    t.put(t.mx + v, t.mx + v, LLONG_MIN);
                else
                    ans = max(ans, op == 'H' ? t.h : t.mx);
                return;
            }
            int m = (x + y) / 2, q = p + 2 * (m - x + 1);
            auto &u = tr[p + 1], &w = tr[q];
            if (op != 'B') push(t, u, w);
            if (l <= m) self(self, p + 1, x, m);
            if (m < r) self(self, q, m + 1, y);
            if (op != 'H' && op != 'M') t = {max(u.mx, w.mx), max(u.h, w.h)};
        };
        if (n) go(go, 1, 1, n);
        return ans;
    }
    explicit HistoricalMax(const vector<int>& a)
        : n(max<int>(0, ssize(a) - 1)), tr(2 * n) {
        walk<'B'>(1, n, 0, a.data());
    }
    void add(int l, int r, int v) { walk<'+'>(l, r, v); }
    void assign(int l, int r, int v) { walk<'C'>(l, r, v); }
    int maximum(int l, int r) { return walk<'M'>(l, r); }
    int historical_max(int l, int r) { return walk<'H'>(l, r); }
};
#endif
