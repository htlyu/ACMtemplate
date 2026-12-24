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
