#ifndef ACM_GRAPH_WEIGHTED_ARC
#define ACM_GRAPH_WEIGHTED_ARC
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;
#endif

#ifndef ACM_GRAPH_SPARSE_GRAPH
#define ACM_GRAPH_SPARSE_GRAPH
// 短区间建全部 ST。长区间两端各取 B，内部只保留整块 ST。
struct SparseGraph {
    WeightedGraph g;
    vector<int> base{0};
    int B, H;
    int step(int k) const { return k > H ? B : 1; }
    int id(int k, int l, int d) const {
        return k ? base[k] + 2 * ((l - 1) >> (k > H ? H : 0)) + d : l;
    }

    explicit SparseGraph(int n)
        : B(max(1u, bit_floor((unsigned)bit_width((u64)n)))), H(bit_width((u64)B) - 1) {
        int z = n + 1;
        for (int k = 1; (1LL << k) <= n; ++k)
            base.push_back(z), z += 2 * ((n - (1LL << k)) / step(k) + 1);
        g.resize(z);
        for (int k = 1; k < ssize(base); ++k) {
            int h = 1LL << (k - 1);
            for (int l = 1; l + 2 * h - 1 <= n; l += step(k)) {
                int u = id(k, l, 0);
                for (int i : {l, l + h}) g[id(k - 1, i, 0)].emplace_back(u, 0);
                g[u + 1] = {{id(k - 1, l, 1), 0}, {id(k - 1, l + h, 1), 0}};
            }
        }
    }
    void add(int l, int r, int a, int b, int w) {
        auto cover = [&](int l, int r, int d, int* list) {
            int p = 0;
            if (r - l >= B) {
                int x = ((l + B - 2) & -B) + 1, y = r & -B;
                if (l < x) list[p++] = id(H, l, d);
                if (y < r) list[p++] = id(H, r - B + 1, d);
                if (p * B >= r - l + 1) return p;
                l = x, r = y;
            }

            int k = bit_width((u64)(r - l + 1)) - 1;
            list[p++] = id(k, l, d);
            int i = r + 1 - (1LL << k);
            if (i > l) list[p++] = id(k, i, d);
            return p;
        };
        int x[4], y[4], p = cover(l, r, 0, x), q = cover(a, b, 1, y);
        // 两边至多各四段。比较直接连边和通过一个中转点所需的弧数。
        if (p * q <= p + q) {
            for (int i = 0; i < p; ++i)
                for (int j = 0; j < q; ++j) g[x[i]].emplace_back(y[j], w);
        } else {
            int u = g.size();
            g.emplace_back().reserve(q);
            for (int i = 0; i < p; ++i) g[x[i]].emplace_back(u, w);
            for (int i = 0; i < q; ++i) g[u].emplace_back(y[i], 0);
        }
    }
};
#endif
