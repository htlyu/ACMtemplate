#include "tests/test.hpp"
#include "algo/misc/ordered_bag.hpp"
#include "algo/misc/pbds.hpp"
#include "algo/misc/bitset_closure.hpp"
#include "algo/misc/random_data.hpp"

void test() {
    OrderedBag bag;
    CHECK(!bag.kth(1) && !bag.predecessor(0) && !bag.successor(0));
    bag.insert(LLONG_MIN);
    bag.insert(LLONG_MAX);
    CHECK(!bag.erase(0) && !bag.kth(0));
    CHECK(bag.predecessor(LLONG_MAX) == LLONG_MIN);
    CHECK(bag.successor(LLONG_MIN) == LLONG_MAX);
    CHECK(!bag.successor(LLONG_MAX) && !bag.predecessor(LLONG_MIN));
    {
        OrderedBag t;
        t.id = ULLONG_MAX - 4;
        t.insert(LLONG_MIN);
        t.insert(LLONG_MAX);
        t.insert(LLONG_MIN);
        t.insert(0);
        CHECK(t.rank(0) == 3 && t.rank(LLONG_MAX) == 4);
        CHECK(!t.kth(LLONG_MIN) && !t.kth(-1) && !t.kth(LLONG_MAX));
        CHECK(t.predecessor(LLONG_MAX) == 0 && t.successor(LLONG_MIN) == 0);
        CHECK(t.erase(LLONG_MIN) && t.kth(1) == LLONG_MIN && t.kth(2) == 0);
        CHECK(t.erase(LLONG_MIN) && !t.erase(LLONG_MIN) && !t.predecessor(0));
    }
    {
        PbdsMap t(SaltedHash{20261224});
        auto key = [](int i) { return int64_t(u64(i) << 32); };
        for (int i = 0; i < 900; i++) t[key(i)] = i;
        for (int i = 0; i < 41000; ++i) {
            CHECK(t.erase(key(i)));
            t[key(i + 900)] = i + 900;
            CHECK(t.size() == 900 && t.find(key(i)) == t.end());
        }
        auto copy = t;
        t.clear();
        CHECK(t.empty() && copy.size() == 900);
        for (int i = 41000; i < 41900; ++i)
            CHECK(copy.find(key(i)) != copy.end() && copy[key(i)] == i);
    }
    stress("pbds", [](mt19937_64& rng) {
        OrderedBag bag;
        PbdsMap hash;
        multiset<int> values;
        for (int i = 0; i < 100; ++i) {
            int x = rnd(rng, -12, 12);
            if (rng() & 1) {
                bag.insert(x);
                ++hash[x];
                values.insert(x);
            } else {
                auto it = values.find(x);
                CHECK(bag.erase(x) == (it != values.end()));
                if (it != values.end()) {
                    --hash[x];
                    values.erase(it);
                }
            }
            CHECK(hash[x] == static_cast<int>(values.count(x)));
            auto lo = values.lower_bound(x), hi = values.upper_bound(x);
            CHECK(bag.rank(x) == distance(values.begin(), lo) + 1);
            optional<int> pred, succ;
            if (lo != values.begin()) pred = *prev(lo);
            if (hi != values.end()) succ = *hi;
            CHECK(bag.predecessor(x) == pred && bag.successor(x) == succ);
            int k = rnd(rng, 1, ssize(values) + 1);
            if (k > ssize(values))
                CHECK(!bag.kth(k));
            else
                CHECK(bag.kth(k) == *next(values.begin(), k - 1));
        }
    });

    CHECK(RandomData(1).graph(0, 0).empty());
    for (auto [n, m] : vector<pair<int, int>>{{2, 3}, {5, 1}, {0, 0}}) {
        try {
            RandomData(1).graph(n, m, true);
            CHECK(false);
        } catch (const invalid_argument&) {
        }
    }
    stress("random_data", [](mt19937_64& rng) {
        u64 seed = rng();
        RandomData gen(seed), copy(seed);
        int n = rnd(rng, 1, 30);
        auto a = gen.sequence(n, -5, 8);
        CHECK(a == copy.sequence(n, -5, 8) && ssize(a) == n + 1);
        for (int i = 1; i <= n; ++i) CHECK(a[i] >= -5 && a[i] <= 8);
        for (int type = 0; type < 3; ++type) {
            int m = type == 0 ? n - 1 : rnd(rng, type == 1 ? n - 1 : 0, n * (n - 1) / 2);
            auto edges = type == 0 ? gen.tree(n) : gen.graph(n, m, type == 1);
            auto weights = gen.weighted(edges, 0, 100);
            CHECK(ssize(edges) == m && ssize(weights) == m);
            set<pair<int, int>> distinct;
            vector<vector<int>> g(n + 1);
            for (auto [x, y, w] : weights) {
                CHECK(1 <= x && x <= n && 1 <= y && y <= n && x != y);
                CHECK(w >= 0 && w <= 100);
                CHECK(distinct.insert(minmax(x, y)).second);
                g[x].push_back(y);
                g[y].push_back(x);
            }
            if (type == 2) continue;
            vector<int> q{1};
            vector<bool> vis(n + 1);
            vis[1] = true;
            for (int i = 0; i < ssize(q); ++i)
                for (int v : g[q[i]])
                    if (!vis[v]) vis[v] = true, q.push_back(v);
            CHECK(ssize(q) == n);
        }
    });
    {
        auto empty = bitset_closure<0>({});
        CHECK(empty.size() == 1 && empty[0].none());
        CHECK(bitset_closure<0>({{}}) == empty);
        bool threw = false;
        try {
            bitset_closure<1>({{}, {}, {}});
        } catch (const length_error&) {
            threw = true;
        }
        CHECK(threw);
        int n = 8193;
        vector<vector<int>> g(n + 1);
        for (int i = 1; i < n; i++) g[i] = {i, i + 1, i + 1};
        auto a = bitset_closure<8193>(g);
        CHECK(a[0].none());
        for (int i = 1; i <= n; ++i) {
            CHECK(ssize(a) == n + 1 && !a[i][0] && a[i][i] && a[i][n]);
            CHECK(a[i].count() == size_t(n + 1 - i));
        }
        g[n].push_back(1);
        auto b = bitset_closure<8193>(g);
        for (int i = 1; i <= n; ++i) CHECK(b[i] == a[1]);
        CHECK(a[n].count() == 1);
    }
    {
        // 多个分量有相同的外部后继，未出栈的兄弟指回祖先。
        vector<vector<int>> g = {{},     {2, 3, 6}, {1, 4}, {2, 5}, {7, 8},
                                 {8, 7}, {7, 8},    {8},    {}};
        auto a = bitset_closure<64>(g);
        CHECK(a[1] == a[2] && a[2] == a[3] && a[1].count() == 8);
        for (int i : {4, 5, 6}) CHECK(a[i].count() == 3 && a[i][i] && a[i][7] && a[i][8]);
    }
    stress("bitset_closure", [](mt19937_64& rng) {
        int n = rnd(rng, 1, 70);
        vector<vector<int>> g(n + 1);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                if (rng() % 20 == 0) g[i].push_back(j);
        auto reach = bitset_closure<70>(g);
        for (int start = 1; start <= n; ++start) {
            vector<int> q{start};
            vector<bool> vis(n + 1);
            vis[start] = true;
            for (int i = 0; i < ssize(q); ++i)
                for (int v : g[q[i]])
                    if (!vis[v]) vis[v] = true, q.push_back(v);
            CHECK(reach[start].count() == q.size());
            for (int v : q) CHECK(reach[start].test(v));
        }
    });
}
