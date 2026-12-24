#ifndef ACM_GRAPH_SCC_IDS
#define ACM_GRAPH_SCC_IDS
// 0 未访问，负数为活跃点的 low，正数为逆拓扑分量号。
template <signed_integral T = int> auto scc_ids(int n, auto next) {
    assert(n <= numeric_limits<T>::max());
    vector<T> p(n + 1), id(n + 1);
    int t = -n, cnt = 0, top = 0;
    for (int s = 1; s <= n; ++s) {
        for (int u = 0, v = s;; v = next(u)) {
            if (!v) {
                v = u;
                // 回溯时 p 的负号标记非根，随后复用为栈链接。
                u = abs(p[v]);
                if (p[v] < 0)
                    p[v] = exchange(top, v);
                else {
                    ++cnt;
                    while (top && id[top] >= id[v]) {
                        id[top] = cnt;
                        top = p[top];
                    }
                    id[v] = cnt;
                }
            }
            if (!id[v]) {
                p[v] = u;
                u = v;
                id[u] = t++;
            } else if (id[v] < id[u]) {
                p[u] = -abs(p[u]);
                id[u] = id[v];
            }
            if (!u) break;
        }
    }
    return pair{cnt, move(id)};
}
#endif

#ifndef ACM_GRAPH_SCC
#define ACM_GRAPH_SCC
struct Scc {
    int count;
    vector<int> id;

    explicit Scc(const vector<vector<int>>& g)
        : Scc(ssize(g) - 1, [&g, pos = vector<int>(g.size())](int u) mutable {
              return pos[u] < ssize(g[u]) ? g[u][pos[u]++] : 0LL;
          }) {}
    Scc(int n, auto next) { tie(count, id) = scc_ids(n, move(next)); }

    vector<vector<int>> condensation(const vector<vector<int>>& g) const {
        vector<vector<int>> dag(count + 1);
        for (int u = 1; u < ssize(g); ++u)
            for (int v : g[u])
                if (id[u] != id[v]) dag[id[u]].push_back(id[v]);
        return dag;
    }
};
#endif
