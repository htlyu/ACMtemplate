// 读 n、k 和数组，分为 k 个非空连续段，输出段内相等元素对总数的最小值。
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct Ranks {
    vector<int> value, id;
    Ranks(const vector<int>& a) : value(a), id(a.size()) {
        auto p = value | views::drop(1);
        iota(p.begin(), p.end(), 1LL);
        ranges::sort(p, {}, [&](int i) { return a[i]; });
        int m = 0;
        for (int i : p) {
            if (!m || value[m] != a[i]) value[++m] = a[i];
            id[i] = m;
        }
        value.resize(m + !a.empty());
    }
    int size() const { return ssize(value) - !value.empty(); }
};

// 每多一段收 price。p 先当频数表，再存最左前驱，平局取最少段。
inline optional<int> min_equal_pairs(const vector<int>& a, int k) {
    int n = max<int>(0, ssize(a) - 1);
    if (k == n) return 0;
    if (k < 1 || k > n) return nullopt;
    vector<int> key;
    if (ranges::any_of(a | views::drop(1), [&](int x) { return x < 0 || x > n; }))
        key = Ranks(a).id;
    const auto& id = key.empty() ? a : key;
    vector<int> p(n + 1), f(n + 1), base(n + 1);
    for (int i = 1; i <= n; i++) base[i] = base[i - 1] + p[id[i]]++;
    int all = base[n];
    if (k == 1 || !all) return all;
    int lo = 1, hi = n, x = all, y = 0, price = all / k / k;
    for (;;) {
        ranges::fill(p, 0);
        f = base;
        f[0] = -price;
        auto old = [&, c = vector<int>(n + 1), l = 0LL, r = 0LL, v = 0LL](int i, int a,
                                                                          int b) mutable {
            int best = f[i] - price;
            if (a > b || f[a] >= best) return;
            while (l > a) v += c[id[l--]]++;
            while (r < i) v += c[id[++r]]++;
            while (l < a) v -= --c[id[++l]];
            while (r > i) v -= --c[id[r--]];
            for (; a <= b && f[a] < best; ++a) {
                int q = f[a] + v;
                if (q < best) best = q, p[i] = a;
                v -= --c[id[++l]];
            }
            f[i] = best + price;
        };
        // 旧切点按先序扫，新切点按中序扫，各用一个窗口。
        auto fresh = old;
        auto rec = [&](auto&& self, int l, int r) -> void {
            if (l == r) return;
            int m = (l + r) / 2;
            // f[r] 已考虑 [0,l) 的切点。先补 m，再用 [l,m] 更新 r。
            old(m, max(1LL, p[l - 1]), p[r]);
            self(self, l, m);
            fresh(r, max(l, p[m]), m);
            self(self, m + 1, r);
        };
        rec(rec, 1, n);
        int s = 0;
        for (int i = n; i; i = p[i]) ++s;
        int cost = f[n] - (s - 1) * price;
        if (s == k) return cost;
        if (s < k)
            lo = s, x = cost;
        else
            hi = s, y = cost;
        // x 与 y 是分 lo、hi 段的原价。下次收费取这段边际收益的均值。
        int z = (x - y) / (hi - lo);
        if (price == z) return f[n] - (k - 1) * price;
        price = z;
    }
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    cout << min_equal_pairs(a, k).value_or(-1) << '\n';
}
