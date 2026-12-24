#ifndef ACM_STRING_TRIE
#define ACM_STRING_TRIE
struct Trie {
    struct Node {
        int32_t to = 0; // 正数为独子，负数为转移行的相反数。
        char c = 0;
        int terminal = 0, pass = 0;
    };
    vector<Node> tr{{}};
    vector<array<int32_t, 26>> row{{}};
    int step(int u, char c) const {
        assert('a' <= c && c <= 'z');
        auto& t = tr[u];
        return t.to < 0 ? row[-t.to][c - 'a'] : t.c == c ? t.to : 0;
    }
    int insert(string_view s, int w = 1) {
        int u = 0;
        tr[u].pass += w;
        for (char c : s) {
            int v = step(u, c);
            if (!v) {
                if (tr.size() > INT32_MAX) throw length_error("Trie");
                if (tr.size() == tr.capacity())
                    tr.reserve(tr.size() + max(s.size(), tr.size()));
                auto& t = tr[u];
                v = tr.size();
                if (t.to > 0) {
                    row.emplace_back();
                    row.back()[t.c - 'a'] = t.to;
                    t.to = 1 - ssize(row);
                }
                if (!t.to)
                    t.c = c, t.to = v;
                else
                    row[-t.to][c - 'a'] = v;
                tr.emplace_back();
            }
            tr[u = v].pass += w;
        }
        tr[u].terminal += w;
        return u;
    }
    int find(string_view s) const {
        int u = 0;
        for (char c : s)
            if (!(u = step(u, c))) return -1;
        return u;
    }
    int count(string_view s) const {
        int u = find(s);
        return u < 0 ? 0 : tr[u].terminal;
    }
};
#endif
