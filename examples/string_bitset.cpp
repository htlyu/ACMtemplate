// CF914F。读小写串和 q 个操作。1 i c 修改字符，2 l r t 查询 t 在闭区间 [l,r]
// 中的出现次数。输入下标从 1 开始，模板中统一换成从 0 开始的半开区间。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using u128 = __uint128_t;

struct BitsetMatcher {
    string text;
    array<vector<u64>, 26> m;
    static int symbol(char c) {
        assert('a' <= c && c <= 'z');
        return c - 'a';
    }
    explicit BitsetMatcher(string_view s) : text(s) {
        for (auto& a : m) a.resize(s.size() / 64 + 2);
        for (int i = 0; i < ssize(s); ++i) m[symbol(s[i])][i / 64] |= 1ULL << (i % 64);
    }
    void set(int i, char c) {
        assert(0 <= i && i < ssize(text));
        u64 b = 1ULL << (i % 64);
        m[symbol(exchange(text[i], c))][i / 64] ^= b;
        m[symbol(c)][i / 64] ^= b;
    }
    void blocks(int l, int r, string_view p, auto visit) const {
        assert(0 <= l && l <= r && r <= ssize(text));
        int last = r - ssize(p), pivot = ssize(p) - 1, budget = (r - l) / 2;
        for (int i = l / 64 * 64; i <= last; i += 64) {
            // 旧块内的起点均已完整检查，从下一个块重新跑 KMP。
            if (budget < 0) {
                vector<int> f(p.size() + 1);
                auto advance = [&](int j, char c) {
                    while (j && p[j] != c) j = f[j];
                    return j + (p[j] == c);
                };
                for (int j = 1; j < ssize(p); ++j) f[j + 1] = advance(f[j], p[j]);
                for (int j = 0; i < r; ++i)
                    if ((j = advance(j, text[i])) == ssize(p)) {
                        if (visit(i + 1 - j, 1)) break;
                        j = f[j];
                    }
                return;
            }
            int j = 0, k = i / 64;
            u64 b = p.empty() ? ~0ULL : m[symbol(p[j++])][k];
            if (j < ssize(p)) {
                auto& a = m[symbol(p[j++])];
                b &= (a[k] >> 1 | a[k + 1] << 63);
            }
            if (i < l) b &= ~0ULL << (l - i);
            if (i + 63 > last) b &= ~0ULL >> (i + 63 - last);
            // 留住使整块落空的偏移，下个块检查完头两个字母后先试它。
            for (; b && j < ssize(p); ++j) {
                auto& a = m[symbol(p[pivot])];
                int q = k + pivot / 64;
                b &= ((u128)a[q + 1] << 64 | a[q]) >> (pivot % 64);
                if (b && ++pivot >= ssize(p)) pivot = 2;
            }
            budget -= j;
            if (b && visit(i, b)) break;
        }
    }
    int count(int l, int r, string_view p) const {
        int ans = 0;
        blocks(l, r, p, [&](int, u64 b) {
            ans += popcount(b);
            return false;
        });
        return ans;
    }
    int shortest(int k, string_view p) const {
        if (k <= 0) return 0;
        if (k > ssize(text) - ssize(p) + 1) return -1;
        vector<int> a(k);
        int h = 0, n = 0, best = LLONG_MAX;
        blocks(0, text.size(), p, [&](int i, u64 b) {
            for (; b; b &= b - 1) {
                int x = i + countr_zero(b);
                a[h++] = x;
                if (h == k) h = 0;
                if (++n >= k) best = min(best, x - a[h]);
                if (best == k - 1) return true;
            }
            return false;
        });
        return best == LLONG_MAX ? -1 : best + ssize(p);
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int q;
    cin >> s >> q;
    BitsetMatcher matcher(s);
    while (q--) {
        int op, l;
        cin >> op >> l;
        if (op == 1) {
            char c;
            cin >> c;
            matcher.set(l - 1, c);
        } else {
            int r;
            string t;
            cin >> r >> t;
            cout << matcher.count(l - 1, r, t) << '\n';
        }
    }
}
