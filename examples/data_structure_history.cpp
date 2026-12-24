// 输入 n,q、数组和 q 次操作。C l r d 区间加并推进时间，B t 回退并丢弃后续。
// Q l r 查询当前区间和，H l r t 查询时刻 t 的区间和，初始时刻为 0。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;
using u128 = __uint128_t;

struct PersistentRangeAdd {
    struct Node {
        int32_t left, right;
        int tag;
        u128 sum;
    };
    deque<Node> tr{{}};
    // 极大编码保留给旁表。每次新标记至少消耗一个池下标。
    static constexpr int key = LLONG_MAX - INT32_MAX;
    vector<i128> big;
    i128 get(int x) const { return x < key ? x : big[x - key]; }
    int pack(i128 x) {
        if (LLONG_MIN <= x && x < key) return x;
        if (big.empty() || big.back() != x) big.push_back(x);
        return key + ssize(big) - 1;
    }
    vector<int32_t> root{0};
    vector<i128> pre;
    int n;

    PersistentRangeAdd(int n) : n(n) {}
    PersistentRangeAdd(const vector<int>& a)
        : pre(a.size()), n(max<int>(0, ssize(a) - 1)) {
        for (int i = 1; i <= n; ++i) pre[i] = pre[i - 1] + a[i];
    }
    int add(int version, int l, int r, int v) {
        int p = root[version];
        root.push_back(v ? modify(p, 1, n, l, r, v) : p);
        return ssize(root) - 1;
    }
    i128 sum(int version, int l, int r) const {
        return (pre.empty() ? 0 : pre[r] - pre[l - 1]) + query(root[version], 1, n, l, r);
    }

    // 初值只查前缀和，树中只存各版本的增量。
    int modify(int p, int l, int r, int a, int b, int v) {
        int q = tr.size();
        if (q > INT32_MAX) throw length_error("PersistentRangeAdd");
        auto& t = tr.emplace_back(tr[p]);
        t.sum += (u128)v * (b - a + 1);
        if (l == a && r == b)
            t.tag = pack(get(t.tag) + v);
        else {
            int m = midpoint(l, r);
            if (a <= m) t.left = modify(t.left, l, m, a, min(m, b), v);
            if (m < b) t.right = modify(t.right, m + 1, r, max(m + 1, a), b, v);
        }
        return q;
    }
    u128 query(int p, int l, int r, int a, int b) const {
        if (!p) return 0;
        auto& t = tr[p];
        if (l == a && r == b) return t.sum;
        u128 s = (u128)get(t.tag) * (b - a + 1);
        int m = midpoint(l, r);
        if (a <= m) s += query(t.left, l, m, a, min(m, b));
        if (m < b) s += query(t.right, m + 1, r, max(m + 1, a), b);
        return s;
    }
};

inline string to_decimal(i128 x) {
    char s[40], *p = s + 40;
    constexpr int b = 1'000'000'000'000'000'000LL;
    // 每份余数加上 b 得 19 位。只留下后 18 位，最高的 1 由下一份覆盖。
    while (x != int64_t(x)) {
        to_chars(p - 19, p, b + abs(int64_t(x % b)));
        p -= 18, x /= b;
    }
    char a[20];
    return {copy_backward(a, to_chars(a, a + 20, int64_t(x)).ptr, p), s + 40};
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    PersistentRangeAdd tree(a);
    vector<int> versions{0};
    while (q--) {
        char op;
        int l, r, d, t;
        cin >> op;
        if (op == 'B') {
            cin >> t;
            versions.resize(t + 1);
        } else if (op == 'C') {
            cin >> l >> r >> d;
            versions.push_back(tree.add(versions.back(), l, r, d));
        } else {
            cin >> l >> r;
            int version = versions.back();
            if (op == 'H') {
                cin >> t;
                version = versions[t];
            }
            cout << to_decimal(tree.sum(version, l, r)) << '\n';
        }
    }
}
