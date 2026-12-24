#include "tests/test.hpp"
#include "algo/graph/dinic.hpp"

// 每次增广前，独立枚举当前残量网络的全部割，支持临时改变源汇和删边。
using Edge = array<int, 3>;

static void exercise(mt19937_64& rng) {
    int n = rnd(rng, 2, 8), m = rnd(rng, 0, 20);
    vector<Edge> initial(m), actions;
    auto node = [&] { return rnd(rng, 1, n); };
    auto capacity = [&] {
        int kind = rnd(rng, 0, 10);
        return kind == 9    ? LLONG_MAX
               : kind == 10 ? LLONG_MAX - int64_t(rng() % 23)
                            : kind;
    };
    for (auto& [u, v, c] : initial) u = node(), v = node(), c = capacity();
    int size = m;
    for (int i = 0; i < 10; ++i) {
        if (i % 4 == 2) {
            actions.push_back({-node(), node(), capacity()});
            ++size;
        } else if (i % 4 == 3 && size)
            actions.push_back({0, rnd(rng, 1, size), 0});
        else
            actions.push_back({node(), node(), i % 2 ? capacity() : LLONG_MAX});
    }
    record_case(n, initial, actions);
    auto run = [&]<class Network>() {
        Network f(n);
        auto e = initial;
        for (int i = 0; i < m; ++i) {
            auto [u, v, w] = initial[i];
            CHECK(f.add_edge(u, v, w) == i + 1);
        }
        for (auto [s, t, limit] : actions) {
            if (s < 0) {
                e.push_back({-s, t, limit});
                CHECK(f.add_edge(-s, t, limit) == ssize(e));
                continue;
            }
            if (!s) {
                f.disable(t);
                e[t - 1][2] = 0;
                auto z = f.edge(t);
                CHECK(z.capacity == 0 && z.flow == 0);
                continue;
            }
            CHECK(f.edge_count() == ssize(e));
            vector<int> old(ssize(e));
            for (int i = 0; i < ssize(e); ++i) old[i] = f.edge(i + 1).flow;
            i128 expected = s == t ? 0 : limit;
            for (int mask = 0; mask < (1LL << n); ++mask) {
                auto inside = [&](int u) { return mask >> (u - 1) & 1; };
                if (!inside(s) || inside(t)) continue;
                i128 z = 0;
                for (int i = 0; i < ssize(e); ++i) {
                    auto [u, v, c] = e[i];
                    if (inside(u) && !inside(v)) z += c - old[i];
                    if (inside(v) && !inside(u)) z += old[i];
                }
                expected = min(expected, z);
            }
            int sent = f.max_flow(s, t, limit);
            CHECK(sent == expected);
            vector<i128> b(n + 1);
            vector<int> reach(n + 1);
            for (int i = 1; i <= n; ++i) reach[i] = 1u << i;
            for (int i = 0; i < ssize(e); ++i) {
                auto [u, v, c, x] = f.edge(i + 1);
                CHECK((Edge{u, v, c} == e[i]));
                CHECK(0 <= x && x <= c);
                if (!sent || u == v) CHECK(x == old[i]);
                b[u] += (i128)x - old[i];
                b[v] -= (i128)x - old[i];
                if (x < c) reach[u] |= 1u << v;
                if (x) reach[v] |= 1u << u;
            }
            b[s] -= sent;
            b[t] += sent;
            for (i128 x : b) CHECK(x == 0);
            for (int k = 1; k <= n; ++k)
                for (int u = 1; u <= n; ++u)
                    if (reach[u] >> k & 1) reach[u] |= reach[k];
            auto from = f.min_cut(s), to = f.min_cut(t, true);
            for (int i = 1; i <= n; ++i) {
                CHECK(from[i] == (reach[s] >> i & 1));
                CHECK(to[i] == (reach[i] >> t & 1));
            }
        }
    };
    run.template operator()<Dinic>();
}
void test() {
    stress("dinic_residual", exercise);
}
