#include "tests/test.hpp"
#include "algo/graph/assignment.hpp"
#include "algo/graph/balanced_assignment.hpp"
using OptionalMatrix = vector<vector<optional<int>>>;
using Table = vector<vector<int>>;
constexpr int H = LLONG_MAX, L = LLONG_MIN;
constexpr i128 neg = -(i128(1) << 120);
static int label(mt19937_64& rng) {
    constexpr int extreme[] = {L, L + 1, L + 2, -1, 0, 1, H - 2, H - 1, H};
    return rng() % 2 ? extreme[rng() % 9] : int64_t(rng());
}
// 以已占列集合为状态。每一步固定下一行并尝试所有可用列。
static void ordinary(mt19937_64& rng) {
    int n = rnd(rng, 0, 9);
    OptionalMatrix w(n + 1, vector<optional<int>>(n + 1));
    int mode = rng() % 5;
    for (int i = 1; i <= n; ++i) {
        w[i][0] = label(rng);
        for (int j = 1; j <= n; ++j) {
            if (mode == 0 && rng() % 4) continue;
            if (mode == 1 && j == n) continue;
            if (mode == 2 && i != j && rng() % 3 == 0) continue;
            w[i][j] = mode == 3 ? int64_t(rng() % 3) - 1 : label(rng);
        }
    }
    record_case(n, mode);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (w[i][j]) record_case(i, j, *w[i][j]);
    vector<i128> dp(1LL << n, neg);
    dp[0] = 0;
    for (int s = 0; s < ssize(dp); ++s) {
        if (dp[s] == neg) continue;
        int row = 1 + popcount(u64(s));
        for (int j = 1; j <= n; ++j)
            if (int bit = 1LL << (j - 1); !(s & bit) && w[row][j])
                dp[s | bit] = max(dp[s | bit], dp[s] + *w[row][j]);
    }
    auto check = [&](auto solve) {
        auto a = solve(w);
        CHECK(bool(a) == (dp.back() != neg));
        if (!a) return;
        CHECK(a->weight == dp.back() && ssize(a->right) == n + 1 && a->right[0] == 0);
        i128 total = 0;
        int used = 0;
        for (int j = 1; j <= n; ++j) {
            int i = a->right[j];
            CHECK(1 <= i && i <= n && w[i][j]);
            CHECK((used >> i & 1) == 0);
            used |= 1LL << i;
            total += *w[i][j];
        }
        CHECK(total == a->weight);
    };
    check(maximum_assignment);
}
static void balanced(mt19937_64& rng) {
    int n = 2 * rnd(rng, 0, 4);
    int mode = rng() % 6;
    Table a(n + 1, vector<int>(n + 1)), b = a;
    for (int i = 1; i <= n; ++i) {
        a[i][0] = label(rng);
        b[i][0] = label(rng);
        for (int j = 1; j <= n; ++j) {
            if (mode == 0) {
                a[i][j] = int64_t(rng() % 3) - 1;
                b[i][j] = int64_t(rng() % 3) - 1;
            } else if (mode == 1) {
                a[i][j] = i == j ? 0 : L;
                b[i][j] = j == ((i - 1) ^ 1) + 1 ? 0 : L;
            } else if (mode == 2) {
                a[i][j] = label(rng);
                b[i][j] = a[i][j];
            } else if (mode == 3) {
                a[i][j] = int64_t(rng() % 10000) + L;
                b[i][j] = H - int64_t(rng() % 10000);
            } else {
                a[i][j] = label(rng);
                b[i][j] = label(rng);
            }
        }
    }
    record_case(n, mode, a, b);
    vector dp(1LL << n, vector<i128>(n / 2 + 1, neg));
    dp[0][0] = 0;
    for (int s = 0; s < ssize(dp); ++s) {
        int row = 1 + popcount(u64(s));
        for (int j = 1; j <= n; ++j)
            if (int bit = 1LL << (j - 1); !(s & bit)) {
                auto& target = dp[s | bit];
                for (int k = 0; k <= n / 2; ++k)
                    if (dp[s][k] != neg) {
                        target[k] = max(target[k], dp[s][k] + a[row][j]);
                        if (k < n / 2)
                            target[k + 1] = max(target[k + 1], dp[s][k] + b[row][j]);
                    }
            }
    }
    i128 optimum = dp.back().back();
    auto check = [&](auto solve) {
        CHECK(solve(a, b) == optimum);
        if (n && mode == 4) CHECK(solve(b, a) == optimum);
    };
    check(balanced_assignment);
}
void test() {
    // 第一行可选 2 或 3，后两行都只能选 1。已匹配列同距时不能中断松弛。
    CHECK(!maximum_assignment(
        {{}, {0, nullopt, 1, 1}, {0, 1, nullopt, nullopt}, {0, 1, nullopt, nullopt}}));
    auto sparse = maximum_assignment(
        {{}, {0, 0, -1, 0, -1}, {0, 1, 1, -1, 1}, {0, 1, 0, -1, -1}, {0, 0, 0, 1, 1}});
    CHECK(sparse && sparse->weight == 3);
    for (int n : {6, 18, 42}) {
        Table a(n + 1, vector<int>(n + 1, L)), b = a;
        for (int i = 1; i <= n; ++i) {
            a[i][i] = H;
            b[i][((i - 1) ^ 1) + 1] = H;
        }
        CHECK(balanced_assignment(a, b) == i128(n - 1) * H + L);
    }
    for (auto [n, g] : {pair{12, 4}, pair{14, 4}, pair{16, 5}}) {
        // 便宜的 A 只留在本余类，便宜的 B 使余类加一。
        // 所以每个全便宜环中 B 个数都是 g 的倍数，第一组仅查奇偶无效。
        Table a(n + 1, vector<int>(n + 1, -1000)), b = a;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) {
                if (i % g == j % g) a[i][j] = i == j ? 0 : -1;
                if ((i + 1) % g == j % g) b[i][j] = 0;
            }
        CHECK(balanced_assignment(a, b) == -1000);
        CHECK(balanced_assignment(b, a) == -1000);
    }
    {
        int n = 24;
        Table a(n + 1, vector<int>(n + 1)), b = a;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) b[i][j] = j <= 7 ? 100 : -100;
        CHECK(balanced_assignment(a, b) == 200);
    }
    CHECK(maximum_assignment({})->right == vector<int>{0});
    CHECK(balanced_assignment({}, {}) == 0);
    Table a{{}, {0, 0, L}, {0, L, 0}}, b{{}, {0, L, 0}, {0, 0, L}};
    CHECK(balanced_assignment(a, b) == L);
    stress("graph_assignment_sparse", ordinary);
    stress("graph_assignment_balance", balanced);
}
