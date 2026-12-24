#include "tests/test.hpp"
#include "algo/linear_algebra/xor_basis.hpp"
#include "algo/linear_algebra/xor_walk.hpp"
#include "algo/linear_algebra/range_xor.hpp"
#include "algo/linear_algebra/wide_xor_basis.hpp"
using Edge = tuple<int, int, u64>;
constexpr u64 U = ~0ULL;
constexpr u128 total = u128(1) << 64;
static u64 word(mt19937_64& g) {
    u64 pool[] = {0, 1, U, 1ULL << 63, U >> 1, g(), g(), g() % 32, g() % 256};
    return pool[g() % size(pool)];
}
static vector<u64> all_values(const vector<u64>& a, int l, int r) {
    vector<u64> v{0};
    for (int i = l; i <= r; i++) {
        int n = v.size();
        for (int j = 0; j < n; j++) v.push_back(v[j] ^ a[i]);
    }
    return v;
}
static void basis_cases(mt19937_64& g) {
    int n = g() % 11;
    vector<u64> a(n + 1);
    for (auto& x : a) x = word(g);
    u64 seed = g();
    record_case(a, seed);
    vector<u64> answers = all_values(a, 1, n);
    ranges::sort(answers);
    answers.erase(unique(answers.begin(), answers.end()), answers.end());
    int rank = countr_zero(u64(answers.size()));
    u64 best = 0;
    for (auto x : answers) best = max(best, x ^ seed);
    auto solve = [&]<class B>() {
        B b;
        CHECK(!b.min_xor() && b.kth(1, true) == 0);
        for (int i = 1; i <= n; i++) {
            bool old = b.contains(a[i]);
            CHECK(b.insert(a[i]) != old);
        }
        CHECK(b.rank == rank && b.dependent == (rank < n));
        CHECK(b.max_xor(seed) == best && b.max_xor() == answers.back());
        CHECK(b.contains(seed) == ranges::binary_search(answers, seed));
        for (bool empty : {false, true}) {
            int skip = !empty && n == rank;
            CHECK(!b.kth(0, empty) && !b.kth(total + 1, empty));
            for (int i = skip; i < ssize(answers); i++)
                CHECK(b.kth(i + 1 - skip, empty) == answers[i]);
            CHECK(!b.kth(answers.size() + 1 - skip, empty));
        }
        CHECK(b.min_xor() == b.kth(1));
    };
    solve.template operator()<XorBasis>();
}
static void walk_cases(mt19937_64& g) {
    int n = 1 + g() % 9, m = g() % 14, s = 1 + g() % n, t = 1 + g() % n;
    vector<Edge> e;
    vector<int> reach(n + 1);
    for (int i = 1; i <= n; i++) reach[i] = 1LL << i;
    for (int i = 0; i < m; i++) {
        int u = 1 + g() % n, v = 1 + g() % n;
        e.emplace_back(u, v, word(g));
        reach[u] |= 1LL << v;
        reach[v] |= 1LL << u;
    }
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            if (reach[i] >> k & 1) reach[i] |= reach[k];
    record_case(n, s, t, e);
    vector<Edge> inside;
    for (auto x : e)
        if (reach[s] >> get<0>(x) & 1) inside.push_back(x);
    optional<u64> expected;
    int parity = 0, need = (1LL << s) ^ (1LL << t);
    u64 value = 0;
    // 指定奇数次经过的边。源块内补双份连通边即可走欧拉迹。
    for (int z = 0; z < (1LL << inside.size()); z++) {
        if (z) {
            auto [u, v, w] = inside[countr_zero(u64(z))];
            parity ^= (1LL << u) ^ (1LL << v);
            value ^= w;
        }
        if (parity == need && (!expected || value > *expected)) expected = value;
    }
    auto check = [&](auto fn) { CHECK(fn(n, e, s, t) == expected); };
    check(max_xor_walk);
}
static void query_cases(mt19937_64& g) {
    int n = 1 + g() % 12, m = g() % 18;
    vector<u64> a(n + 1), expected;
    for (auto& x : a) x = word(g);
    vector<pair<int, int>> q;
    for (int i = 0; i < m; i++) {
        int l = 1 + g() % n, r = 1 + g() % n;
        if (l > r) swap(l, r);
        q.emplace_back(l, r);
        expected.push_back(ranges::max(all_values(a, l, r)));
    }
    record_case(a, q);
    auto check = [&](auto fn) { CHECK(fn(a, q) == expected); };
    check(range_xor_max);
}
static void wide_cases(mt19937_64& g) {
    int bits = g() % 261, n = g() % 9, w = (bits + 63) / 64;
    vector a(n, vector<u64>(w));
    for (auto& row : a)
        for (auto& x : row) x = word(g);
    record_case(bits, a);
    using Words = array<u64, 5>;
    vector<Words> masks{{}};
    vector<int> fresh;
    for (auto& row : a) {
        Words x{};
        for (int j = 0; j < bits; j++)
            if (row[j / 64] >> (j % 64) & 1) x[4 - j / 64] |= 1ULL << (j % 64);
        fresh.push_back(ranges::find(masks, x) == masks.end());
        int m = masks.size();
        for (int i = 0; i < m; i++) {
            Words z = masks[i];
            for (int k = 0; k < 5; k++) z[k] ^= x[k];
            masks.push_back(z);
        }
    }
    auto expected = ranges::max(masks);
    auto solve = [&]<class B>() {
        B b(bits);
        for (int i = 0; i < n; i++) CHECK(b.insert(a[i]) == bool(fresh[i]));
        CHECK(b.rank == ranges::count(fresh, 1));
        auto val = b.max_xor();
        CHECK(ssize(val) == w);
        for (int i = 0; i < w; i++) CHECK(val[i] == expected[4 - i]);
        bool thrown = false;
        try {
            b.insert(vector<u64>(w + 1));
        } catch (const invalid_argument&) {
            thrown = true;
        }
        CHECK(thrown && b.max_xor() == val);
    };
    solve.template operator()<WideXorBasis>();
}
void test() {
    auto full = []<class B>() {
        B b;
        for (int i = 63; i >= 0; i--) CHECK(b.insert((U >> (63 - i))));
        CHECK(b.kth(total - 1) == U && !b.kth(total) && b.kth(total, true) == U);
        CHECK(!b.insert(U) && b.kth(total) == U && !b.kth(total + 1));
    };
    full.template operator()<XorBasis>();
    stress("linear_xor_order", basis_cases);
    stress("linear_walk_parity", walk_cases);
    stress("linear_range_all", query_cases);
    stress("linear_wide_padding", wide_cases);
}
