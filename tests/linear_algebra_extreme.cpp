#include "tests/test.hpp"
#include "algo/misc/dynamic_bitset.hpp"
#include "algo/linear_algebra/solution.hpp"
#include "algo/linear_algebra/matrix.hpp"
#include "algo/linear_algebra/determinant.hpp"
#include "algo/linear_algebra/gauss.hpp"
#include "algo/linear_algebra/xor_gauss.hpp"

using Table = vector<vector<int>>;
using Real = long double;
constexpr int H = LLONG_MAX, L = LLONG_MIN;
static int weight(mt19937_64& g) {
    int values[] = {
        H, L,          H - 1,        L + 1,         -1,           0,
        1, 3037000500, 4294967295LL, -4294967296LL, int64_t(g()), int64_t(g())};
    return values[g() % size(values)];
}
static int pick_mod(mt19937_64& g) {
    int values[] = {
        H, H - 1, 3037000500LL,        3037000499LL, 1000000007LL, 998244353LL, 2,
        1, 6,     1 + int64_t(g() % H)};
    return values[g() % size(values)];
}
static int norm(i128 x, int p) {
    x %= p;
    return x < 0 ? x + p : x;
}
static Table product(const Table& a, const Table& b, int p) {
    int n = ssize(a) - 1, m = ssize(b) - 1, k = ssize(b[0]) - 1;
    Table c(n + 1, vector<int>(k + 1));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= k; j++)
            for (int w = 1; w <= m; w++)
                c[i][j] = norm(c[i][j] + i128(a[i][w]) * b[w][j], p);
    return c;
}
static void products(mt19937_64& g) {
    int p = pick_mod(g), n = g() % 6, m = g() % 10, k = g() % 7, e = g() % 11;
    auto make = [&](int n, int m) {
        Table a(n + 1, vector<int>(m + 1));
        for (auto& row : a)
            for (int& x : row) x = weight(g);
        return a;
    };
    auto a = make(n, m), b = make(m, k), v = make(n, n);
    record_case(p, n, m, k, a, b, v, e);
    auto c = product(a, b, p);
    Table out(n + 1, vector<int>(n + 1));
    for (int i = 1; i <= n; i++) out[i][i] = 1 % p;
    for (int j = 0; j < e; j++) out = product(v, out, p);
    auto solve = [&]<class M>() {
        M x(n, m, p), y(m, k, p), z(n, n, p);
        x.a = a;
        y.a = b;
        z.a = v;
        auto got = x * y;
        CHECK(got.rows == n && got.cols == k && got.mod == p && got.a == c);
        CHECK(z.pow(e).a == out);
        CHECK(x.a == a && y.a == b && z.a == v);
    };
    solve.template operator()<Matrix>();
}
static int leibniz(const Table& a, int p) {
    int n = ssize(a) - 1;
    vector<int> ways(1LL << n);
    ways[0] = 1 % p;
    for (int s = 1; s < (1LL << n); s++) {
        int i = popcount(u64(s));
        for (int j = 0; j < n; j++)
            if (s >> j & 1) {
                i128 term = i128(ways[s ^ (1LL << j)]) * a[i][j + 1];
                if (popcount(u64(s) >> (j + 1)) % 2) term = -term;
                ways[s] = norm(ways[s] + term, p);
            }
    }
    return ways.back();
}
static void determinants(mt19937_64& g) {
    int n = g() % 8, p = pick_mod(g);
    Table a(n + 1, vector<int>(n + 1));
    for (auto& row : a)
        for (int& x : row) x = weight(g);
    record_case(n, p, a);
    int expected = leibniz(a, p);
    auto solve = [&](auto f) { CHECK(f(a, p) == expected); };
    solve(determinant);
}
static int exact(const Table& a, const vector<int>& columns, int rows) {
    if (!rows) return 1;
    int j = columns[popcount((u64)rows) - 1], ans = 0, sign = 1;
    for (int s = rows; s; s &= s - 1) {
        int k = countr_zero(u64(s));
        ans += sign * a[k][j] * exact(a, columns, rows ^ (1LL << k));
        sign = -sign;
    }
    return ans;
}
static void real_systems(mt19937_64& g) {
    int n = g() % 6, m = g() % 6;
    Table a(m + 1, vector<int>(n + 2));
    vector b(m + 1, vector<Real>(n + 2));
    for (int i = 1; i <= m; i++) {
        bool nz = false;
        for (int j = 1; j <= n + 1; j++) {
            a[i][j] = rnd(g, -4, 4);
            if (j <= n && a[i][j]) nz = true;
        }
        int exp = nz ? rnd(g, -300, 300) : 0;
        for (int j = 1; j <= n + 1; j++) b[i][j] = ldexp(Real(a[i][j]), exp);
        b[i][0] = weight(g);
    }
    record_case(n, m, a, b);
    vector<int> basis;
    int mask = 0;
    auto add = [&](int j) {
        basis.push_back(j);
        for (int s = 0; s < (2LL << m); s += 2)
            if (popcount(u64(s)) == ssize(basis) && exact(a, basis, s)) {
                mask = s;
                return true;
            }
        basis.pop_back();
        return false;
    };
    for (int j = 1; j <= n; j++) add(j);
    int rank = basis.size();
    bool ok = !add(n + 1);
    vector<Real> expected(n + 1);
    if (ok) {
        int den = exact(a, basis, mask);
        for (int i = 0; i < rank; i++) {
            int j = exchange(basis[i], n + 1);
            expected[j] = Real(exact(a, basis, mask)) / den;
            basis[i] = j;
        }
    }
    auto solve = [&](auto fn) {
        auto ans = fn(b, n, 1e-12L);
        CHECK(ans.rank == rank && ans.x.has_value() == ok &&
              ans.unique() == (ok && rank == n));
        if (!ok) return;
        CHECK(ssize(*ans.x) == n + 1);
        for (int j = 0; j <= n; j++)
            CHECK(abs(ans.x->at(j) - expected[j]) < 1e-9L * (1 + abs(expected[j])));
    };
    solve(gauss);
}
static void binary_systems(mt19937_64& g) {
    int n = g() % 11, m = g() % 13;
    vector<u64> masks(m + 1);
    vector<bitset<134>> a(m + 1);
    vector<DynamicBitset> b(m + 1, DynamicBitset(134));
    int rank = 0;
    for (int i = 1; i <= m; i++) {
        masks[i] = g() % (2ULL << n);
        for (int j = 0; j < 134; j++) {
            bool v = j <= n ? (masks[i] >> j) & 1 : g() % 4 == 0;
            a[i][j] = v;
            b[i].set(j, v);
        }
    }
    record_case(n, m, masks);
    int first = -1, count = 0;
    for (int z = 0; z < (1LL << n); z++) {
        bool ok = true, zero = true;
        for (int i = 1; i <= m; i++) {
            int x = popcount((masks[i] >> 1) & z) % 2;
            ok &= x == int64_t(masks[i] & 1);
            zero &= !x;
        }
        if (ok && first < 0) first = z;
        count += zero;
    }
    rank = n - countr_zero((u64)count);
    auto solve = [&](auto fn, const auto& rows) {
        auto ans = fn(rows, n);
        CHECK(ans.rank == rank && ans.x.has_value() == (first >= 0));
        CHECK(ans.unique() == (first >= 0 && rank == n));
        if (first >= 0) {
            CHECK(ssize(*ans.x) == n + 1 && !(ans.x->at(0)));
            for (int j = 1; j <= n; j++)
                CHECK(ans.x->at(j) == bool(first >> (j - 1) & 1));
        }
    };
    solve(xor_gauss<bitset<134>>, a);
    solve(xor_gauss<DynamicBitset>, b);
}
void test() {
    Matrix row(1, 3, H), col(3, 1, H);
    for (int i = 1; i <= 3; ++i) row[1][i] = col[i][1] = L;
    CHECK((row * col)[1][1] == 3);
    Matrix zero(2, 0, H);
    CHECK((zero * Matrix(0, 4, H)).a == Table(3, vector<int>(5)));
    vector<bitset<132>> eq(5);
    eq[1].set(0);
    eq[2].set(128);
    eq[3].set(64);
    eq[4].set(131);
    auto reject_first = xor_gauss(eq, 128);
    CHECK(reject_first.rank == 2 && !reject_first.x);
    eq[1].reset();
    CHECK(xor_gauss(eq, 128).x == vector<bool>(129));
    auto tiny = numeric_limits<long double>::denorm_min();
    if (tiny > 0) {
        auto s = gauss({{}, {0, tiny, tiny}}, 1);
        CHECK(s.unique() && s.x->at(1) == 1);
    }
    Real h = LDBL_MAX * 0.75L;
    vector<vector<Real>> inconsistent{{}, {0, 1, h}, {0, 1, h * 0.75L}};
    auto reject = [&](auto fn) {
        auto ans = fn(inconsistent, 1, 1e-12L);
        CHECK(ans.rank == 1 && !ans.x);
    };
    reject(gauss);
    stress("linear_matrix_extreme", products);
    stress("linear_determinant_extreme", determinants);
    stress("linear_gauss_cramer", real_systems);
    stress("linear_xor_witness", binary_systems);
}
