#ifndef ACM_GRAPH_PROFIT_CUT
#define ACM_GRAPH_PROFIT_CUT
struct ProfitCut {
    struct Arc {
        int32_t to, next;
        int c;
    };
    int n;
    vector<i128> x;
    vector<int32_t> head;
    vector<Arc> e{{}, {}};
    ProfitCut(int n, int m) : n(n) {
        if (u64(n) > INT32_MAX || u64(m) > (INT32_MAX - 2) / 2)
            throw length_error("ProfitCut");
        x.resize(n + 1);
        head.resize(n + 1);
        e.reserve(2 * m + 2);
    }
    // x(S) 减去出割容量不变。先在新边上就地抵消一部分盈亏。
    void add(int u, int v, int c) {
        if (u == v || !c) return;
        if (ssize(e) >= INT32_MAX) throw length_error("ProfitCut");
        int z = clamp<i128>(min(x[u], -x[v]), 0, c);
        x[u] -= z;
        x[v] += z;
        e.push_back({(int32_t)v, exchange(head[u], e.size()), c - z});
        e.push_back({(int32_t)u, exchange(head[v], e.size()), z});
    }
    vector<char> cut() {
        int limit = min<int>(n, ssize(e) / 2);
        vector<int32_t> q, d(n + 1);
        int rounds = 0;
        bool back = false;
        while (true) {
            q.clear();
            for (int u = 1; u <= n; ++u)
                if (x[u] > 0)
                    q.push_back(u), d[u] = 0;
                else
                    d[u] = limit;
            queue<int32_t> a;
            int cnt = q.size();
            for (int j = 0; j < ssize(q); ++j) {
                int u = q[j];
                if (x[u] < 0) a.push(u);
                for (int i = head[u]; i; i = e[i].next) {
                    int v = e[i].to;
                    if (e[i].c && d[v] == limit) d[v] = d[u] + 1, q.push_back(v);
                }
            }
            bool done = a.empty();
            if (done && !back) {
                vector<char> side(n + 1);
                for (int u : q) side[u] = 1;
                return side;
            }
            // 从亏损点逆着紧弧取回收益，调高 n 次后重算精确距离。
            auto cur = head;
            int left = n;
            while (!a.empty() && left) {
                int v = a.front();
                a.pop();
                auto& i = cur[v];
                while (x[v] < 0 && i) {
                    int u = e[i].to;
                    int& c = e[i ^ 1].c;
                    if (c && d[v] > d[u]) {
                        int z = min<i128>(-x[v], c);
                        c -= z;
                        e[i].c += z;
                        if (x[u] > 0 && x[u] <= z) --cnt;
                        if (x[u] >= 0 && x[u] < z) a.push(u);
                        x[v] += z;
                        x[u] -= z;
                        if (!cnt && !back) return vector<char>(n + 1);
                    } else
                        i = e[i].next;
                }
                if (x[v] < 0) {
                    --left;
                    ++d[v];
                    if (d[v] < limit) i = head[v], a.push(v);
                }
            }
            // 连续四轮用尽调高预算就换向。反向完成后还原，再求最小最优集。
            if (done || (!left && !back && ++rounds == 4)) {
                for (int i = 2; i < ssize(e); i += 2) swap(e[i].c, e[i ^ 1].c);
                for (int u = 1; u <= n; u++) x[u] = -x[u];
                back = !back;
            }
        }
    }
};
#endif

#ifndef ACM_GRAPH_DENSEST_SUBGRAPH
#define ACM_GRAPH_DENSEST_SUBGRAPH
inline vector<int> densest_subgraph(int n, vector<array<int, 2>> edges) {
    vector<int> best(n);
    iota(best.begin(), best.end(), 1LL);
    // 有环时反复去掉叶与孤点不降低最大密度。森林直接取最大树。
    {
        vector<int> d(n + 1), x(n + 1), q;
        for (auto [u, v] : edges) {
            ++d[u];
            ++d[v];
            x[u] ^= v;
            x[v] ^= u;
        }
        for (int u : best)
            if (d[u] < 2) q.push_back(u);
        for (int i = 0; i < ssize(q); ++i) {
            int u = q[i], v = x[u];
            if (!v) continue;
            x[v] ^= u;
            if (--d[v] == 1) q.push_back(v);
        }
        if (ssize(q) == n) {
            int r = 0;
            for (int u : views::reverse(q)) {
                x[u] = x[u] ? x[x[u]] : u;
                ++d[x[u]];
                if (d[x[u]] > d[r]) r = x[u];
            }
            erase_if(best, [&](int u) { return x[u] != r; });
            return best;
        }
        erase_if(best, [&](int u) { return d[u] < 2; });
        erase_if(edges, [&](auto e) { return d[e[0]] < 2 || d[e[1]] < 2; });
        if (best.size() == edges.size()) return best;
    }
    while (true) {
        ProfitCut f(n, edges.size());
        int q = best.size(), p = edges.size();
        for (int u : best) f.x[u] = -p;
        // 给一端 q 的收益。若另一端未选，出割罚边会将收益扣回。
        for (auto [u, v] : edges) {
            if (f.x[u] > f.x[v]) swap(u, v);
            f.x[u] += q;
            f.add(u, v, q);
        }
        auto side = f.cut();
        if (ranges::none_of(side, identity{})) return best;
        erase_if(best, [&](int u) { return !side[u]; });
        erase_if(edges, [&](auto e) { return !side[e[0]] || !side[e[1]]; });
    }
}
#endif
