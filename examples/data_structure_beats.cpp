// 区间最值操作（洛谷 P6242）。输入 n,q、数组和 q 次 op l r [v]。
// 1 加 v，2 逐项取 min，3 查询区间和，4 查询最大值，5 查询历史最大值。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using i128 = __int128_t;

struct SegmentBeats {
    struct Point {
        int x = 0, h = LLONG_MIN, c = 0;
    };
    struct Node {
        i128 sum = 0;
        int mx = LLONG_MIN, mn = LLONG_MAX, history = LLONG_MIN;
        int count = 0, high_count = count, low_count = count;
        int second_max = LLONG_MIN, second_min = LLONG_MAX;
        // old 是上次下传或合并时的次大。三个标记是各组本轮的绝对峰值。
        int old = 0, caps = 0;
        int high = LLONG_MIN, low = LLONG_MIN, mid = LLONG_MIN;
        Point operator()(int x) const {
            if (mx == mn || x > old) return {mx, high, caps};
            // 中间组只平移，与次大的距离固定。最低组可被抬升，距离只减。
            u64 d = u64(old) - x;
            if (d >= u64(second_max) - mn) return {mn, low, 0};
            return {(int)(second_max - d), (int)(mid - d), 0};
        }
    };
    static constexpr int B = 16;
    int n;
    vector<Node> tr;
    vector<Point> leaf;
    // t 可以就是 a，两个极值要最后写。
    static void merge(Node& t, const Node& a, const Node& b) {
        t.history = max(a.history, b.history);
        t.sum = a.sum + b.sum;
        t.count = a.count + b.count;
        int hi = max(a.mx, b.mx);
        int lo = min(a.mn, b.mn);

        t.high_count =
            (a.mx >= b.mx ? a.high_count : 0) + (b.mx >= a.mx ? b.high_count : 0);
        t.low_count = (a.mn <= b.mn ? a.low_count : 0) + (b.mn <= a.mn ? b.low_count : 0);
        t.second_max =
            max(a.mx == hi ? a.second_max : a.mx, b.mx == hi ? b.second_max : b.mx);
        t.second_min =
            min(a.mn == lo ? a.second_min : a.mn, b.mn == lo ? b.second_min : b.mn);

        t.old = t.second_max;
        t.mx = hi;
        t.mn = lo;
    }
    static void apply(Node& t, const auto& f) {
        if (!t.count) return;

        auto move = [&](int& x, int& h, int k) {
            auto [y, z, c] = f(x);
            h = max(h, z);
            t.sum += (i128(y) - exchange(x, y)) * k;
            return c;
        };
        t.caps += move(t.mx, t.high, t.high_count);
        t.history = max(t.history, t.high);
        if (t.high_count == t.count)
            t.mn = t.mx;
        else {
            move(t.mn, t.low, t.low_count);
            move(t.second_max, t.mid, t.count - t.high_count - t.low_count);
            t.second_min = f(t.second_min).x;
        }
    }
    template <char op> Node walk(int l, int r, int v = 0, const int* a = nullptr) {
        Node ans;
        auto change = [&](int x) -> Point {
            int y = op == '+' ? x + v : op == '<' ? min(x, v) : max(x, v);
            return {y, max(x, y), op == '<' && x > v};
        };
        auto go = [&](auto self, int p, int L, int R) -> void {
            auto& t = tr[p];
            if (op != '=' && !t.count) return;
            if ((op == '<' && t.mx <= v) || (op == '>' && t.mn >= v)) return;
            bool cut = op == '<' ? v <= t.second_max : op == '>' && v >= t.second_min;
            if (op != '=' && l <= L && R <= r && l != r && (!cut || t.mx == t.mn)) {
                if (op == '?')
                    merge(ans, ans, t);
                else
                    apply(t, change);
                return;
            }
            if (R - L < B) {
                Node z;
                for (int i = op == '?' ? max(l, L) : L; i <= (op == '?' ? min(r, R) : R);
                     ++i) {
                    auto [x, h, c] = leaf[i];
                    bool hit = l <= i && i <= r;
                    if (op == '=' && hit)
                        x = h = a ? a[i] : v, c = 0;
                    else {
                        // 未激活的点才会超过自己的历史峰值。
                        if (x > h) continue;
                        auto shift = [&](Point s) {
                            x = s.x;
                            h = max(h, s.h);
                            c += s.c;
                        };
                        if (t.high != LLONG_MIN) shift(t(x));
                        if (op != '?' && op != '=' && hit) shift(change(x));
                    }
                    if (op != '?') leaf[i] = {x, h, c};
                    auto& y = op == '?' ? ans : z;
                    merge(y, y, {x, x, x, h, 1});
                    if (op == '?' && l == r) ans.caps = c;
                }
                if (op != '?') t = z;
                return;
            }
            int m = (L + R) / 2;
            auto &x = tr[p * 2], &y = tr[p * 2 + 1];
            if (t.high != LLONG_MIN) {
                apply(x, t);
                apply(y, t);
                t.high = t.low = t.mid = LLONG_MIN;
                // 局部查询下推后不再合并，也必须换成新的基准。
                t.caps = 0;
                t.old = t.second_max;
            }
            if (l <= m) self(self, p * 2, L, m);
            if (m < r) self(self, p * 2 + 1, m + 1, R);
            if (op != '?') merge(t, x, y);
        };
        if (n) go(go, 1, 1, n);
        return ans;
    }
    explicit SegmentBeats(int n)
        : n(n), tr(2 * bit_ceil((u64(n) + B - 1) / B)), leaf(u64(n) + 1) {}
    explicit SegmentBeats(const vector<int>& a)
        : SegmentBeats(max<int>(0, ssize(a) - 1)) {
        walk<'='>(1, n, 0, a.data());
    }
    void insert(int i, int v) { walk<'='>(i, i, v); }
    void add(int l, int r, int v) { walk<'+'>(l, r, v); }
    void chmin(int l, int r, int v) { walk<'<'>(l, r, v); }
    void chmax(int l, int r, int v) { walk<'>'>(l, r, v); }
    Node query(int l, int r) { return walk<'?'>(l, r); }
    int cap_count(int i) { return query(i, i).caps; }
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
    SegmentBeats tree(a);
    while (q--) {
        int op, l, r, v;
        cin >> op >> l >> r;
        if (op <= 2) {
            cin >> v;
            if (op == 1)
                tree.add(l, r, v);
            else
                tree.chmin(l, r, v);
        } else {
            auto t = tree.query(l, r);
            if (op == 3)
                cout << to_decimal(t.sum) << '\n';
            else
                cout << (op == 4 ? t.mx : t.history) << '\n';
        }
    }
}
