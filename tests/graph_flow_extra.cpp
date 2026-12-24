#include "tests/test.hpp"
#include "algo/graph/bounded_flow.hpp"
#include "algo/graph/flow_rollback.hpp"
constexpr int H = LLONG_MAX;
using B = vector<array<int, 4>>;
using E = vector<array<int, 3>>;
static void bounds(mt19937_64& rng) {
    int n = rnd(rng, 2, 8), m = rnd(rng, 0, 18);
    auto vertex = [&]() { return rnd(rng, 1, n); };
    int s = vertex(), t = vertex();
    if (s == t) t = t % n + 1;
    B e;
    int budget = H;
    for (int i = 0; i < m; ++i) {
        int u = vertex(), v = vertex();
        int hi = min<int>(budget, rng() % 22);
        if (rng() % 13 == 0)
            hi = budget;
        else if (rng() % 11 == 0)
            hi = budget / 2;
        budget -= hi;
        int lo = rng() % 2 ? hi : rng() % (u64(hi) + 1);
        e.push_back({u, v, lo, hi});
    }
    if (m && rng() % 10 == 0) e[0][2] = e[0][3] == H ? -1 : e[0][3] + 1;
    record_case(n, s, t, e);
    bool valid = true;
    for (auto [u, v, lo, hi] : e)
        if (lo < 0 || lo > hi) valid = false;
    i128 low = -i128(H), high = H;
    // Hoffman 条件。每个点集净流出不能超过出边上界减入边下界。
    for (int x = 0; x < (1LL << n); ++x) {
        auto in = [&](int v) { return x >> (v - 1) & 1; };
        i128 cap = 0;
        for (auto [u, v, l, h] : e) {
            if (in(u) && !in(v)) cap += h;
            if (!in(u) && in(v)) cap -= l;
        }
        if (in(s) == in(t)) {
            if (cap < 0) valid = false;
        } else if (in(s))
            high = min(high, cap);
        else
            low = max(low, -cap);
    }
    valid = valid && low <= high;
    auto run = [&]<class T>() {
        T f(n);
        int id = 0;
        for (auto [u, v, l, h] : e) CHECK(f.add_edge(u, v, l, h) == ++id);
        auto check = [&](const auto& r, bool ok, i128 expected, bool reverse = false) {
            CHECK(bool(r) == ok);
            if (!ok) return;
            CHECK(r->value == expected && ssize(r->flow) == m + 1);
            vector<i128> d(n + 1);
            for (int i = 0; i < m; ++i) {
                auto [u, v, l, h] = e[i];
                int z = r->flow[i + 1];
                CHECK(l <= z && z <= h);
                d[u] += z;
                d[v] -= z;
            }
            if (reverse) expected = -expected;
            d[s] -= expected;
            d[t] += expected;
            for (i128 z : d) CHECK(z == 0);
        };
        check(f.circulation(), valid && low <= 0 && high >= 0, 0);
        check(f.max_flow(s, t), valid, high);
        check(f.min_flow(s, t), valid, low);
        check(f.max_flow(s, t, true), valid && high >= 0, high);
        check(f.min_flow(s, t, true), valid && high >= 0, max<i128>(0, low));
        check(f.max_flow(t, s), valid, -low, true);
        check(f.min_flow(t, s), valid, -high, true);
    };
    run.template operator()<BoundedFlow>();
}
static void erase_edges(mt19937_64& rng) {
    int n = rnd(rng, 2, 8), m = rnd(rng, 0, 17);
    auto vertex = [&]() { return rnd(rng, 1, n); };
    int s = vertex(), t = vertex();
    if (s == t) t = t % n + 1;
    E initial;
    Dinic net(n);
    auto add = [&](int u, int v, int cap, int flow = 0) {
        initial.push_back({u, v, cap});
        int id = net.add_edge(u, v, cap);
        net.arc[2 * id].cap -= flow;
        net.arc[2 * id + 1].cap += flow;
    };
    for (int i = 0; i < m; ++i) {
        int u = vertex(), v = vertex(), c = rng() % 6 ? int64_t(rng() % 15) : H;
        add(u, v, c);
    }
    int a = vertex(), b = vertex(), c = vertex(), k = rng() % 2 ? 1 : H;
    add(a, b, k, k);
    add(b, c, k, k);
    add(c, a, k, k);
    add(c, c, H, H);
    i128 start = 0;
    while (int inc = net.max_flow(s, t)) start += inc;
    m = ssize(initial);
    vector<int> order(m);
    iota(order.begin(), order.end(), 1LL);
    shuffle(order.begin(), order.end(), rng);
    record_case(n, s, t, initial, order);
    auto edges = initial;
    vector<i128> best;
    for (int step = 0; step <= m; ++step) {
        i128 opt = i128(1) << 100;
        for (int mask = 0; mask < (1LL << n); ++mask) {
            auto in = [&](int v) { return mask >> (v - 1) & 1; };
            if (!in(s) || in(t)) continue;
            i128 z = 0;
            for (auto [u, v, cost] : edges)
                if (in(u) && !in(v)) z += cost;
            opt = min(opt, z);
        }
        best.push_back(opt);
        if (step < m) edges[order[step] - 1][2] = 0;
    }
    CHECK(start == best.front());
    auto run = [&](auto remove) {
        auto f = net;
        edges = initial;
        for (int step = 0; step < m; ++step) {
            int id = order[step];
            int loss = remove(f, s, t, id);
            CHECK(loss == best[step] - best[step + 1] && remove(f, s, t, id) == 0);
            edges[id - 1][2] = 0;
            CHECK(net.head == f.head && f.edge_count() == m);
            vector<i128> d(n + 1);
            for (int i = 1; i <= m; ++i) {
                auto [u, v, cap, x] = f.edge(i);
                CHECK((array<int, 3>{u, v, cap} == edges[i - 1]));
                CHECK(0 <= x && x <= cap);
                d[u] += x;
                d[v] -= x;
                for (int j : {2 * i, 2 * i + 1}) CHECK(f.arc[j].next == net.arc[j].next);
            }
            d[s] -= best[step + 1];
            d[t] += best[step + 1];
            for (i128 x : d) CHECK(!x);
            CHECK(!f.min_cut(s)[t]);
        }
    };
    run(remove_flow_edge);
}
void test() {
    // 两端缺口分别为 1 和 2，损失取小值，回退按各自缺口。
    {
        Dinic f(4);
        int a = f.add_edge(1, 2, 2), b = f.add_edge(2, 3, 2), c = f.add_edge(3, 4, 2);
        CHECK(f.max_flow(1, 4) == 2);
        int e = f.add_edge(2, 4, 1);
        CHECK(remove_flow_edge(f, 1, 4, b) == 1);
        CHECK(f.edge(a).flow == 1 && f.edge(b).capacity == 0 && f.edge(c).flow == 0);
        CHECK(f.edge(e).flow == 1 && f.max_flow(1, 4) == 0);
    }
    // 同一个正流链，分别靠绕源、绕汇补回。平行死路会耗尽局部扫描预算。
    for (bool side : {false, true})
        for (int x : {1LL, 2LL, 3LL, LLONG_MAX}) {
            Dinic f(5);
            auto use = [&](int a, int b) {
                int id = f.add_edge(a, b, x);
                swap(f.arc[2 * id].cap, f.arc[2 * id + 1].cap);
            };
            use(1, 2);
            use(3, 5);
            use(2, 3);
            f.add_edge(side ? 1 : 2, side ? 3 : 5, 1);
            for (int k = 0; k < 4; ++k) f.add_edge(2, 4, 1);
            if (x > 1) f.add_edge(2, 3, 1);
            auto old = f;
            int left = 1 + (x > 1);
            CHECK(remove_flow_edge(f, 1, 5, 3) == x - left);
            CHECK(f.head == old.head && !f.min_cut(1)[5] && f.edge(3).capacity == 0);
            vector<i128> net(6);
            for (int i = 1; i <= f.edge_count(); ++i) {
                auto [u, v, c, y] = f.edge(i);
                CHECK(u == old.edge(i).from && v == old.edge(i).to);
                CHECK(c == (i == 3 ? 0 : old.edge(i).capacity) && 0 <= y && y <= c);
                net[u] += y;
                net[v] -= y;
            }
            net[1] -= left;
            net[5] += left;
            for (auto z : net) CHECK(z == 0);
        }
    // 多条内部增广路，逐弧核对容量与恢复后的表头。
    for (int mode : {0, 1, 2}) {
        int k = 16000, n = k + 6;
        Dinic f(n);
        int cap = mode == 2 ? LLONG_MAX : k;
        f.add_edge(1, 2, cap);
        f.add_edge(3, n, cap);
        if (!mode) {
            for (int i = 1; i <= k; ++i) f.add_edge(2, 4, 1);
            f.add_edge(4, 3, k);
        } else {
            for (int i = 1; i <= k; ++i) {
                f.add_edge(2, 4 + i, 1);
                f.add_edge(4 + i, 3, 1);
            }
        }
        int id = f.add_edge(2, 3, cap);
        CHECK(f.max_flow(1, n, cap) == cap && f.edge(id).flow == cap);
        auto before = f.head;
        CHECK(remove_flow_edge(f, 1, n, id) == cap - k);
        CHECK(f.head == before && f.edge(1).flow == k && f.edge(2).flow == k);
        CHECK(!f.min_cut(1)[n]);
        CHECK(remove_flow_edge(f, 1, n, id) == 0 && before == f.head);
    }

    stress("bounded_hoffman", bounds);
    stress("rollback_circulations", erase_edges);
}
