#ifndef ACM_DATA_STRUCTURE_HISTORICAL_SUM
#define ACM_DATA_STRUCTURE_HISTORICAL_SUM
struct HistoricalSum {
    struct Data {
        u128 s, h;
    };
    struct Node {
        // 后两段相对三段平均值的偏差。第一段偏差为两者之和的相反数。
        Data d[2];
        u128 t;
    };
    Data total{}, pad{};
    int n, m = 1;
    vector<Node> tr;
    explicit HistoricalSum(int n) : n(n), tr(n / 2 + bit_width(u64(n))) {
        while (m < n) m *= 3;
    }
    template <char op> pair<i128, i128> walk(int l, int r, u128 v = 0) {
        // 虚叶跟着第 n 点一起改，查询时一次扣除。
        if (r == n) {
            r = m;
            if (op == '+') pad.s += v * (m - n);
            if (op == 'S') pad.h += v * pad.s;
        }
        // 查询返回所取的和，修改返回增量。t 为祖先累计的采样次数。
        auto visit = [&](auto& dfs, int p, int x, int k, Data z, u128 t) -> Data {
            if (x > r || x + k <= l) return {};
            if (l <= x && x + k - 1 <= r) {
                if (op == '+') return {v * k, -v * k * t};
                if (op == 'S') {
                    if (k > 1 && x <= n) tr[p].t += v;
                    return {0, v * z.s};
                }
                return z;
            }
            return dfs(dfs, p, x, k, {op == '+' ? 0 : z.s, op == '?' ? z.h : 0},
                       op == '+' ? t : 0);
        };
        auto go = [&](auto& self, int p, int x, int k, Data z, u128 t) -> Data {
            auto& [w, q] = tr[p];
            auto& [d, e] = w;
            constexpr u128 inv = u128(-1) / 3 * 2 + 1;
            // 扣掉本层采样，再把两项总和各除以 3。
            z.h = (z.h - z.s * q) * inv;
            z.s *= inv;

            k /= 3;
            t += q;
            auto part = [&](Data b) {
                return visit(self, p + 1, x, k, {z.s + b.s, z.h + b.h}, t);
            };
            Data ans = part({-d.s - e.s, -d.h - e.h});
            for (auto& b : w) {
                x += k;
                p += k / 2;
                Data f = part(b);
                if (op != '?') b.s += f.s, b.h += f.h;
                ans.s += f.s;
                ans.h += f.h;
            }
            if (op != '?')
                for (auto& b : w) b.s -= ans.s * inv, b.h -= ans.h * inv;
            ans.h += q * ans.s;
            return ans;
        };
        auto [s, h] = visit(go, 0, 1, m, total, 0);
        if (op != '?') total.s += s, total.h += h;
        if (op == '?' && r == m) s -= pad.s, h -= pad.h;
        return {s, h};
    }
    void add(int l, int r, int v) { walk<'+'>(l, r, v); }
    void sample(int l, int r, int times = 1) { walk<'S'>(l, r, times); }
    pair<i128, i128> query(int l, int r) { return walk<'?'>(l, r); }
};
#endif
