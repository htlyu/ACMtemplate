// CF710F。读 q 次在线操作，1 s 增加，2 s 删除，3 t 输出所有模式在 t 中的出现次数和。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

struct AhoCorasick {
    struct Node {
        array<int32_t, 26> go{};
        u64 score = 0; // 中间权值按模 2^64 累加。
    };
    vector<Node> tr{{}};
    vector<int32_t> fail{0}, ends;

    static int symbol(char c) {
        assert('a' <= c && c <= 'z');
        return c - 'a';
    }
    explicit AhoCorasick(const vector<string>& words, const vector<int>& weight = {},
                         int first = 0)
        : ends(words.size() - first) {
        vector<int> active(ends.size());
        iota(active.begin(), active.end(), first);
        for (int d = 0; !active.empty(); ++d) {
            // 失配状态已完成，直接继承整行转移与后缀权值。
            while (tr.size() < fail.size()) tr.push_back(tr[fail[tr.size()]]);
            int m = 0;
            size_t cap = tr.size();
            for (int i : active) {
                auto& u = ends[i - first];
                if (d == ssize(words[i])) {
                    tr[u].score += weight.empty() ? 1 : weight[i];
                    continue;
                }
                auto& v = tr[u].go[symbol(words[i][d])];
                // 本层真儿子的编号从 tr.size() 起，旧值恰是失配目标。
                if (v < ssize(tr)) {
                    if (fail.size() > INT32_MAX) throw length_error("AhoCorasick");
                    cap += words[i].size() - d;
                    fail.push_back(v);
                    v = fail.size() - 1;
                }
                u = v;
                active[m++] = i;
            }
            // 同层新儿子的剩余路径两两不交，cap 是最终状态数的下界。
            if (fail.size() > tr.capacity()) tr.reserve(max(cap, 2 * tr.size()));
            active.resize(m);
        }
    }
    vector<int> occurrences(string_view s) const {
        vector<int> cnt(tr.size()), ans(ends.size());
        int u = 0;
        cnt[0] = 1;
        for (char c : s) ++cnt[u = tr[u].go[symbol(c)]];
        for (int i = ssize(tr) - 1; i; --i) cnt[fail[i]] += cnt[i];
        for (int i = 0; i < ssize(ans); ++i) ans[i] = cnt[ends[i]];
        return ans;
    }
    int total(string_view s) const {
        int u = 0;
        u64 ans = tr[0].score;
        for (char c : s) ans += tr[u = tr[u].go[symbol(c)]].score;
        return ans;
    }
};

struct DynamicAho {
    vector<string> words;
    vector<int> weight;
    vector<AhoCorasick> groups;

    void add(string s, int delta = 1) {
        words.push_back(move(s));
        weight.push_back(delta);
        int n = words.size();
        // 末尾 lowbit(n) 条合成一组，进位只弹旧自动机。
        for (int x = n; !(x & 1); x >>= 1) groups.pop_back();
        groups.emplace_back(words, weight, n & (n - 1));
    }
    int total(string_view s) const {
        u64 ans = 0;
        for (auto& g : groups) ans += g.total(s);
        return ans;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    DynamicAho ac;
    while (q--) {
        int op;
        string s;
        cin >> op >> s;
        if (op == 3)
            cout << ac.total(s) << endl;
        else
            ac.add(move(s), op == 1 ? 1 : -1);
    }
}
