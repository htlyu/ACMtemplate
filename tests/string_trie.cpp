#include "tests/test.hpp"
#include "algo/string/trie.hpp"
#include "algo/tree/hld.hpp"
#include "algo/string/carry_trie.hpp"
#include "algo/string/neighborhood_xor.hpp"
#include "algo/string/persistent_trie.hpp"
#include "algo/string/subtree_distance_xor.hpp"
#include "algo/string/xor_trie.hpp"

void test_dynamic(mt19937_64& rng) {
    int bits = rnd(rng, 1, 7);
    XorTrie t(bits);
    multiset<u64> values;
    auto mask = (1ULL << bits) - 1;
    ostringstream ops;
    for (int i = 0; i < 45; ++i) {
        u64 x = rng() & mask;
        if (rng() % 2 == 0) {
            t.add(x);
            values.insert(x);
            ops << '+' << x << ' ';
        } else {
            auto it = values.find(x);
            CHECK(t.add(x, -1) == (it != values.end()));
            if (it != values.end()) values.erase(it);
            ops << '-' << x << ' ';
        }
        CHECK(t.count(x) == static_cast<int>(values.count(x)));
        u64 q = rng() & mask;
        optional<u64> best;
        for (u64 v : values)
            if (!best || (v ^ q) > *best) best = v ^ q;
        CHECK(t.max_xor(q) == best);
    }
    record_case(bits, ops.str());
    u64 ans = ULLONG_MAX;
    for (u64 q = 0; q <= mask; ++q) {
        u64 best = 0;
        for (u64 v : values) best = max(best, v ^ q);
        ans = min(ans, best);
    }
    CHECK(t.minimax() == ans);
}

void test_persistent(mt19937_64& rng) {
    int bits = rng() % 2 ? 64 : rnd(rng, 1, 10);
    int n = rnd(rng, 1, 40);
    PersistentTrie t(bits, rng() % 2 ? n : 0);
    vector<u64> a(1);
    ostringstream trace;
    for (int i = 1; i <= n; ++i) {
        u64 v = rng() >> (64 - bits);
        if (i > 1 && rng() % 2) v = a[rnd(rng, 1, i - 1)];
        trace << v << ' ';
        a.push_back(v);
        t.append(v);
    }
    record_case(bits, trace.str());
    for (int i = 0; i < 50; ++i) {
        int l = rnd(rng, 1, n), r = rnd(rng, l, n);
        u64 x = rng() % 2 ? a[rnd(rng, 1, n)] : rng() >> (64 - bits);
        u64 best = 0;
        int count = 0;
        for (int j = l; j <= r; ++j) {
            best = max(best, x ^ a[j]);
            count += x == a[j];
        }
        CHECK(t.max_xor(l, r, x) == best);
        CHECK(t.count(l, r, x) == count);
    }
}

template <int Bits> void test_carry(mt19937_64& rng) {
    CarryTrie<Bits> t;
    vector<int> root(4);
    vector<multiset<u64>> values(4);
    for (int op = 0; op < 50; ++op) {
        int i = rnd(rng, 1, 3);
        u64 x = rng() & t.mask;
        if (!values[i].empty() && rng() % 2) x = *values[i].begin();
        switch (rng() % 5) {
            case 0:
            case 1:
                t.insert(root[i], x);
                values[i].insert(x);
                break;
            case 2: {
                auto it = values[i].find(x);
                CHECK(t.erase(root[i], x) == (it != values[i].end()));
                if (it != values[i].end()) values[i].erase(it);
                break;
            }
            case 3: {
                t.increment(root[i]);
                multiset<u64> next;
                for (u64 y : values[i]) next.insert((y + 1) & t.mask);
                values[i].swap(next);
                break;
            }
            default: {
                int j = i % 3 + 1;
                t.merge(root[i], root[j]);
                values[i].merge(values[j]);
                CHECK(root[j] == 0);
                break;
            }
        }
        for (int j = 1; j <= 3; ++j) {
            u64 sum = 0;
            for (u64 y : values[j]) sum ^= y;
            CHECK(t.sum(root[j]) == sum);
            CHECK(t.count(root[j], x) == static_cast<int>(values[j].count(x)));
        }
    }
}

template <int Bits> void test_tree(mt19937_64& rng) {
    int n = rnd(rng, 1, 25), root = rnd(rng, 1, n);
    vector<vector<int>> g(n + 1);
    vector<u64> a(n + 1);
    constexpr u64 mask = CarryTrie<Bits>::mask;
    for (int i = 2; i <= n; ++i) {
        int p = rnd(rng, 1, i - 1);
        g[i].push_back(p);
        g[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i) a[i] = rng() % 3 ? rng() & mask : mask;
    Hld h(g, root);
    auto sums = subtree_distance_xor<Bits>(h.parent, a);
    vector<u64> want(n + 1);
    for (int i = 1; i <= n; ++i) {
        u64 val = a[i];
        for (int u = i; u; u = h.parent[u]) {
            want[u] ^= val;
            val = (val + 1) & mask;
        }
    }
    CHECK(sums == want);
    NeighborhoodXor<Bits> tr(g, a, root);
    for (int i = 0; i < 40; ++i) {
        int u = rnd(rng, 1, n);
        if (rng() % 2) {
            tr.increment_neighbors(u);
            for (int v : g[u]) a[v] = (a[v] + 1) & mask;
        } else {
            u64 delta = rng();
            tr.add(u, delta);
            a[u] = (a[u] + delta) & mask;
        }
        for (int x = 1; x <= n; ++x) {
            u64 sum = 0;
            for (int v : g[x]) sum ^= a[v];
            CHECK(tr.query(x) == sum && tr.value(x) == a[x]);
        }
    }
}

void test() {
    {
        // 梳状树。每个主链点的叶子成对等权，在任意祖先处贡献都抵消。
        int m = 512;
        vector<vector<int>> g(17 * m + 1);
        vector<u64> a(g.size());
        for (int i = 1; i <= m; ++i) {
            if (i != m) g[i].push_back(i + 1);
            for (int j = 0; j < 16; ++j) {
                int leaf = m + 16 * (i - 1) + j + 1;
                a[leaf] = i + j / 2;
                g[i].push_back(leaf);
            }
        }
        auto ans = subtree_distance_xor<32>(Hld(g).parent, a);
        u64 expected = 0;
        for (int i = m; i; --i) {
            expected ^= m - i;
            CHECK(ans[i] == expected);
        }
        for (int i = m + 1; i < ssize(a); ++i) CHECK(ans[i] == a[i]);
    }
    PersistentTrie t;
    CHECK(!t.max_xor(1, 0, 0));
    t.append(9);
    t.append(9);
    t.append(1ULL << 63);
    t.append(9);
    CHECK(t.count(1, 4, 9) == 3 && t.count(2, 2, 9) == 1);
    CHECK(t.max_xor(2, 2, 8) == 1);
    CHECK(t.max_xor(2, 4, 9) == (1ULL << 63) + 9);
    XorTrie dynamic;
    CHECK(!dynamic.max_xor(0) && !dynamic.add(0, -1));
    dynamic.add(ULLONG_MAX);
    dynamic.add(0);
    CHECK(dynamic.max_xor(0) == ULLONG_MAX);
    CHECK(dynamic.minimax() == (1ULL << 63));
    CarryTrie<32> carry;
    int root = 0;
    carry.insert(root, UINT32_MAX);
    carry.increment(root);
    CHECK(carry.count(root, 0) == 1 && carry.sum(root) == 0);
    for (int i = 0; i < 10000; ++i) {
        CHECK(carry.erase(root, i));
        carry.insert(root, i + 1);
    }
    CHECK(carry.tr.size() == 2);
    stress("xor_trie_minimax", test_dynamic);
    stress("persistent_trie", test_persistent);
    stress("carry_trie", test_carry<6>);
    stress("carry_trie_64", test_carry<64>);
    stress("tree_xor", test_tree<5>);
    stress("tree_xor_64", test_tree<64>);
}
