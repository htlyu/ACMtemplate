#include "tests/test.hpp"
#include "algo/data_structure/frequency_forest.hpp"

// 历史根可以分叉、重复合并。朴素模型保留每一版的正频次表。
using Bag = map<int, int>;
template <bool persistent> void check_sparse(mt19937_64& rng, bool with_sum) {
    int n = rnd(rng, 0, 2) ? LLONG_MAX : rnd(rng, 1, 36);
    vector<int> xs{1, n};
    if (n == LLONG_MAX) {
        for (int k : {0, 1, 30, 31, 32, 61, 62})
            for (int j = -1; j <= 1; ++j)
                if ((1LL << k) + j > 0) xs.push_back((1LL << k) + j);
        xs.push_back(n - 1);
        xs.push_back(n - 2);
    }
    auto coord = [&]() {
        return rnd(rng, 0, 3) ? xs[rnd(rng, 0, xs.size() - 1)] : rnd(rng, 1, n);
    };
    record_case(n, with_sum, persistent);
    FrequencyForest<persistent> f(n, with_sum);
    struct Group {
        int root = 0;
        Bag a;
    };
    vector<Group> g(5);
    auto check = [&](const Group& z) {
        int l = coord(), r = coord();
        if (l > r) swap(l, r);
        int tot = 0, highest = 0, last = 0;
        i128 s = 0;
        array<int, 3> query{};
        auto it = z.a.begin();
        f.for_each(z.root, [&](int x, int c) {
            CHECK(it != z.a.end() && it->first == x && it->second == c);
            ++it;
        });
        CHECK(it == z.a.end());
        for (auto [x, c] : z.a) {
            tot += c;
            if (c > highest) s = 0, highest = c;
            if (c == highest) s += x, last = x;
            if (x < l || x > r) continue;
            query[0] += c;
            if (c > query[1]) query[1] = c, query[2] = x;
        }
        CHECK(f.total(z.root) == tot);
        CHECK(f.mode_key(z.root) == last);
        int first = 0;
        for (auto [x, c] : z.a)
            if (c == highest) {
                first = x;
                break;
            }
        CHECK(f.mode_key(z.root, false) == first);
        if (with_sum && s <= LLONG_MAX)
            CHECK(f.mode(z.root) == pair<int, int>{highest, (int)s});
        CHECK(f.query(z.root, l, r) == query);
    };
    auto pick = [&]() { return rnd(rng, 0, g.size() - 1); };
    for (int t = 0; t < 100; ++t) {
        int i = pick(), j = pick(), op = rnd(rng, 0, 9);
        if (!persistent && i == j) j = (j + 1) % g.size();
        auto a = g[i], b = g[j];
        if (op <= 3) {
            int x = coord();
            if (!a.a.empty() && rnd(rng, 0, 1))
                x = next(a.a.begin(), rnd(rng, 0, a.a.size() - 1))->first;
            int d = rnd(rng, -a.a[x], 7);
            if (op == 0) d = -a.a[x];
            a.root = f.add(a.root, x, d);
            if (!d) CHECK(a.root == g[i].root);
            if (!(a.a[x] += d)) a.a.erase(x);
        } else if (op <= 6) {
            int l = coord(), r = coord();
            if (l > r) swap(l, r);
            if (op == 4) l = r;
            auto [left, right] = f.split(a.root, l, r);
            a.root = left;
            Bag cut;
            for (auto it = a.a.lower_bound(l); it != a.a.end() && it->first <= r;) {
                cut.insert(*it);
                it = a.a.erase(it);
            }
            check({right, cut});
            b.root = f.merge(b.root, right);
            for (auto [x, c] : cut) b.a[x] += c;
        } else {
            b.root = f.merge(a.root, b.root);
            for (auto [x, c] : a.a) b.a[x] += c;
            a = {};
        }
        check(a);
        check(b);
        if constexpr (persistent) {
            g.push_back(move(a));
            g.push_back(move(b));
            check(g[pick()]);
        } else {
            g[i] = move(a);
            g[j] = move(b);
        }
    }
    for (auto& z : g) check(z);
}
namespace visitor {
struct Tick {
    vector<int>& seen;
    int k = 0;
    void operator()(int& x, const int32_t& c) {
        CHECK(c == 1);
        seen.push_back(++k);
        x = 0;
    }
};
// 误用未限定的 ref 会在每层复制回调。
Tick ref(Tick& h) {
    return h;
}
} // namespace visitor
void test() {
    {
        constexpr int n = 1000000000000000000LL;
        FrequencyForest<true> f(n, false);
        int p = 0;
        for (int v : {1LL, n / 2, n / 2 + 1, n - 1, n}) p = f.add(p, v);
        vector<int> seen;
        f.for_each(p, visitor::Tick{seen});
        CHECK(seen == vector<int>({1, 2, 3, 4, 5}));
        CHECK(f.query(p, n + 1, LLONG_MAX) == array<int, 3>{});
        CHECK(f.query(p, LLONG_MIN, n) == array<int, 3>{5, 1, 1});
        auto [a, b] = f.split(p, n / 2 + 1, n - 1);
        CHECK(f.total(a) == 3 && f.total(b) == 2 && f.total(p) == 5);
        CHECK(f.mode_key(b) == n - 1 && f.mode_key(p) == n);
        int x = (1LL << 57);
        CHECK(f.key(0) < f.key(1));
        FrequencyForest<true> full(LLONG_MAX, false);
        for (int i = 1; i <= 31; i++) {
            int y = i * x;
            CHECK(full.key(y - 1) < full.key(y) && full.key(y) < full.key(y + 1));
            y = LLONG_MAX - y;
            CHECK(full.key(y - 1) < full.key(y) && full.key(y) < full.key(y + 1));
        }
    }
    FrequencyForest<> f(LLONG_MAX);
    int p = f.add(0, 1, 2);
    for (int i = 0; i < 3; ++i) {
        p = f.add(p, LLONG_MAX - i);
        CHECK(f.mode(p) == pair<int, int>{2, 1});
    }
    FrequencyForest<> z(INT32_MAX);
    int lo = z.add(0, 1), hi = z.add(0, INT32_MAX);
    CHECK(lo == -1 && hi == -INT32_MAX && z.tr.size() == 1);
    int both = z.merge(lo, hi);
    CHECK(z.tr.size() == 2 && z.mode(both) == pair<int, int>{1, 1LL + INT32_MAX});
    auto [den, cut] = z.split(both, 2, INT32_MAX);
    CHECK(den == lo && cut == hi && z.tr.size() == 2);
    both = z.merge(den, cut);
    CHECK(z.tr.size() == 2 && z.query(both, 0, LLONG_MAX) == array<int, 3>{2, 1, 1});
    CHECK(f.mode(p) == pair<int, int>{2, 1});
    int q = f.add(0, 1, INT32_MAX);
    for (int i = 0; i < 2; ++i) {
        bool caught = false;
        try {
            if (i)
                f.merge(q, p);
            else
                f.add(q, 1);
        } catch (const overflow_error&) {
            caught = true;
        }
        CHECK(caught && f.total(p) == 5 && f.total(q) == INT32_MAX);
    }
    q = f.add(q, 1, -INT32_MAX);
    CHECK(!q);
    stress("frequency_sparse_move",
           [](auto& rng) { check_sparse<false>(rng, rnd(rng, 0, 1)); });
    stress("frequency_sparse_branch",
           [](auto& rng) { check_sparse<true>(rng, rnd(rng, 0, 1)); });
}
