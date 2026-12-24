#include "tests/test.hpp"
#include "algo/data_structure/persistent_range_add.hpp"
#include "algo/data_structure/persistent_kth.hpp"
#include "algo/data_structure/persistent_mex.hpp"

void test() {
    // 在 0 出现时整批补入，覆盖整棵空子树、翻倍和最大返回值。
    for (int n : {1, 2, 3, 31, 32, 33, 4095, 4096, 4097, 1000003}) {
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = n - i;
        PersistentMex t(a);
        for (int i = 1; i <= n; i += max(1LL, n / 20000)) {
            CHECK(t.query(i, n) == n + 1 - i);
            if (i < n) CHECK(t.query(i, n - 1) == 0);
        }
    }
    for (int n = 1, k = 1; n <= 7; ++n, k *= 4) {
        for (int code = 0; code < 4 * k; ++code) {
            vector<int> a(n + 1);
            for (int x = code, i = 1; i <= n; ++i, x /= 4) a[i] = x % 4;
            PersistentMex t(a);
            for (int i = 1; i <= n; ++i) {
                int seen = 0;
                for (int j = i; j <= n; ++j) {
                    seen |= 1LL << a[j];
                    CHECK(t.query(i, j) == countr_one((u64)seen));
                }
            }
        }
    }
    PersistentRangeAdd empty(vector<int>{});
    CHECK(empty.tr.size() == 1);
    {
        // 一次更新跨越多段，标记相同。先后两个不同宽值都要保留。
        PersistentRangeAdd t(256);
        int x = t.add(0, 2, 255, LLONG_MAX), y = t.add(x, 2, 255, LLONG_MAX);
        CHECK(t.big.size() == 2);
        int z = y;
        for (int i = 0; i < 2000; ++i) z = t.add(z, 1, 256, 0);
        CHECK(t.sum(x, 1, 256) == (i128)LLONG_MAX * 254);
        CHECK(t.sum(z, 2, 255) == (i128)LLONG_MAX * 508);
        CHECK(t.sum(t.add(z, 2, 255, LLONG_MIN), 1, 256) == (i128)(LLONG_MAX - 1) * 254);
        CHECK(!t.sum(0, 2, 255) && !t.sum(z, 256, 256));
    }
    {
        int n = LLONG_MAX, b = 1LL << 62;
        PersistentRangeAdd tree(n);
        int v = tree.add(0, 1, n, n);
        v = tree.add(v, b + 1, n, -n);
        for (int k = b; k >= b / 4; k /= 2)
            for (int l = 1; l <= b; l += k) v = tree.add(v, l, l + k - 1, n);
        i128 answer = (i128)n * b * 4;
        CHECK(tree.sum(v, 1, n) == answer);
        CHECK(tree.sum(v, 1, n - 1) == answer);
        CHECK(tree.sum(v, n, n) == 0);
    }
    // 子树内的增量和可超出有符号范围，叠加祖先标记后答案在范围内。
    for (int a : {LLONG_MAX, -LLONG_MAX}) {
        int n = LLONG_MAX, b = 1LL << 62;
        PersistentRangeAdd tree(n);
        int v = tree.add(0, 1, n, -a);
        for (int k = b; k >= b / 16; k /= 2)
            for (int l = 1; l <= b; l += k) v = tree.add(v, l, l + k - 1, a);
        CHECK(tree.sum(v, 1, b) == (i128)a * b * 4);
        CHECK(tree.sum(v, 1, n) == (i128)a * (3 * (i128)b + 1));
    }
    // 最终元素仍是 64 位，永久标记已跨过有符号边界。检查旧根和分叉。
    for (int x :
         {LLONG_MAX, LLONG_MIN, LLONG_MAX - INT32_MAX, LLONG_MAX - INT32_MAX - 1}) {
        int y = x > 0 ? LLONG_MIN : LLONG_MAX;
        PersistentRangeAdd tree({0, y, y});
        int a = tree.add(0, 1, 2, x), b = tree.add(a, 1, 2, x), c = tree.add(b, 1, 1, y);
        int e = tree.add(a, 2, 2, y);
        i128 value = (i128)x * 2 + y;
        CHECK(tree.sum(b, 1, 1) == value);
        CHECK(tree.sum(c, 1, 2) == value * 2 + y);
        CHECK(tree.sum(a, 2, 2) == (i128)y + x);
        CHECK(tree.sum(e, 2, 2) == (i128)y * 2 + x);
        CHECK(tree.sum(0, 1, 2) == (i128)y * 2);
    }
    stress("historical_sums", [&](mt19937_64& rng) {
        int n = rnd(rng, 1, 40);
        vector<int> a(n + 1);
        for (auto& x : a) x = (int)rng();
        record_case(n, a);
        PersistentRangeAdd tree(a);
        vector<vector<i128>> saved(1, vector<i128>(a.begin(), a.end()));
        a.clear();
        for (int i = 1; i <= 70; ++i) {
            int old = rnd(rng, 0, i - 1);
            int l = rnd(rng, 1, n), r = rnd(rng, l, n);
            int v = rnd(rng, -4, 4) * 10000000000000000LL;
            CHECK(tree.add(old, l, r, v) == i);
            saved.push_back(saved[old]);
            for (int j = l; j <= r; ++j) saved.back()[j] += v;
            auto size = tree.tr.size();
            for (int t : {i, old, rnd(rng, 0, i)}) {
                int a = rnd(rng, 1, n), b = rnd(rng, a, n);
                i128 sum = 0;
                for (int j = a; j <= b; ++j) sum += saved[t][j];
                CHECK(tree.sum(t, a, b) == sum);
            }
            CHECK(tree.tr.size() == size);
        }
    });
    stress("historical_sparse", [&](mt19937_64& rng) {
        int n = LLONG_MAX;
        PersistentRangeAdd tree(n);
        using Op = array<int, 3>;
        vector<vector<Op>> history(1);
        auto interval = [&] {
            int l = rnd(rng, 1, n), r = rnd(rng, 1, n);
            if (l > r) swap(l, r);
            if (rnd(rng, 0, 3) == 0) l = 1;
            if (rnd(rng, 0, 3) == 0) r = n;
            if (rnd(rng, 0, 3) == 0) l = r;
            return pair{l, r};
        };
        for (int i = 1; i <= 24; ++i) {
            int t = rnd(rng, 0, i - 1);
            auto [l, r] = interval();
            int v = rnd(rng, -1000000, 1000000);
            CHECK(tree.add(t, l, r, v) == i);
            history.push_back(history[t]);
            history.back().push_back({l, r, v});
            auto [x, y] = interval();
            for (int id : {i, rnd(rng, 0, i)}) {
                i128 expected = 0;
                for (auto [a, b, value] : history[id])
                    expected += (i128)value * max(0LL, min(b, y) - max(a, x) + 1);
                CHECK(tree.sum(id, x, y) == expected);
            }
        }
    });
    stress("interval_order", [&](mt19937_64& rng) {
        int n = rnd(rng, 1, 145), m = rnd(rng, 1, n);
        vector<int> a(n + 1);
        for (auto& x : a) {
            x = rnd(rng, 0, m + 1);
            if (x == 0) x = LLONG_MIN;
            if (x > m) x = LLONG_MAX;
        }
        record_case(n, a);
        auto source = a;
        PersistentKth t(source, true), compact(source);
        source.clear();
        CHECK(compact.sums.empty());
        for (int q = 0; q < 35; ++q) {
            int l = rnd(rng, 1, n), r = rnd(rng, l, n), k = rnd(rng, 1, r - l + 1);
            vector<int> v(a.begin() + l, a.begin() + r + 1);
            ranges::sort(v);
            CHECK(t.kth(l, r, k) == v[k - 1] && compact.kth(l, r, k) == v[k - 1]);
            for (int x : {LLONG_MIN, LLONG_MAX, v[k - 1], rnd(rng, 0, m + 1)}) {
                int s = ranges::count_if(v, [&](int y) { return y < x; });
                CHECK(t.count_less(l, r, x) == s);
                CHECK(compact.count_less(l, r, x) == s);
            }
            i128 sum = 0;
            for (int i = 0; i < k; ++i) sum += v[ssize(v) - 1 - i];
            CHECK(t.top_sum(l, r, k) == sum && t.top_sum(l, r, 0) == 0);
        }
    });
    stress("interval_mex", [&](mt19937_64& rng) {
        int n = rnd(rng, 1, 160), m = rnd(rng, 0, n);
        vector<int> a(n + 1, LLONG_MIN);
        for (int i = 1; i <= m; ++i) a[i] = i - 1;
        for (int i = m + 1; i <= n; ++i) {
            int x = rnd(rng, -1, n + 1);
            a[i] = x < 0 ? LLONG_MIN : x == m ? LLONG_MAX : x;
        }
        shuffle(a.begin() + 1, a.end(), rng);
        record_case(n, m, a);
        PersistentMex t(a);
        CHECK(t.query(1, n) == m);
        for (int q = 0; q < 60; ++q) {
            int l = rnd(rng, 1, n), r = rnd(rng, l, n);
            vector<char> seen(r - l + 2);
            for (int i = l; i <= r; ++i)
                if (0 <= a[i] && a[i] < ssize(seen)) seen[a[i]] = 1;
            CHECK(t.query(l, r) == find(seen.begin(), seen.end(), 0) - seen.begin());
        }
    });
}
