// 读一个小写字符串。对每个前缀，输出它的非空回文后缀数量。
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct PalindromeTree {
    struct Node {
        int len = 0, ends = 0, pos = 0;
        int32_t link = 1, suffixes = 0, head = 0, next = 0;
        unsigned mask = 0;
        char c = 0;
    };
    vector<Node> st = vector<Node>(2);
    vector<int32_t> history, quick;
    array<array<int32_t, 26>, 2> root{};
    string text;
    int last = 0;
    explicit PalindromeTree(string_view s = {}, bool rollback = false) {
        st[1].len = -1;
        st.reserve(s.size() * 2 + 2);
        if (rollback) {
            history.reserve(s.size() + 2);
            history.push_back(0);
        }
        for (char c : s) append(c);
    }
    int go(int p, int x) const {
        if (p < 2) return root[p][x];
        for (int u = st[p].head; u; u = st[u].next)
            if (st[u].c == 'a' + x) return u;
        return 0;
    }
    // 每个可能的前导字母只存一次，单字母直接指向失配后缀。
    int direct(int p, int x) const {
        auto& a = st[p];
        unsigned b = 1u << x;
        if (!(a.mask & b)) return 1;
        return a.mask == b ? a.link : quick[a.pos + popcount(a.mask & (b - 1))];
    }
    int extendible(int p, char c) const {
        int i = ssize(text) - 2 - st[p].len;
        return i >= 0 && text[i] == c ? p : direct(p, c - 'a');
    }
    int append(char c) {
        assert('a' <= c && c <= 'z');
        if (!history.empty()) history.push_back(last);
        text.push_back(c);
        int x = c - 'a', p = extendible(last, c), u = go(p, x);
        if (!u) {
            if (st.size() > INT32_MAX) throw length_error("PalindromeTree");
            int32_t q = p == 1 ? 0 : go(extendible(st[p].link, c), x);
            u = st.size();
            st.push_back({st[p].len + 2, 0, ssize(quick), q, st[q].suffixes + 1, 0,
                          st[p].head, 0, c});
            st[p].head = u;
            if (p < 2) root[p][x] = u;

            int y = text[ssize(text) - 1 - st[q].len] - 'a';
            st[u].mask = st[q].mask | (1u << y);
            if (!has_single_bit(st[u].mask))
                for (unsigned b = st[u].mask; b; b &= b - 1) {
                    int i = countr_zero(b);
                    quick.push_back(i == y ? q : direct(q, i));
                }
        }
        ++st[u].ends;
        return last = u;
    }
    bool pop() {
        if (history.size() < 2) return false;
        int u = exchange(last, history.back());
        history.pop_back();
        if (!--st[u].ends) {
            int p = extendible(last, text.back());
            st[p].head = st[u].next;
            if (p < 2) root[p][text.back() - 'a'] = 0;
            quick.resize(st[u].pos);
            st.pop_back();
        }
        text.pop_back();
        return true;
    }
    vector<int> occurrences() const {
        vector<int> cnt(st.size());
        for (int i = ssize(st) - 1; i >= 2; --i) {
            cnt[i] += st[i].ends;
            cnt[st[i].link] += cnt[i];
        }
        return cnt;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    PalindromeTree t;
    for (int i = 0; i < ssize(s); ++i) {
        int p = t.append(s[i]);
        cout << (i ? " " : "") << t.st[p].suffixes;
    }
    cout << '\n';
}
