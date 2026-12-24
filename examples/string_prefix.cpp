// 前缀函数询问。读主串和 q 个后缀，分别输出临时追加后各新位置的前缀函数值。
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct KmpAutomaton {
    // 第 i 行保存状态 i-1 的转移，0 号行全空。每次复制三层三叉表的一条路径。
    struct Row {
        array<int32_t, 3> a{}, b{}, c{};
        int32_t back = 0;
    };
    deque<Row> go{{}};

    explicit KmpAutomaton(string_view s = {}) {
        for (char c : s) append(c);
    }

    int step(int i, int x) const {
        int u = i + 1 < ssize(go) ? i + 1 : go.back().back;
        u = go[u].a[x / 9];
        u = go[u].b[x / 3 % 3];
        return go[u].c[x % 3];
    }

    int append(char c) {
        assert('a' <= c && c <= 'z');
        int x = c - 'a', n = go.size();
        if (n > INT32_MAX) throw length_error("KmpAutomaton");
        auto a = go[go.back().back].a;
        auto b = go[exchange(a[x / 9], n)].b;
        auto y = go[exchange(b[x / 3 % 3], n)].c;
        int p = exchange(y[x % 3], n);
        go.push_back({a, b, y, static_cast<int32_t>(p + 1)});
        return p;
    }

    void pop() {
        if (go.size() > 1) go.pop_back();
    }

    vector<int> query(string_view t) const {
        // 只在临时后缀上沿本次结果回退，其余失配交给原表。
        int n = ssize(go) - 1, j = n;
        vector<int> p(t.size());
        for (int i = 0; i < ssize(t); ++i) {
            char c = t[i];
            assert('a' <= c && c <= 'z');
            while (j > n && t[j - n] != c) j = p[j - n - 1];
            if (i && j >= n && t[j - n] == c)
                ++j;
            else
                j = step(j, c - 'a');
            p[i] = j;
        }
        return p;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int q;
    cin >> s >> q;
    KmpAutomaton automaton(s);
    while (q--) {
        string t;
        cin >> t;
        auto pi = automaton.query(t);
        for (int i = 0; i < ssize(pi); ++i) cout << (i ? " " : "") << pi[i];
        cout << '\n';
    }
}
