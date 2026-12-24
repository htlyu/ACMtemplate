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

#ifndef ACM_GRAPH_CLOSURE
#define ACM_GRAPH_CLOSURE
inline pair<int, vector<int>> maximum_closure(const vector<int>& w,
                                              const vector<array<int, 2>>& edges) {
    int n = max<int>(0, ssize(w) - 1), value = 0;
    ProfitCut f(n, edges.size());
    for (int u = 1; u <= n; ++u) f.x[u] = w[u];
    for (auto [u, v] : edges) f.add(u, v, LLONG_MAX);
    auto side = f.cut();
    vector<int> a;
    for (int u = 1; u <= n; ++u)
        if (side[u]) a.push_back(u), value += w[u];
    return {value, move(a)};
}
#endif
