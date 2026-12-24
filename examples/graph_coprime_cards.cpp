// ABC210F。读 n 和每张卡片正反面的正整数，能否每张选一面使所选数两两互质。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 0 未访问，负数为活跃点的 low，正数为逆拓扑分量号。
template <signed_integral T = int> auto scc_ids(int n, auto next) {
    assert(n <= numeric_limits<T>::max());
    vector<T> p(n + 1), id(n + 1);
    int t = -n, cnt = 0, top = 0;
    for (int s = 1; s <= n; ++s) {
        for (int u = 0, v = s;; v = next(u)) {
            if (!v) {
                v = u;
                // 回溯时 p 的负号标记非根，随后复用为栈链接。
                u = abs(p[v]);
                if (p[v] < 0)
                    p[v] = exchange(top, v);
                else {
                    ++cnt;
                    while (top && id[top] >= id[v]) {
                        id[top] = cnt;
                        top = p[top];
                    }
                    id[v] = cnt;
                }
            }
            if (!id[v]) {
                p[v] = u;
                u = v;
                id[u] = t++;
            } else if (id[v] < id[u]) {
                p[u] = -abs(p[u]);
                id[u] = id[v];
            }
            if (!u) break;
        }
    }
    return pair{cnt, move(id)};
}

// 正负 i 分别表示变量 i 为真、为假，辅助变量和原变量共用编号。
struct TwoSat {
    int n;
    vector<int32_t> head{0};
    vector<array<int32_t, 2>> edges{{}};

    TwoSat(int n) : n(n) { new_variable(n); }
    // 连续添加 k 个变量，返回第一个的编号。
    int new_variable(int k = 1) {
        int p = ssize(head) / 2;
        if (k < 0 || k > INT32_MAX / 2 - p) throw length_error("TwoSat");
        head.resize(2 * (p + k) + 1);
        return p + 1;
    }
    static int id(int x) { return 2 * abs(x) - (x < 0); }
    void arc(int x, int y) {
        if (ssize(edges) > INT32_MAX) throw length_error("TwoSat");
        int u = id(x);
        edges.push_back({(int32_t)id(y), head[u]});
        head[u] = ssize(edges) - 1;
    }
    void imply(int x, int y) {
        arc(x, y);
        arc(-y, -x);
    }
    void add_or(int x, int y) { imply(-x, y); }
    void force(int x) { arc(-x, x); }

    // 格子唯一由行列确定。两个轴各限制至多选一。
    template <class A = vector<int>> void at_most_one(const A& a) {
        int m = a.size();
        if (m <= 7) {
            for (int i = 0; i < m; ++i)
                for (int j = 0; j < i; ++j) imply(a[i], -a[j]);
            return;
        }
        int w = ceil(sqrt(m)), h = (m + w - 1) / w;
        int col = new_variable(w + h), row = col + w;
        for (int i = 0; i < m; ++i) {
            imply(a[i], col + i % w);
            imply(a[i], row + i / w);
        }
        at_most_one(views::iota(col, row));
        at_most_one(views::iota(row, row + h));
    }

    optional<vector<int>> solve() const {
        auto [cnt, c] = scc_ids<int32_t>(ssize(head) - 1, [&, p = head](int u) mutable {
            auto [v, i] = edges[p[u]];
            p[u] = i;
            return v;
        });
        vector<int> a(n + 1);
        for (int i = 1; 2 * i < ssize(head); ++i) {
            if (c[2 * i] == c[2 * i - 1]) return nullopt;
            if (i <= n) a[i] = c[2 * i] < c[2 * i - 1];
        }
        return a;
    }
};

inline vector<int> divisors_from_factors(const vector<int>& factors) {
    auto fill = [&](int* d) {
        int n = 1, b = 0, p = 0;
        for (int x : factors) {
            if (x != p) p = x, b = n;
            if (d)
                for (int j = n; j < n + b; ++j) d[j] = d[j - b] * x;
            n += b;
        }
        return n;
    };
    vector<int> d(fill(nullptr));
    d[0] = 1;
    fill(d.data());
    return d;
}

template <class T> struct PrimeTable {
    vector<T> min_prime, primes;
    explicit PrimeTable(int n) : min_prime(n + 1) {
        assert(n >= 0 && n <= numeric_limits<T>::max());
        if (n >= 2) primes.push_back(2);
        for (int i = 2; i <= n; i += 2) min_prime[i] = 2;
        for (int x = 3; x <= n; x += 2) {
            if (!min_prime[x]) primes.push_back(min_prime[x] = x);
            if (x > n / 3) continue;
            for (int i = 1;; i++) {
                int p = primes[i];
                if (p > n / x) break;
                min_prime[x * p] = p;
                if (p == min_prime[x]) break;
            }
        }
    }
    vector<int> factors(int x) const {
        assert(x > 0 && x < ssize(min_prime));
        int f[63], k = 0;
        while (int p = min_prime[x]) f[k++] = p, x /= p;
        return {f, f + k};
    }
    vector<int> divisors(int x) const { return divisors_from_factors(factors(x)); }
};
using Sieve = PrimeTable<int32_t>;

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, limit = 1;
    cin >> n;
    vector<array<int, 2>> cards(n);
    for (auto& [a, b] : cards) {
        cin >> a >> b;
        limit = max({limit, a, b});
    }
    TwoSat sat(n);
    {
        Sieve s(limit);
        vector<vector<int>> group(s.primes.size());
        // 质数自己的最小质因子就是它本身，改存负的组号。
        for (int i = 0; i < ssize(s.primes); ++i) s.min_prime[s.primes[i]] = -i - 1;
        auto add = [&](int x, int lit) {
            while (x > 1) {
                int p = s.min_prime[x] < 0 ? x : s.min_prime[x];
                group[-s.min_prime[p] - 1].push_back(lit);
                while (x % p == 0) x /= p;
            }
        };
        for (int i = 1; i <= n; ++i) {
            auto [a, b] = cards[i - 1];
            add(a, i);
            add(b, -i);
        }
        for (auto& a : group) sat.at_most_one(a);
    }
    cout << (sat.solve() ? "Yes" : "No") << '\n';
}
