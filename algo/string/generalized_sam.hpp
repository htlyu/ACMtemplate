#ifndef ACM_STRING_SUFFIX_AUTOMATON
#define ACM_STRING_SUFFIX_AUTOMATON
// 稠密版存小写字母编号，稀疏版存整数。
template <bool Sparse> struct BasicSam {
    struct State {
        int32_t len = 0, link = -1;
        int ends = 0;
        int32_t to = 0; // 独子直接存，分叉后存转移行的相反数。
        conditional_t<Sparse, int, int32_t> c = 0;
    };
    vector<State> st{{}};
    int total = 0;
    vector<conditional_t<Sparse, map<int, int32_t>, array<int32_t, 26>>> row{{}};

    explicit BasicSam(string_view s = {}) {
        st.reserve(2 * s.size() + 1);
        row.reserve(s.size());
        insert(s);
    }

    static int symbol(char c) { return Sparse ? (unsigned char)c : c - 'a'; }

    int go(int p, int x) const {
        assert(Sparse || (0 <= x && x < 26));
        const auto& a = st[p];
        if (a.to >= 0) return a.c == x ? a.to : 0;
        const auto& t = row[-a.to];
        if constexpr (Sparse) {
            auto it = t.find(x);
            return it == t.end() ? 0 : it->second;
        } else
            return t[x];
    }

    // q 为零时补边，否则分裂。递归时已遇到旧边，只会再分裂一次。
    int extend(int p, int x, int w = 1) {
        int q = go(p, x), len = st[p].len + 1LL;
        if (q && st[q].len == len) {
            st[q].ends += (u64)w;
            return q;
        }
        int u = st.size();
        if (u > INT32_MAX) throw length_error("BasicSam");
        st.push_back(q ? st[q] : State{});
        auto& a = st.back();
        a.len = len;
        a.ends = w;
        if (q) st[q].link = u;
        if (a.to < 0) {
            row.push_back(row[-a.to]);
            a.to = 1 - ssize(row);
        }
        do {
            auto& t = st[p];
            if (t.to > 0 && !q) {
                row.emplace_back();
                row.back()[t.c] = t.to;
                t.to = 1 - ssize(row);
            }
            if (t.to < 0)
                row[-t.to][x] = u;
            else
                t.c = x, t.to = u;
            p = t.link;
        } while (p >= 0 && go(p, x) == q);
        if (!q) {
            int v = p < 0 ? 0 : extend(p, x, 0);
            st[u].link = v;
            total += len - st[v].len;
        }
        return u;
    }

    int insert(string_view s) {
        int p = 0;
        for (char c : s) p = extend(p, symbol(c));
        return p;
    }

    // 每点等自己的贡献与所有儿子到齐，最后一次到访负责继续上传。
    vector<int> occurrences() const {
        int n = st.size();
        vector<int> cnt(n);
        vector<int32_t> deg(n);
        for (int i = 1; i < n; ++i) ++deg[st[i].link];
        for (int i = n - 1; i; --i) {
            cnt[i] += (u64)st[i].ends;
            for (int u = i; u && !deg[u]--; u = st[u].link)
                cnt[st[u].link] += (u64)cnt[u];
        }
        return cnt;
    }

    i128 distinct() const { return total; }

    vector<array<int, 2>> matches(string_view s) const {
        vector<array<int, 2>> ans;
        ans.reserve(s.size());
        int p = 0, len = 0;
        for (char c : s) {
            int x = symbol(c), q;
            while (!(q = go(p, x)) && p) {
                p = st[p].link;
                len = st[p].len;
            }
            len = q ? len + 1 : 0;
            p = q;
            ans.push_back({p, len});
        }
        return ans;
    }
};

using SuffixAutomaton = BasicSam<false>;
using SparseSam = BasicSam<true>;
#endif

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

#ifndef ACM_STRING_GENERALIZED_SAM
#define ACM_STRING_GENERALIZED_SAM
// 只在分叉时入队。中间的独子路径按一个串连续扩展。
inline SuffixAutomaton generalized_sam(const Trie& trie) {
    SuffixAutomaton sam;
    sam.st.reserve(2 * trie.tr.size());
    sam.row.reserve(trie.tr.size());
    vector<array<int32_t, 2>> q{{0, 0}};
    q.reserve(trie.row.size());
    for (int i = 0; i < ssize(q); ++i) {
        auto [u, p] = q[i];
        for (int x = 0; x < 26; ++x) {
            int s = p, y = x;
            for (int v = trie.step(u, 'a' + x); v > 0;) {
                auto& t = trie.tr[v];
                s = sam.extend(s, y, t.pass);
                if (t.to < 0) q.push_back({(int32_t)v, (int32_t)s});
                y = t.c - 'a';
                v = t.to;
            }
        }
    }
    return sam;
}
#endif
