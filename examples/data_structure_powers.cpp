// 输入 n,q、数组和操作，位置从 1 开始。I p v 在 p 前插入（长度加一为末尾），
// D p 删除，R p v 赋值。Q l r k 求区间内 a[i]*(i-l+1)^k 之和。
// 0≤k≤10，保证全部十阶以内的中间结果在 i128 内。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using i128 = __int128_t;
using u128 = __uint128_t;

// K=0 另支持区间加与翻转。编号按插入先后，删除后位置为零。
template <int K = 0> struct SequenceTreap {
    static_assert(0 <= K && K <= 10);
    struct Node {
        array<int32_t, 2> c{};
        int32_t fa = 0, n = 0;
        int v = 0, mx = LLONG_MIN;
        bool rev = false;
        u64 key;
        array<u128, K + 1> s{};
    };
    vector<Node> tr{{}};
    int root = 0, mod;
    mt19937_64 rng;
    uint8_t C[K + 1][K + 1]{};
    explicit SequenceTreap(
        const vector<int>& a = {}, int mod = 0,
        u64 seed = chrono::steady_clock::now().time_since_epoch().count())
        : mod(mod), rng(seed) {
        assert(mod >= 0);
        for (int i = 0; i <= K; ++i)
            for (int j = 0; j <= i; ++j) C[i][j] = j ? C[i - 1][j - 1] + C[i - 1][j] : 1;
        tr.reserve(a.size() * 2);
        // 父亲链就是当前右脊。弹出时两个孩子均已就绪。
        int p = 0;
        for (int i = 1; i < ssize(a); ++i) {
            make(a[i]);
            while (p && tr[p].key < tr[i].key) {
                tr[i].c[0] = pull(p);
                p = tr[p].fa;
            }
            tr[p].c[1] = i;
            tr[i].fa = p;
            p = i;
        }
        for (; p; p = tr[p].fa) root = pull(p);
    }
    int size() const { return tr[root].n; }
    int make(int v) {
        if (tr.size() > INT32_MAX) throw length_error("SequenceTreap");
        auto& t = tr.emplace_back();
        t.v = v;
        t.key = rng();
        return tr.size() - 1;
    }
    // 右段局部下标 j 变为 d+j。把根并入右段下标 0，以秦九韶法平移。
    u128 shift(int p, int k, int d, u128 v = 0) const {
        auto& s = tr[p].s;
        if (!d && k) return s[k];
        u128 z = s[0] + v;
        if constexpr (K)
            for (int i = 1; i <= k; ++i) z = norm(z) * d + C[k][i] * s[i];
        return z;
    }
    u128 val(i128 x) const { return K && mod && x < 0 ? x % mod + mod : x; }
    // 位置至多 31 位，组合数至多 252。保留不足 96 位的余量仍能安全做下一次乘加。
    u128 norm(u128 x) const { return K && mod && (x >> 96) ? x % mod : x; }
    int pull(int x, int i = 0, u128 v = 0) {
        auto& t = tr[x];
        auto& [l, r] = t.c;
        auto &a = tr[l], &b = tr[r];
        a.fa = b.fa = x;
        t.n = 1LL + a.n + b.n;
        t.mx = max({a.mx, b.mx, t.v});
        // 右树为空时，直接把根当成左树末尾添上的一个点。
        if (!i && !r) i = t.n, v = val(t.v), t.s = a.s;
        if (i)
            for (auto& w : t.s) w = norm(w + v), v = norm(v * i);
        else {
            u128 w = val(t.v);
            for (int k = 0; k <= K; ++k) t.s[k] = norm(a.s[k] + shift(r, k, a.n + 1, w));
        }
        return x;
    }
    void apply(int p, u64 v) {
        if (!p) return;
        auto& t = tr[p];
        int old = t.mx;
        t.mx += v;
        t.s[0] += ((i128)t.mx - old) * t.n;
    }
    void push(int p) {
        if constexpr (!K) {
            auto& t = tr[p];
            auto& [l, r] = t.c;
            // 根值仍在加法前，当前最大值与旧最大值之差即待传量。
            u64 d = (u64)t.mx - max({tr[l].mx, tr[r].mx, t.v});
            if (d) {
                t.v += d;
                apply(l, d);
                apply(r, d);
            }
            if (t.rev) {
                swap(l, r);
                for (int v : t.c) tr[v].rev ^= 1;
                t.rev = false;
            }
        }
    }
    array<int32_t, 2> split(int32_t p, int k) {
        if (!k) return {0, p};
        if (k == tr[p].n) return {p, 0};
        push(p);
        auto& c = tr[p].c;
        int m = tr[c[0]].n + 1, d = k >= m;
        auto a = split(c[d], k - d * m);
        c[d] = exchange(a[!d], p);
        pull(p);
        return a;
    }
    int merge(int a, int b) {
        if (!a || !b) return a | b;
        int d = tr[a].key > tr[b].key, p = d ? a : b;
        push(p);
        auto& v = tr[p].c[d];
        v = d ? merge(v, b) : merge(a, v);
        return pull(p);
    }
    int position(int p) const {
        if (!tr[p].n) return 0;
        int k = tr[tr[p].c[0]].n + 1;
        for (;;) {
            if (tr[p].rev) k = tr[p].n + 1LL - k;
            if (p == root) return k;
            int f = tr[p].fa;
            if (tr[f].c[1] == p) k += tr[tr[f].c[0]].n + 1;
            p = f;
        }
    }
    template <char op> i128 walk(int l, int r, int v = 0) {
        assert(1 <= l && l <= r && r <= size() + (op == 'I'));
        int x = op == 'I' ? make(v) : 0;
        i128 ans = op == 'M' ? LLONG_MIN : x;
        // 右儿子中的 l 可为负，完整子树的位置偏移正好是 1-l。
        auto go = [&](auto&& f, int p, int l, int r) -> int {
            auto& t = tr[p];
            if (op == 'I' && (!p || t.key < tr[x].key)) {
                tr[x].c = split(p, l - 1);
                return pull(x);
            }
            if (l <= 1 && t.n <= r) {
                if (op == 'A') return apply(p, v), p;
                if (op == 'M') return ans = max<i128>(ans, t.mx), p;
                if (op == 'S') return ans = norm(ans + shift(p, v, 1 - l)), p;
            }
            push(p);
            auto& [a, b] = t.c;
            int i = tr[a].n + 1;
            if (l <= i && i <= r) {
                if (op == 'D') return t.n = 0, merge(a, b);
                if (op == 'C') ans = val((i128)v - exchange(t.v, v));
                if (op == 'A') t.v += v;
                if (op == 'M') ans = max<i128>(ans, t.v);
                if (op == 'S') ans = norm(ans + shift(0, v, i - l + 1, val(t.v)));
            }
            if (l < i + (op == 'I')) a = f(f, a, l, r);
            if (i < r) b = f(f, b, l - i, r - i);
            return op == 'M' || op == 'S' ? p : pull(p, op == 'C' ? l : 0, ans);
        };
        root = go(go, root, l, r);
        return op == 'S' && mod ? (ans % mod + mod) % mod : ans;
    }
    int insert(int i, int v) { return walk<'I'>(i, i, v); }
    void erase(int i) { walk<'D'>(i, i); }
    void set(int i, int v) { walk<'C'>(i, i, v); }
    void add(int l, int r, int v)
        requires(K == 0)
    {
        walk<'A'>(l, r, v);
    }
    void reverse(int l, int r)
        requires(K == 0)
    {
        assert(1 <= l && l <= r && r <= size());
        auto [a, b] = split(root, l - 1);
        auto [p, c] = split(b, r - l + 1);
        tr[p].rev ^= 1;
        root = merge(merge(a, p), c);
    }
    int maximum(int l, int r) { return walk<'M'>(l, r); }
    int at(int i) { return maximum(i, i); }
    i128 weighted_sum(int l, int r, int k = 0) {
        assert(0 <= k && k <= K);
        return walk<'S'>(l, r, k);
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
    SequenceTreap<10> tree(a);
    while (q--) {
        char op;
        int p, v, k;
        cin >> op >> p;
        if (op == 'D')
            tree.erase(p);
        else {
            cin >> v;
            if (op == 'I')
                tree.insert(p, v);
            else if (op == 'R')
                tree.set(p, v);
            else {
                cin >> k;
                cout << to_decimal(tree.weighted_sum(p, v, k)) << '\n';
            }
        }
    }
}
