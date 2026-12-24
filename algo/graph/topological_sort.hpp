#ifndef ACM_GRAPH_TOPOLOGICAL_SORT
#define ACM_GRAPH_TOPOLOGICAL_SORT
enum class TopologicalOrder { Any, Smallest, Largest, Early };

// Early 从右到左选最大汇点。每个点只挂在首个还未删除的后继上。
inline optional<vector<int>>
topological_sort(const vector<vector<int>>& g,
                 TopologicalOrder mode = TopologicalOrder::Any) {
    using Order = TopologicalOrder;
    int n = max<int>(0, ssize(g) - 1), k = 0, sign = mode == Order::Smallest ? -1 : 1;
    bool early = mode == Order::Early, any = mode == Order::Any;
    vector<int> d(n + 1), ans(n), head(early ? n + 1 : 0), next(head.size());
    priority_queue<int> q;
    auto put = [&](int u) {
        if (early) {
            int& i = d[u];
            while (i < ssize(g[u]) && d[g[u][i]] < 0) ++i;
            if (i < ssize(g[u])) {
                next[u] = exchange(head[g[u][i]], u);
                return;
            }
        }
        if (any)
            ans[k++] = u;
        else
            q.push(sign * u);
    };
    if (!early)
        for (int u = 1; u <= n; ++u)
            for (int v : g[u]) ++d[v];
    for (int u = 1; u <= n; ++u)
        if (!d[u]) put(u);
    for (int i = 0; i < n; ++i) {
        int pos = early ? n - 1 - i : i;
        if (!any) {
            if (q.empty()) return nullopt;
            ans[pos] = sign * q.top();
            q.pop();
        } else if (i == k)
            return nullopt;
        int u = ans[pos];
        if (early) {
            d[u] = -1;
            while (head[u]) put(exchange(head[u], next[head[u]]));
        } else
            for (int v : g[u])
                if (!--d[v]) put(v);
    }
    return ans;
}
#endif
