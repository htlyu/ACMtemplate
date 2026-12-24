#include "tests/test.hpp"
#include "algo/graph/antichain.hpp"
#include "algo/graph/balanced_assignment.hpp"
#include "algo/graph/matching.hpp"
#include "algo/graph/assignment.hpp"
#include "algo/graph/bipartite_cover.hpp"
#include "algo/graph/dag_cover.hpp"

using Edges = vector<array<int, 2>>;
using Matrix = vector<vector<char>>;

static array<int, 3> enumerate_matchings(const Matrix& g) {
    int n = ssize(g) - 1, m = ssize(g[0]) - 1;
    int size = -1, left = 0, right = 0;
    auto dfs = [&](auto&& self, int i, int a, int b, int count) -> void {
        if (i > n) {
            if (count > size) {
                size = count;
                left = a;
                right = b;
            } else if (count == size) {
                left &= a;
                right &= b;
            }
            return;
        }
        self(self, i + 1, a, b, count);
        for (int j = 1; j <= m; ++j)
            if (g[i][j] && !(b >> j & 1))
                self(self, i + 1, a | (1LL << i), b | (1LL << j), count + 1);
    };
    dfs(dfs, 1, 0, 0, 0);
    return {size, left, right};
}

static void check_matching(mt19937_64& rng) {
    int n = rnd(rng, 0, 6), m = rnd(rng, 0, 6);
    Edges edges;
    Matrix g(n + 1, vector<char>(m + 1));
    if (n && m)
        for (int k = rnd(rng, 0, 18); k; --k) {
            int u = rnd(rng, 1, n), v = rnd(rng, 1, m);
            edges.push_back({u, v});
            g[u][v] = true;
        }
    record_case(n, m, edges.size());
    for (auto [u, v] : edges) record_case(u, v);
    auto [size, left, right] = enumerate_matchings(g);
    BipartiteMatching match(n, m, edges);
    BipartiteCover cover(n, m, edges);
    CHECK(match.size == size && cover.size == size);
    int used = 0, chosen = 0;
    for (int i = 1; i <= n; ++i) {
        CHECK(cover.required_left[i] == (left >> i & 1));
        int j = match.left[i];
        if (j) {
            CHECK(g[i][j] && match.right[j] == i);
            ++used;
        }
        chosen += cover.left[i];
    }
    for (int j = 1; j <= m; ++j) {
        CHECK(cover.required_right[j] == (right >> j & 1));
        int i = match.right[j];
        if (i) CHECK(match.left[i] == j);
        chosen += cover.right[j];
    }
    CHECK(used == size && chosen == size);
    for (auto [u, v] : edges) CHECK(cover.left[u] || cover.right[v]);
}

static void check_dag(mt19937_64& rng) {
    int n = rnd(rng, 1, 8);
    vector<int> order(n);
    iota(order.begin(), order.end(), 1LL);
    shuffle(order.begin(), order.end(), rng);
    Edges edges;
    Matrix g(n + 1, vector<char>(n + 1));
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (rng() % 3 == 0) {
                edges.push_back({order[i], order[j]});
                g[order[i]][order[j]] = true;
            }
    record_case(n, edges.size());
    for (auto [u, v] : edges) record_case(u, v);
    auto paths = path_cover(n, edges);
    CHECK(ssize(paths) == n - enumerate_matchings(g)[0]);
    vector<int> seen(n + 1);
    for (const auto& path : paths) {
        CHECK(!path.empty());
        for (int i = 0; i < ssize(path); ++i) {
            if (i) CHECK(g[path[i - 1]][path[i]]);
            ++seen[path[i]];
        }
    }
    for (int i = 1; i <= n; ++i) CHECK(seen[i] == 1);

    // 独立 DFS 求可达关系，再枚举反链。
    Matrix reach(n + 1, vector<char>(n + 1));
    for (int s = 1; s <= n; ++s) {
        vector<int> q{s};
        for (int i = 0; i < ssize(q); ++i)
            for (int v = 1; v <= n; ++v)
                if (g[q[i]][v] && !reach[s][v]) {
                    reach[s][v] = true;
                    q.push_back(v);
                }
    }
    auto valid = [&](int mask) {
        for (int i = 1; i <= n; ++i)
            if (mask >> (i - 1) & 1)
                for (int j = 1; j <= n; ++j)
                    if ((mask >> (j - 1) & 1) && reach[i][j]) return false;
        return true;
    };
    int best = 0, possible = 0;
    for (int mask = 1; mask < (1LL << n); ++mask) {
        if (!valid(mask)) continue;
        int len = popcount(static_cast<u64>(mask));
        if (len > best) best = len, possible = 0;
        if (len == best) possible |= mask;
    }
    Antichain result(n, edges);
    int selected = 0;
    for (int i = 1; i <= n; ++i) {
        CHECK(result.possible[i] == (possible >> (i - 1) & 1));
        if (result.chosen[i]) selected |= 1LL << (i - 1);
    }
    CHECK(result.width == best && popcount(static_cast<u64>(selected)) == best);
    CHECK(valid(selected));
}

static void check_assignment(mt19937_64& rng, int n) {
    vector<vector<optional<int>>> w(n + 1, vector<optional<int>>(n + 1));
    vector<vector<int>> a(n + 1, vector<int>(n + 1)), b = a;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) {
            if (rng() % 3) w[i][j] = rnd(rng, -20, 15);
            a[i][j] = rnd(rng, -15, 10);
            b[i][j] = rnd(rng, -15, 10);
        }
    ostringstream input;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            input << '\n'
                  << i << ' ' << j << ' ' << w[i][j].value_or(LLONG_MIN) << ' ' << a[i][j]
                  << ' ' << b[i][j];
    record_case(n, input.str());
    vector<int> permutation(n);
    iota(permutation.begin(), permutation.end(), 1LL);
    int best = LLONG_MIN, balanced = LLONG_MIN;
    do {
        int weight = 0, sum = 0;
        bool ok = true;
        vector<int> delta;
        for (int i = 1; i <= n; ++i) {
            int j = permutation[i - 1];
            if (w[i][j])
                weight += *w[i][j];
            else
                ok = false;
            sum += a[i][j];
            delta.push_back(b[i][j] - a[i][j]);
        }
        sort(delta.begin(), delta.end(), greater<>());
        balanced = max(balanced, accumulate(delta.begin(), delta.begin() + n / 2, sum));
        if (ok) best = max(best, weight);
    } while (next_permutation(permutation.begin(), permutation.end()));
    auto result = maximum_assignment(w);
    CHECK(!result == (best == LLONG_MIN));
    if (result) {
        CHECK(result->weight == best);
        int value = 0;
        vector<char> seen(n + 1);
        for (int j = 1; j <= n; ++j) {
            int i = result->right[j];
            CHECK(i > 0 && !seen[i] && w[i][j]);
            value += *w[i][j];
            seen[i] = true;
        }
        CHECK(value == best);
    }
    if (n % 2 == 0) CHECK(balanced_assignment(a, b) == balanced);
}

void test() {
    CHECK(maximum_assignment({})->weight == 0);
    CHECK(balanced_assignment({}, {}) == 0);
    vector<vector<int>> neg(5, vector<int>(5, LLONG_MIN)),
        pos(5, vector<int>(5, LLONG_MAX));
    CHECK(balanced_assignment(neg, pos) == -2);
    CHECK(balanced_assignment(neg, neg) == static_cast<i128>(4) * LLONG_MIN);
    vector<vector<int>> tied(23, vector<int>(23, -4));
    CHECK(balanced_assignment(tied, tied) == -88);
    CHECK(Antichain(0, {}).width == 0);
    vector<vector<optional<int>>> w(3, vector<optional<int>>(3));
    w[1][1] = LLONG_MIN;
    w[2][2] = LLONG_MIN;
    CHECK(maximum_assignment(w)->weight == static_cast<i128>(2) * LLONG_MIN);
    w[1][2] = w[2][1] = LLONG_MAX;
    CHECK(maximum_assignment(w)->weight == static_cast<i128>(2) * LLONG_MAX);
    CHECK(balanced_assignment({{}, {0, -9, -2}, {0, -3, -2}},
                              {{}, {0, -4, -5}, {0, -1, -7}}) == -3);
    stress("graph_matching", check_matching);
    stress("graph_dag", check_dag);
    stress("graph_assignment",
           [](mt19937_64& rng) { check_assignment(rng, rnd(rng, 0, 6)); });
    stress("graph_balanced_assignment",
           [](mt19937_64& rng) { check_assignment(rng, 2 * rnd(rng, 0, 3)); });
}
