#include "tests/test.hpp"
#include "algo/data_structure/splay_sequence.hpp"
#include "algo/data_structure/ordered_treap.hpp"

void test() {
    SplaySequence a({-1, LLONG_MIN, 3, 3, 0, LLONG_MAX});
    a.reverse(1, 5);
    a.reverse(1, 4);
    a.reverse(2, 3);
    CHECK(a.values() == vector<int>{0, 3, 0, 3, LLONG_MAX, LLONG_MIN});
    CHECK(a.at(5) == LLONG_MIN && a.at(4) == LLONG_MAX);
    {
        OrderedTreap u(0);
        u.insert(3);
        u.erase(3);
        u.subtract_ge(0);
        u.subtract_ge(2);
        u.insert(LLONG_MAX);
        u.subtract_ge(LLONG_MAX);
        u.insert(LLONG_MIN);
        u.subtract_ge(0);
        u.insert(1);
        u.subtract_ge(1);
        CHECK(u.erase(0) && u.kth(2) == 0);
        CHECK(u.subtraction_counts() == vector<int>({0, -1, -1, 0, 1}));
        for (int i = 0; i < 100; ++i) u.subtract_ge(0);
        CHECK(u.subtraction_counts() == vector<int>({0, -1, -1, 0, 101}));
    }
    {
        // 人工指定递减优先级，刻意形成长右链，不依赖随机数命中。
        int n = 120000;
        OrderedTreap u(1);
        for (int i = 1; i <= n; ++i)
            u.tr.push_back({{0, i == n ? 0 : i + 1}, n - i + 1, u64(n - i), 1});
        u.root = u.lo = 1;
        u.hi = n;
        u.subtract_ge(0);
        CHECK(!u.erase(LLONG_MAX));
        CHECK(u.erase(n));
        CHECK(u.size() == n - 1 && u.kth(n - 1) == n - 1);
        u.subtract_ge(n - 1);
        CHECK(u.kth(1) == 0 && u.rank(n) == n);
        auto ans = u.subtraction_counts();
        for (int i = 1; i <= n; ++i) CHECK(ans[i] == (i == n ? -1 : 1 + (i == n - 1)));
    }
    OrderedTreap t(17);
    t.insert(LLONG_MIN);
    t.insert(0);
    t.insert(LLONG_MAX);
    t.subtract_ge(LLONG_MAX);
    t.subtract_ge(0);
    t.insert(0);
    CHECK(t.subtraction_counts() == vector<int>{0, 0, 1, 2, 0});
    CHECK(t.erase(0));
    CHECK(t.subtraction_counts() == vector<int>{0, 0, -1, 2, 0});
    CHECK(t.erase(0));
    CHECK(t.subtraction_counts() == vector<int>{0, 0, -1, -1, 0});
    CHECK(!t.kth(LLONG_MIN) && !t.kth(LLONG_MAX));
    CHECK(t.predecessor(0) == LLONG_MIN && !t.successor(0));
}
