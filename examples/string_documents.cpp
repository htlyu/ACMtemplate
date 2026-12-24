// CF666E。读文本、m 个文档和 q 条询问 l,r,i,j（从 1 起的闭区间）。
// 在文档 l..r 中寻找文本子串 i..j 出现最多的文档，输出最小编号和出现次数。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

struct SamEndpos {
    using I = int32_t;
    struct State {
        I len = 0, link = -1, root = 0, jump = 0;
    };
    struct Node {
        array<I, 2> ch{};
        I data = 0, win = 0;
        int cnt() const { return data < 0 ? ~data : data >> 5; }
    };
    vector<State> st{{}};
    vector<array<I, 2>> match;
    vector<Node> tr{{}};
    int m;
    bool positions;

    I node(Node t) {
        if (tr.size() > INT32_MAX) throw length_error("SamEndpos");
        tr.push_back(t);
        return tr.size() - 1;
    }

    // 负下标 -i 是只有一次的标签 i。大计数另按位取反存，分叉层由孩子恢复。
    I mark(int n, int k = 0) const { return n < (1LL << 26) ? 32 * n + k : ~n; }
    I cnt(I p) const { return p < 0 ? 1 : tr[p].cnt(); }
    I win(I p) const { return p > 0 && tr[p].ch[0] ? tr[p].win : p; }
    I id(I w) const { return w < 0 ? -w : tr[w].win; }
    I better(I x, I y) const { return cnt(x) >= cnt(y) ? x : y; }
    I height(I p) const {
        if (p <= 0) return 0;
        if (tr[p].data >= 0) return tr[p].data & 31;
        auto [l, r] = tr[p].ch;
        return bit_width(unsigned(id(win(l)) ^ id(win(r))));
    }
    I merge(I a, I b, int first) {
        if (!a || !b) return a | b;
        I x = id(win(a)), y = id(win(b)), n = cnt(a) + cnt(b),
          k = bit_width(unsigned(x ^ y));
        I l = height(a), r = height(b);
        k = max({k, l, r});
        Node z{{}, mark(n, k), x};
        if (k) {
            auto side = [&](I p, I i, I h) {
                if (h == k) return tr[p].ch;
                array<I, 2> c{};
                c[i >> (k - 1) & 1] = p;
                return c;
            };
            auto u = side(a, x, l), v = side(b, y, r);
            I p = merge(u[0], v[0], first), q = merge(u[1], v[1], first);
            z.ch = {p, q};
            z.win = better(win(p), win(q));
        }
        // 只能覆盖本轮新建且已在目标层的左根，否则会破坏旧版本或形成自环。
        if (a >= first && l == k) return tr[a] = z, a;
        return node(z);
    }

    explicit SamEndpos(string_view s) : SamEndpos(s, {}, true) {}
    SamEndpos(string_view s, const vector<string>& words, bool pos = false)
        : m(pos ? s.size() : words.size()), positions(pos) {
        int n = positions ? m : 0, docs = n;
        if (!positions)
            for (auto& w : words) n += w.size(), docs += !w.empty();
        if (max(n, m) > INT32_MAX) throw length_error("SamEndpos");
        if (!n || (positions && s.find_first_not_of(s[0]) == s.npos)) return;
        match.resize(s.size());
        int width = bit_width((u64)m);
        vector<array<I, 2>> tag(1);
        if (!positions) tag.reserve(1 + n);
        // 每个非空标签前缀都会少一次合并，按相邻标签的最高异位扣减。
        int bound = 1 + n * (width + 1), last[26]{};
        vector<array<I, 26>> go(1);
        int cap = positions ? 2 * n + 1 : 2 * (n - docs) + min(docs, 26LL) + 1;
        cap = min(cap, 1LL + INT32_MAX);
        go.reserve(cap);
        st.reserve(cap);
        auto extend = [&](auto&& self, int p, int x) -> I {
            if (p < 0) return 0;
            I q = go[p][x], len = st[p].len + 1;
            if (q && st[q].len == len) return q;
            if (st.size() > INT32_MAX) throw length_error("SamEndpos");
            I u = st.size();
            st.push_back({len, st[q].link});
            go.push_back(q ? go[q] : array<I, 26>{});
            if (q) st[q].link = u;
            do {
                go[p][x] = u;
                p = st[p].link;
            } while (p >= 0 && go[p][x] == q);
            if (!q) st[u].link = self(self, p, x);
            return u;
        };
        // 全部倒读。单串贴原串起点，多串贴文档号，文本最后只匹配。
        for (int t = positions ? 0 : m; t >= 0; --t) {
            string_view w = t ? string_view(words[t - 1]) : s;
            I p = 0, len = 0;
            for (int j = ssize(w); j--;) {
                int x = w[j] - 'a';
                assert(0 <= x && x < 26);
                if (t || positions) {
                    int id = t ? t : j + 1, prev = exchange(last[x], id);
                    bound -= prev ? bit_width((u64)(id ^ prev)) : width + 1;
                    p = extend(extend, p, x);
                    auto& r = st[p].root;
                    if (r) {
                        int z = r < 0 ? -r : tag[r][1];
                        bound -= width - bit_width(unsigned(id ^ z));
                        tag.push_back({r, I(id)});
                        r = ssize(tag) - 1;
                    } else
                        r = -id;
                    ++len;
                } else {
                    while (p && !go[p][x]) len = st[p = st[p].link].len;
                    p = go[p][x];
                    len = p ? len + 1 : 0;
                }
                if (!t) match[j] = {p, len};
            }
        }
        decltype(go)().swap(go);
        tr.reserve(min(bound, 1LL + INT32_MAX));
        // 直接标签链递增。先读完所有比 lim 更低的相邻分叉。
        auto head = [&](I v) { return v > 0 ? tag[v][1] : -v; };
        auto unpack = [&](auto&& self, I& p, I lim) -> I {
            I u = -head(p);
            while (p > 0) {
                I t = tag[p][0], k = bit_width(unsigned(tag[p][1] ^ head(t)));
                if (k >= lim) break;
                p = t;
                I v = self(self, p, k);
                u = node({{u, v}, mark(cnt(u) + cnt(v), k), win(u)});
            }
            return u;
        };
        // d 顺次存儿子数、下个兄弟、完成栈的前驱和深度。
        I top = 0;
        vector<I> d(st.size());
        for (int i = 1; i < ssize(st); ++i) ++d[st[i].link];
        for (int i = ssize(st) - 1; i; --i)
            for (int u = i; u && !d[u]--; u = st[u].link) {
                int p = st[u].link, first = tr.size();
                auto& r = st[u].root;
                if (r > 0) r = unpack(unpack, r, 32);
                for (int v = st[u].jump; v; v = exchange(d[v], exchange(top, v)))
                    r = merge(r, st[v].root, first);
                d[u] = exchange(p ? st[p].jump : top, u);
            }
        d[0] = 0;
        for (int u = top; u;) {
            int p = st[u].link, q = st[p].jump, r = st[q].jump;
            st[u].jump = d[p] - d[q] == d[q] - d[r] ? r : p;
            u = exchange(d[u], d[p] + 1);
        }
    }

    // 等长两跳与当前边合一，跳长只有 1,3,7,...。
    int climb(int u, auto ok) const {
        int v;
        while (ok(v = st[u].jump) || (v != st[u].link && ok(v = st[u].link))) u = v;
        return u;
    }
    template <bool first = false> int pick(int p, int l, int r, int& cnt) const {
        I u = win(p);
        int tag = id(u), w = height(p), x = tag >> w << w, y = x + (1LL << w) - 1;
        if (l > y || r < x) return 0;
        if (first && tag >= l) return u;
        if (l <= x && y <= r) {
            cnt += this->cnt(p);
            return u;
        }
        I a = pick<first>(tr[p].ch[0], l, r, cnt);
        if (first && a) return a;
        I b = pick<first>(tr[p].ch[1], l, r, cnt);
        return better(a, b);
    }
    array<int, 3> query(int l, int r, int i, int j) const {
        assert(0 <= i && i < j &&
               (positions ? j <= m : match.empty() || j <= ssize(match)));
        int k = j - i, shift = positions ? k - 1 : 0;
        l = max(l, shift + 1);
        r = min(r, m);
        if (l > r || (match.empty() && !positions)) return {};
        if (match.empty()) return {r - l + 1, 1, l};
        auto [u, n] = match[i];
        if (n < k) return {};
        u = climb(u, [&](int x) { return st[x].len >= k; });
        I v = st[u].root, tag = id(win(v));
        // 单串标签各异，个数恰等于最早到最晚可用起点之间的长度时没有空隙。
        if (positions && m + 2 - tag - cnt(v) == st[u].len) {
            int x = max(l, tag + shift), y = min(r, tag + shift + cnt(v) - 1);
            if (x > y) return {};
            return {y - x + 1, 1, x};
        }
        int z = 0, p = pick(st[u].root, l - shift, r - shift, z);
        return {z, cnt(p), p ? id(p) + shift : 0};
    }
    int longest_prefix(int a, int b, int c, int d) const {
        assert(positions);
        int k = min(b - a, d - c);
        if (!k || match.empty() || (a <= c && c + k <= b)) return k;
        auto cap = [&](int u) {
            I v = st[u].root, tag = id(win(v));
            if (m + 2 - tag - cnt(v) == st[u].len && a + st[u].len <= m)
                return b + 1 - max<int>(a + 1, tag);
            int z = 0, p = pick<true>(st[u].root, a + 1, m, z);
            return p ? b + 1 - id(p) : 0;
        };
        // 先看长度 k 所属状态，再找整段仍放不下的最高祖先。
        int u = climb(match[c][0], [&](int x) { return st[x].len >= k; });
        if (cap(u) >= k) return k;
        u = climb(u, [&](int x) { return st[x].len > cap(x); });
        return max<int>(st[st[u].link].len, cap(u));
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string text;
    int m;
    cin >> text >> m;
    vector<string> words(m);
    for (auto& s : words) cin >> s;
    SamEndpos index(text, words);
    int q;
    cin >> q;
    while (q--) {
        int l, r, i, j;
        cin >> l >> r >> i >> j;
        auto [total, best, id] = index.query(l, r, i - 1, j);
        cout << (best ? id : l) << ' ' << best << '\n';
    }
}
