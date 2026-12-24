#ifndef ACM_DP_UNICYCLIC
#define ACM_DP_UNICYCLIC
struct Unicyclic {
    vector<int> parent, component, order;
    vector<vector<int>> cycles{{}};
    Unicyclic(const vector<vector<int>>& g) : parent(g.size()), component(g.size()) {
        int n = ssize(g) - 1;
        // parent 先保存负度数，剥下时改成父亲，环上最后留零。
        for (int i = 1; i <= n; i++)
            if ((parent[i] = -ssize(g[i])) == -1) order.push_back(i);
        for (int i = 0; i < ssize(order); i++) {
            int u = order[i];
            for (int v : g[u])
                if (parent[v] < 0) {
                    parent[u] = v;
                    if (++parent[v] == -1) order.push_back(v);
                }
        }
        for (int i = 1; i <= n; i++)
            if (parent[i] <= 0 && !component[i]) {
                int id = ssize(cycles), u = i;
                cycles.emplace_back();
                while (u) {
                    if (parent[u] != -2) throw invalid_argument("not unicyclic");
                    parent[u] = 0;
                    component[u] = id;
                    cycles.back().push_back(u);
                    int x = 0;
                    for (int v : g[u])
                        if (parent[v] < 0) x = v;
                    u = x;
                }
            }
        for (int u : views::reverse(order)) component[u] = component[parent[u]];
    }
    int independent_set(vector<int> w) const {
        int ans = 0;
        // 删去的点贡献增益，父节点若选它自己，就必须失去这份增益。
        for (int u : order) {
            int x = max(0LL, w[u]);
            ans += x;
            auto& y = w[parent[u]];
            y = max(0LL, y) - x;
        }
        for (auto& r : cycles) {
            int a = 0, b = 0, c = 0, d = 0;
            for (int i = 1; i < ssize(r); i++) {
                a = exchange(b, max(b, a + w[r[i - 1]]));
                c = exchange(d, max(d, c + w[r[i]]));
            }
            ans += max(b, d);
        }
        return ans;
    }
};
#endif
