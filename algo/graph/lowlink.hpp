#ifndef ACM_GRAPH_LOWLINK
#define ACM_GRAPH_LOWLINK
// 无向多重图。边号从 1 开始，自环保留定向，不计入点双。
struct Lowlink {
    int n, count = 0;
    vector<int> component, roots;
    vector<char> bridge, cut;
    vector<array<int, 2>> orientation;
    vector<vector<int>> blocks{{}};

    Lowlink(int n, const vector<array<int, 2>>& edges)
        : n(n), component(n + 1), bridge(edges.size() + 1), cut(n + 1),
          orientation(edges.size() + 1) {
        vector<int> head(n + 1), dfn(n + 1), low(n + 1), st, pending{0};
        // 两个端点的后继暂存于定向表。自环直接定向。
        for (int i = ssize(edges); i; --i) {
            auto [u, v] = edges[i - 1];
            if (u == v)
                orientation[i] = {u, v};
            else
                orientation[i] = {exchange(head[u], i), exchange(head[v], i)};
        }
        auto enter = [&](int u) {
            st.push_back(u);
            dfn[u] = low[u] = st.size();
            component[u] = ssize(pending) - 1;
            return u;
        };
        for (int s = 1; s <= n; ++s) {
            if (dfn[s]) continue;
            roots.push_back(s);
            int u = enter(s), children = 0;
            while (u) {
                int id = head[u];
                if (id) {
                    auto [a, b] = edges[id - 1];
                    int k = u == b, v = a ^ b ^ u;
                    auto& e = orientation[id];
                    head[u] = exchange(e[k], -1);
                    if (e[!k] < 0) {
                        e = {v, u};
                        continue;
                    }
                    pending.push_back(id);
                    if (dfn[v])
                        low[u] = min(low[u], dfn[v]);
                    else
                        u = enter(v);
                    continue;
                }
                // 入树弧在边栈里的下标，恰好是待分离点双的起点。
                int l = component[u], e = pending[l], p = orientation[e][0];
                if (low[u] == dfn[u]) {
                    ++count;
                    while (ssize(st) >= dfn[u]) {
                        component[st.back()] = count;
                        st.pop_back();
                    }
                }
                if (!p) break;
                low[p] = min(low[p], low[u]);
                if (low[u] >= dfn[p]) {
                    cut[p] = p != s || ++children > 1;
                    bridge[e] = low[u] > dfn[p];
                    blocks.emplace_back(pending.begin() + l, pending.end());
                    pending.resize(l);
                }
                u = p;
            }
        }
    }

    // 圆点 1..n，方点 n+i 对应 blocks[i]。末尾可加虚根。
    vector<vector<int>> block_tree(bool join = false) const {
        vector<vector<int>> g(n + blocks.size() + join);
        auto link = [&](int u, int v) {
            g[u].push_back(v);
            g[v].push_back(u);
        };
        for (int i = 1; i < ssize(blocks); ++i) {
            int b = n + i;
            link(orientation[blocks[i].front()][0], b);
            for (int id : blocks[i]) {
                int u = orientation[id][1];
                if (g[u].empty() || g[u].back() != b) link(u, b);
            }
        }
        if (join)
            for (int u : roots) link(u, ssize(g) - 1);
        return g;
    }
};
#endif
