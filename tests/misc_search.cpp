#include "tests/test.hpp"
#include "algo/misc/kth_smallest.hpp"
#include "algo/misc/inversions.hpp"
#include "algo/misc/fractional.hpp"
#include "algo/misc/ratio_route.hpp"
#include "algo/misc/ternary_search.hpp"
#include "algo/misc/argmin_int.hpp"
#include "algo/misc/subset_count.hpp"
#include "algo/misc/merge_intervals.hpp"

using V = vector<int>;
using E = vector<pair<int, int>>;
constexpr int L = LLONG_MIN, H = LLONG_MAX;
using Real = long double;
int value(mt19937_64& g) {
    int pool[] = {
        L,   H,         L + 1,        H - 1,        0,           0, 1, -1, 2, -2, 77,
        -77, 1LL << 32, -(1LL << 32), int64_t(g()), int64_t(g())};
    return pool[g() % size(pool)];
}
void selection(mt19937_64& g) {
    int n = 1 + g() % 59, l = 1 + g() % n, r = l + g() % (n - l + 1),
        k = 1 + g() % (r - l + 1);
    V a(n + 1);
    for (int& x : a) x = value(g);
    record_case(a, l, r, k);
    V sorted = a;
    sort(sorted.begin() + l, sorted.begin() + r + 1);
    auto solve = [&](auto fn) {
        auto b = a;
        auto z = fn(b, l, r, k);
        assert(z);
        int p = l + k - 1;
        CHECK(*z == sorted[p] && b[p] == *z);
        for (int j = l; j <= r; ++j) CHECK(j < p ? b[j] <= *z : b[j] >= *z);
        sort(b.begin() + l, b.begin() + r + 1);
        CHECK(b == sorted);
        CHECK(!fn(b, H, L, 1) && !fn(b, 0, r, 1) && !fn(b, l, H, 1) && !fn(b, l, r, L) &&
              !fn(b, l, r, H));
        CHECK(b == sorted);
    };
    solve(kth_smallest);
}
void inversions(mt19937_64& g) {
    int n = g() % 65;
    V a(n + 1);
    for (int& x : a) x = value(g);
    record_case(a);
    int inv = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j) inv += a[i] > a[j];
    V sorted = a;
    sort(sorted.begin() + 1, sorted.end());
    auto solve = [&](auto fn) {
        auto b = a;
        CHECK(fn(b) == inv && b == sorted);
        CHECK(fn(b) == 0 && b == sorted);
    };
    solve(count_inversions);
}
// 按整数商和余数比较两分数。倒过来时交换左右。
bool greater_ratio(i128 a, i128 b, i128 c, i128 d) {
    for (;;) {
        i128 x = a / b, y = c / d, p = a % b, q = c % d;
        if (p < 0) --x, p += b;
        if (q < 0) --y, q += d;
        if (x != y) return x > y;
        if (!p || !q) return p > q;
        a = d;
        c = b;
        b = q;
        d = p;
    }
}
bool close_score(Real a, Real b) {
    return a == b ||
           abs(a - b) <= 256 * numeric_limits<Real>::epsilon() * max(abs(a), abs(b));
}
void exact_ratio(mt19937_64& g) {
    int n = 1 + g() % 11, k = 1 + g() % n;
    E a(n);
    for (auto& [x, y] : a) {
        x = value(g);
        y = g() % 2 ? 1 + g() % 100 : 1 + g() % H;
    }
    record_case(a, k);
    i128 p = 0, q = 0;
    for (int s = 1; s < 1LL << n; ++s)
        if (popcount(u64(s)) == k) {
            i128 x = 0, y = 0;
            for (int j = 0; j < n; ++j)
                if (s >> j & 1) x += a[j].first, y += a[j].second;
            if (!q || greater_ratio(x, y, p, q)) p = x, q = y;
        }
    auto solve = [&](auto fn) { CHECK(close_score(fn(a, k), Real(p) / q)); };
    solve(max_ratio);
}
Real path_value(const V& x, const V& b, int len, const V& path) {
    i128 q = 0;
    Real p = 0;
    int last = 0;
    for (int i : path) {
        CHECK(i > last && i < ssize(x));
        p += sqrtl(abs((i128)x[i] - x[last] - len));
        q += b[i];
        last = i;
    }
    CHECK(last + 1 == ssize(x));
    return p / q;
}
void route(mt19937_64& g) {
    int n = 1 + g() % 10, len = value(g);
    V x(n + 1), b(n + 1);
    for (int i = 0; i <= n; ++i) {
        x[i] = value(g);
        b[i] = g() % 3 ? 1 + g() % 52 : 1 + g() % H;
    }
    record_case(x, b, len);
    Real best = numeric_limits<Real>::infinity();
    for (int s = 0; s < 1LL << (n - 1); ++s) {
        V path;
        for (int i = 1; i < n; ++i)
            if (s >> (i - 1) & 1) path.push_back(i);
        path.push_back(n);
        best = min(best, path_value(x, b, len, path));
    }
    auto solve = [&](auto fn) {
        auto [q, path] = fn(x, b, len);
        CHECK(close_score(q, best));
        CHECK(close_score(q, path_value(x, b, len, path)));
    };
    solve(min_ratio_route);
}
void peaks(mt19937_64& g) {
    int p = value(g), q = g() % 2 ? p : value(g), l = value(g),
        r = g() % 2 ? value(g) : p;
    if (p > q) swap(p, q);
    if (l > r) swap(l, r);
    int a = 1 + g() % 100, b = 1 + g() % 100;
    record_case(l, r, p, q, a, b);
    auto cost = [&](int x) {
        CHECK(l <= x && x <= r);
        return x < p ? ((i128)p - x) * a : x > q ? ((i128)x - q) * b : 0;
    };
    auto exact = [&](auto fn) { CHECK(fn(l, r, cost) == clamp(p, l, r)); };
    exact([](int x, int y, auto f) { return argmin_int(x, y, f); });
    Real x0 = int64_t(g() % 10000) - 5000.5L, y0 = x0 + g() % 10001;
    Real c = x0 - 1300 + Real(g() % 10000) / 7, d = c + (g() % 2 ? g() % 301 : 0);
    record_case(x0, y0, c, d);
    auto f = [&](Real x) {
        CHECK(x0 <= x && x <= y0);
        return x < c ? (x - c) * a : x > d ? (d - x) * b : 0;
    };
    auto approx = [&](auto fn) {
        Real z = fn(x0, y0, f);
        CHECK(z >= clamp(c, x0, y0) - 1e-11L && z <= clamp(d, x0, y0) + 1e-11L);
    };
    approx([](Real x, Real y, auto f) { return argmax_real(x, y, f); });
}
void count_sets(mt19937_64& g) {
    int n = g() % 15, t = value(g);
    V a(n + 1);
    for (int& x : a) x = value(g);
    record_case(a, t);
    int expected = 0;
    i128 sum = 0;
    for (int j = 0; j < 1LL << n; ++j) {
        if (j) {
            int i = countr_zero(u64(j));
            sum += ((j ^ (j >> 1)) >> i & 1) ? (i128)a[i + 1] : -(i128)a[i + 1];
        }
        expected += sum <= t;
    }
    auto solve = [&](auto fn) { CHECK(fn(a, t) == expected); };
    solve(count_subsets_leq);
}
void intervals(mt19937_64& g) {
    int n = g() % 30;
    E a(n);
    for (auto& [x, y] : a) {
        x = value(g);
        y = g() % 2 ? value(g) : x;
        if (x > y) swap(x, y);
    }
    record_case(a);
    V seen(n);
    E expected;
    for (int i = 0; i < n; ++i)
        if (!seen[i]) {
            int x = H, y = L;
            V bfs{i};
            seen[i] = 1;
            for (int k = 0; k < ssize(bfs); ++k) {
                auto [l, r] = a[bfs[k]];
                x = min(x, l);
                y = max(y, r);
                for (int j = 0; j < n; ++j)
                    if (!seen[j] && a[j].first <= r && a[j].second >= l)
                        seen[j] = 1, bfs.push_back(j);
            }
            expected.emplace_back(x, y);
        }
    sort(expected.begin(), expected.end());
    auto solve = [&](auto fn) { CHECK(fn(a) == expected); };
    solve(merge_intervals);
}
void test() {
    E a{{H, 1}, {-H, 1}, {-H + 1, 1LL << 37}, {-H + 2, H}};
    auto solve = [&](auto fn) {
        CHECK(close_score(fn(a, 2), 1.L / ((1LL << 37) + 1)));
        CHECK(fn({{H, 4}, {-H + 2, 4}, {-H + 2, 5}}, 2) == 0.25L);
        CHECK(fn({{H - 1, 2}, {-H + 2, 3}, {-H + 2, 2}}, 2) == 0.25L);
    };
    solve(max_ratio);
    stress("search_partition", selection);
    stress("search_strict_inversions", inversions);
    stress("search_exact_fraction", exact_ratio);
    stress("search_path", route);
    stress("search_extrema", peaks);
    stress("search_signed_subsets", count_sets);
    stress("search_components", intervals);
}
