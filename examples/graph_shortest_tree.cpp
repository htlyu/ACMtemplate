// CF545E。读 n m、m 条无向非负边和源点 s，输出最短路径树最小边权和及边号。
// 不连通时只覆盖源点可达的点。两条反向弧必须保留同一输入编号。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using i128 = __int128_t;

inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

// 无向边两条弧共用输入编号。
inline WeightedGraph weighted_graph(int n, const vector<array<int, 3>>& edges,
                                    bool undirected = false) {
    WeightedGraph g(n + 1);
    vector<int> deg(n + 1);
    for (auto [u, v, w] : edges) {
        ++deg[u];
        if (undirected) ++deg[v];
    }
    for (int u = 1; u <= n; ++u) g[u].reserve(deg[u]);
    int id = 0;
    for (auto [u, v, w] : edges) {
        g[u].emplace_back(v, w, ++id);
        if (undirected) g[v].emplace_back(u, w, id);
    }
    return g;
}

// 非负距离单调出队，等距后进先出。点号从 1 起，每轮每点至多确定一次。
struct RadixHeap {
    vector<unsigned> b[241];
    vector<int>& d;
    vector<char> in;
    u64 last = 0;

    explicit RadixHeap(vector<int>& d) : d(d), in(d.size()) {
        if (d.size() > UINT32_MAX) throw length_error("RadixHeap");
    }
    void push(int v, int x) {
        in[v] = 1;
        d[v] = x;
        // 最高不同的 4 位组，按组的位置和新数字排序。因 x≥last，新数字必非零。
        int h = bit_width(last ^ x);
        int j = (h - 1) / 4;
        b[h ? 15 * j + ((x >> (4 * j)) & 15) : 0].push_back(v);
    }
    int pop() {
        for (int i = 1;;) {
            while (!b[0].empty()) {
                int v = b[0].back();
                b[0].pop_back();
                if (exchange(in[v], 0)) return v;
            }
            while (i < 241 && b[i].empty()) ++i;
            if (i == 241) return last = 0;
            // 逆扫只留最后一次入桶，再按原顺序下放。每点每层至多下放一次。
            last = LLONG_MAX;
            for (auto& v : b[i] | views::reverse) {
                if (exchange(in[v], 0))
                    last = min<u64>(last, d[v]);
                else
                    v = 0;
            }
            for (int v : b[i])
                if (v) push(v, d[v]);
            b[i].clear();
            if (b[i].capacity() > d.size() / 241) b[i] = vector<unsigned>();
        }
    }
};

struct ShortestPaths {
    vector<int> dist, parent, edge, order;
};

inline ShortestPaths dijkstra(const WeightedGraph& g, int s) {
    int n = ssize(g);
    ShortestPaths p{vector<int>(n, graph_inf), vector<int>(n), vector<int>(n), {}};
    if (n <= 1) return p;
    RadixHeap q(p.dist);
    q.push(s, 0);
    while (int u = q.pop()) {
        int x = p.dist[u];
        p.order.push_back(u);
        for (auto [v, w, id] : g[u]) {
            u64 t = (u64)x + w, old = p.dist[v];
            // 等距时只在父亲更远即末边更轻时重新入桶。
            if (t < old || (t == old && q.in[v] && x > p.dist[p.parent[v]])) {
                p.parent[v] = u;
                p.edge[v] = id;
                q.push(v, t);
            }
        }
    }
    return p;
}

inline string to_decimal(i128 x) {
    char s[40], *p = s + 40;
    constexpr int b = 1'000'000'000'000'000'000LL;
    // 每份余数加上 b 得 19 位。只留下后 18 位，最高的 1 由下一份覆盖。
    while (x != int64_t(x)) {
        to_chars(p - 19, p, b + abs(int64_t(x % b)));
        p -= 18, x /= b;
    }
    char a[20];
    return {copy_backward(a, to_chars(a, a + 20, int64_t(x)).ptr, p), s + 40};
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s;
    cin >> n >> m;
    vector<array<int, 3>> edges(m);
    for (auto& [u, v, w] : edges) cin >> u >> v >> w;
    cin >> s;
    auto paths = dijkstra(weighted_graph(n, edges, true), s);
    i128 weight = 0;
    for (int id : paths.edge)
        if (id) weight += edges[id - 1][2];
    cout << to_decimal(weight) << '\n';
    for (int id : paths.edge)
        if (id) cout << id << ' ';
    cout << '\n';
}
