#include "tests/test.hpp"
#include "algo/data_structure/dsu.hpp"
#include "algo/data_structure/fenwick.hpp"
#include "algo/misc/dynamic_bitset.hpp"

void test_bitset() {
    for (int n : {0, 1, 63, 64, 65, 127, 128, 193}) {
        DynamicBitset b(n, true);
        CHECK(b.count() == n);
        CHECK(b.find_next(LLONG_MIN) == 0);
        CHECK(b.find_next(-2) == 0);
        CHECK(!b.window(LLONG_MIN) && !b.window(LLONG_MAX));
        for (int i : {LLONG_MIN, -65LL, LLONG_MAX}) {
            try {
                b.set(i);
                CHECK(false);
            } catch (const out_of_range&) {
            }
            CHECK(b.count() == n);
        }
        CHECK(b.find_next(LLONG_MAX) == n);
        for (int k : {LLONG_MIN, -n, n, LLONG_MAX}) {
            CHECK((b << k).none());
            CHECK((b >> k).none());
        }
        CHECK((~b).none() && (~~b) == b);
        CHECK(b.reset().none());
        CHECK(b.set().count() == n);
        for (int bad : {-1LL, n}) {
            try {
                b.set(bad);
                CHECK(false);
            } catch (const out_of_range&) {
            }
        }
        try {
            b &= DynamicBitset(n + 1);
            CHECK(false);
        } catch (const invalid_argument&) {
        }
    }

    try {
        DynamicBitset b(-1);
        CHECK(false);
    } catch (const invalid_argument&) {
    }
    for (int x = 0; x < 65536; ++x) {
        DynamicBitset a(16);
        int cnt = 0;
        for (int j = 0; j < 16; ++j) {
            bool b = x >> j & 1;
            a.set(j, b);
            cnt += b;
        }
        CHECK(a.count() == cnt && a.window(0) == u64(x));
        CHECK(a.window(-48) == u64(x) << 48);
        CHECK((a ^ a).none() && a.count() == cnt);
    }
    {
        int n = (1LL << 20) + 3;
        DynamicBitset b(n);
        vector<int> set_bits{0, 1, 63, 64, 65, n / 2, n - 64, n - 1};
        for (int i : set_bits) b.set(i);
        for (int k : {LLONG_MIN, -n - 1, -n, -n + 1, -129LL, -128LL, -64LL, -63LL, -1LL,
                      0LL, 1LL, 63LL, 64LL, 128LL, n - 1, n, n + 1, LLONG_MAX}) {
            auto a = b >> k;
            int count = 0, prev = -1;
            for (int i : set_bits) {
                i128 j = i128(i) - k;
                if (j >= 0 && j < n) {
                    CHECK(a.find_next(prev) == j);
                    prev = j;
                    ++count;
                }
            }
            CHECK(a.find_next(prev) == n && a.count() == count);
            CHECK((a.w.back() >> 3) == 0);
        }
        b ^= b;
        CHECK(b.none() && b.find_first() == n);
    }
    stress("dynamic_bitset", [](mt19937_64& rng) {
        int n = rnd(rng, 0, 320);
        vector<bool> a(n), b(n);
        DynamicBitset x(n), y(n);
        for (int i = 0; i < n; ++i) {
            a[i] = rng() & 1;
            b[i] = rng() & 1;
            x.set(i, a[i]);
            y.set(i, b[i]);
        }
        if (n) {
            int p = rnd(rng, 0, n - 1);
            a[p].flip();
            x.flip(p);
            int q = rnd(rng, 0, n - 1);
            b[q] = false;
            y.reset(q);
        }
        int d = rnd(rng, -500, 500);
        record_case(n, d);
        auto left = x << d, right = x >> d;
        auto both = x & y, either = x | y, diff = x ^ y;
        auto at = [&](int i) { return i >= 0 && i < n && a[i]; };
        vector<int> ones, got;
        for (int i = 0; i < n; ++i) {
            if (a[i]) ones.push_back(i);
            CHECK(left[i] == at(i - d) && right[i] == at(i + d));
            CHECK(both[i] == (a[i] && b[i]));
            CHECK(either[i] == (a[i] || b[i]));
            CHECK(diff[i] == (a[i] != b[i]));
        }
        for (int i = x.find_first(); i < n; i = x.find_next(i)) got.push_back(i);
        CHECK(ones == got);
        CHECK(x.count() == ssize(ones) && x.none() == ones.empty());
        CHECK((~x).count() == n - x.count());
        for (int j = 0; j < 10; ++j) {
            int start = rnd(rng, -100, n + 5);
            u64 expected = 0;
            for (int i = 0; i < 64; ++i)
                if (at(i + start)) expected |= 1ULL << i;
            CHECK(x.window(start) == expected);
        }
    });
}

void test() {
    CHECK(Fenwick(0).lower_bound(1) == 1);
    stress("fenwick", [](mt19937_64& rng) {
        int n = rnd(rng, 1, 48);
        vector<int> a(n + 1);
        Fenwick f(n);
        for (int step = 0; step < 70; ++step) {
            int p = rnd(rng, 1, n), value = rnd(rng, 0, 10000000000LL);
            f.add(p, value - a[p]);
            a[p] = value;
            int l = rnd(rng, 1, n), r = rnd(rng, l, n);
            CHECK(f.sum(l, r) == accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
            int k = rnd(rng, -1, accumulate(a.begin(), a.end(), 0LL) + 1);
            int i = 1, need = k;
            while (i <= n && a[i] < need) need -= a[i++];
            CHECK(f.lower_bound(k) == i);
            CHECK(f.lower_bound(f.sum(n) + 1) == n + 1);
        }
    });
    stress("dsu", [](mt19937_64& rng) {
        int n = rnd(rng, 1, 50);
        Dsu d(n);
        vector<int> label(n + 1);
        iota(label.begin(), label.end(), 0LL);
        for (int step = 0; step < 100; ++step) {
            int x = rnd(rng, 1, n), y = rnd(rng, 1, n);
            CHECK(d.same(x, y) == (label[x] == label[y]));
            CHECK(d.size(x) == ranges::count(label, label[x]));
            CHECK(d.unite(x, y) == (label[x] != label[y]));
            int old = label[y];
            ranges::replace(label, old, label[x]);
        }
    });
    test_bitset();
}
