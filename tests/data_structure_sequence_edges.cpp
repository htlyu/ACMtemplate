#include "tests/test.hpp"
#include "algo/data_structure/sequence_treap.hpp"
void test() {
    // 内部结点挂起的增量大于 LLONG_MAX，向下传时仍必须还原合法的每个元素。
    SequenceTreap<> tiny(vector<int>(4, LLONG_MIN), 0, 3);
    for (int rep = 0; rep < 2; ++rep) tiny.add(1, 3, LLONG_MAX);
    for (int i = 1; i <= 3; ++i) CHECK(tiny.at(i) == LLONG_MAX - 1);
    constexpr int L = LLONG_MIN, M = LLONG_MAX, n = 17;
    SequenceTreap<> t(vector<int>(n + 1, L), 0, 41333);
    t.add(1, n, M);
    t.add(1, n, M);
    t.reverse(1, n);
    t.add(2, n - 1, L);
    t.reverse(2, n - 1);
    for (int i = 1; i <= n; ++i)
        CHECK(t.position(i) == (i == 1 || i == n ? n - i + 1 : i));
    CHECK(t.weighted_sum(1, n) == 2 * (i128)(M - 1) - 2 * (n - 2));
    CHECK(t.maximum(2, n - 1) == -2);
    CHECK(t.at(1) == M - 1 && t.at(n) == M - 1);
    {
        // 1024 的十次方为 2^100。低十个 1024 进制数位都取 1023。
        SequenceTreap<10> powers(vector<int>(1025), 0, 4101);
        powers.set(1024, -(1LL << 27));
        CHECK(powers.weighted_sum(1, 1024, 10) == numeric_limits<i128>::min());
        powers.set(1024, (1LL << 27) - 1);
        for (int i = 1; i <= 512; i *= 2) powers.set(i, 1023);
        CHECK(powers.weighted_sum(1, 1024, 10) == numeric_limits<i128>::max());
        powers.insert(1, LLONG_MIN);
        CHECK(powers.weighted_sum(2, 1025, 10) == numeric_limits<i128>::max());
        powers.erase(1);
        CHECK(powers.position(1024) == 1024);
    }
    constexpr int d = 1200,
                  binom[] = {1, -11, 55, -165, 330, -462, 462, -330, 165, -55, 11, -1};
    vector<int> a(d + 1);
    for (int i = 1; i <= d; ++i) a[i] = (M / 462 - 100) * binom[(i - 1) % 12];
    for (int mod : {0LL, M, 1000000007LL}) {
        SequenceTreap<10> f(a, mod, 41222);
        CHECK(f.weighted_sum(1, d, 10) == 0);
        f.set(31, a[31] + 1);
        i128 z = 1;
        for (int k = 0; k <= 10; ++k) {
            CHECK(f.weighted_sum(1, d, k) == (mod ? z % mod : z));
            z *= 31;
        }
    }
}
