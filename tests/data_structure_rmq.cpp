#include "tests/test.hpp"
#include "algo/data_structure/sparse_table.hpp"
#include "algo/data_structure/sparse_table_2d.hpp"
#include "algo/data_structure/block_rmq.hpp"

void test() {
    auto interval = [&](vector<int> a) {
        SparseTable hi(a), lo(a, true);
        BlockRmq b(a);
        for (int x = 1; x < ssize(a); ++x) {
            int mn = x, mx = x;
            for (int y = x; y < ssize(a); ++y) {
                if (a[y] <= a[mn]) mn = y;
                if (a[y] >= a[mx]) mx = y;
                CHECK(hi.arg_query(x, y) == mx && lo.arg_query(x, y) == mn);
                CHECK(hi.query(x, y) == a[mx] && lo.query(x, y) == a[mn] &&
                      b.query(x, y) == a[mn]);
            }
        }
    };

    for (int n = 1; n <= 9; ++n)
        for (int bits = 0; bits < (1 << n); ++bits) {
            vector<int> a(n + 1);
            for (int i = 1; i <= n; ++i)
                a[i] = (bits >> (i - 1) & 1) ? LLONG_MIN : LLONG_MAX;
            interval(a);
        }
    for (int n : {31, 32, 33, 63, 64, 65, 127, 128, 129, 191, 192, 193, 255, 256, 257}) {
        vector<int> a(n + 1);
        iota(a.begin(), a.end(), LLONG_MIN);
        interval(a);
        reverse(a.begin() + 1, a.end());
        interval(a);
        for (int i = 1; i <= n; ++i) a[i] = i % 64 == 0 ? LLONG_MIN : LLONG_MAX;
        interval(a);
    }
    stress("rmq_ties_width", [&](mt19937_64& rng) {
        int n = rnd(rng, 1, 260);
        record_case(n);
        vector<int> a(n + 1);
        for (int& x : a) x = rnd(rng, -3, 3);
        interval(a);
    });

    auto grid = [&](const vector<vector<int>>& a) {
        SparseTable2D s(a);
        int n = ssize(a) - 1, m = n > 0 ? ssize(a[1]) - 1 : 0;
        for (int x = 1; x <= n; ++x)
            for (int y = 1; y <= m; ++y) {
                vector<int> col(m + 1, LLONG_MIN);
                for (int i = x; i <= n; ++i) {
                    int best = LLONG_MIN;
                    for (int j = y; j <= m; ++j) {
                        col[j] = max(col[j], a[i][j]);
                        best = max(best, col[j]);
                        CHECK(s.query(x, y, i, j) == best);
                    }
                }
            }
    };
    grid({});
    grid({{}, {}});
    grid({{}, {0}});
    for (int n = 1; n <= 3; ++n)
        for (int m = 1; m <= 3; ++m)
            for (int bits = 0; bits < (1 << (n * m)); ++bits) {
                vector a(n + 1, vector<int>(m + 1));
                for (int i = 1; i <= n; ++i)
                    for (int j = 1; j <= m; ++j)
                        a[i][j] =
                            (bits >> ((i - 1) * m + j - 1) & 1) ? LLONG_MIN : LLONG_MAX;
                grid(a);
            }
    for (int n : {1, 3, 4, 5, 15, 16, 17, 63, 64, 65, 127, 255, 256, 257})
        for (int m : {1, 3, 4, 5}) {
            vector a(n + 1, vector<int>(m + 1)), b(m + 1, vector<int>(n + 1));
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= m; ++j) a[i][j] = b[j][i] = i - j;
            grid(a);
            grid(b);
        }
    stress("rmq_all_rectangles", [&](mt19937_64& rng) {
        int n = rnd(rng, 1, 20), m = rnd(rng, 1, 20);
        record_case(n, m);
        vector a(n + 1, vector<int>(m + 1));
        for (auto& row : a)
            for (int& x : row) x = (int)rng();
        grid(a);
    });
}
