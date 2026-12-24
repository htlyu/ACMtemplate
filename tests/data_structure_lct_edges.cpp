#include "tests/test.hpp"
#include "algo/data_structure/link_cut_tree.hpp"
#include "algo/data_structure/jump_forest.hpp"
template <class T>
concept HasAffine = requires(T& t) { t.path_affine(1, 2, 3, 4); };
static_assert(HasAffine<LinkCutTree<>> && !HasAffine<LinkCutXor> &&
              !HasAffine<LinkCutMin>);
void test() {
    constexpr int n = 127, L = LLONG_MIN, M = LLONG_MAX, w = 1LL << 32;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = i % 2;
    LinkCutTree<> t(a);
    for (int i = 2; i <= n; ++i) assert(t.link(i - 1, i));
    CHECK(t.path_affine(1, n, w - 1, 0));
    CHECK(t.path_affine(1, n, -w - 1, M));
    CHECK(t.query(1, n) == (i128)L * (n / 2 + 1) + (i128)M * (n / 2));
    CHECK(t.query(2, 10) == (i128)M * 5 + (i128)L * 4);
    CHECK(t.path_affine(n, 1, 0, 0));
    for (int i = 0; i < 13; ++i) assert(t.path_affine(1, n, M, 0));
    CHECK(t.path_add(1, n, M));
    CHECK(t.query(2, 17) == (i128)16 * M);
    CHECK(t.cut(n / 2, n / 2 + 1));
    int r = t.find_root(2);
    CHECK(!t.query(2, n));
    CHECK(t.find_root(2) == r);
    JumpForest f(vector<int>(n + 1, 1));
    CHECK(f.jumps(1) == n);
    f.set(62, M);
    f.set(13, 59);
    CHECK(f.jumps(1) == 13 + n - 72 + 1);
    CHECK(f.jumps(14) == 62 - 14 + 1);
}
