// 读 n m 及两组各 n 个长度 m 的串。各组独立重排并拼接，要求两个结果循环同构。
// 输出两行排列，无解输出 -1。用后缀 LCP 精确比较片段，避免哈希碰撞。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

struct EulerPath {
    vector<int> vertices, edges; // 负边号表示逆向走无向边
};
inline optional<EulerPath> euler_path(int n, const vector<array<int, 2>>& edges,
                                      bool directed = false, bool circuit = false) {
    int m = ssize(edges);
    if (!m) return EulerPath{vector<int>(n > 0, 1), {}};
    EulerPath a{vector<int>(m + 1), vector<int>(m)};
    vector<int> head(n + 1), d(n + 1), rev(directed ? 0 : m + 1);
    auto next = [&](int e) -> int& { return e > 0 ? a.vertices[e] : rev[-e]; };
    for (int i = 1; i <= m; ++i) {
        auto [u, v] = edges[i - 1];
        next(i) = exchange(head[u], i);
        if (!directed) next(-i) = exchange(head[v], -i);
        ++d[u];
        --d[v];
    }
    int u = edges[0][0], odd = 0;
    for (int v = 1; v <= n; ++v) {
        int k = directed ? max(0LL, d[v]) : d[v] & 1;
        if (k) u = v;
        if ((odd += k) > (circuit ? 0 : 2 - directed)) return nullopt;
    }
    // 边表前端暂作栈，后端放成品。点表暂作正向后继表。
    int k = 0, r = m;
    while (k || head[u]) {
        if (int e = head[u]) {
            head[u] = exchange(next(e), m + 1);
            if (!directed && next(-e) == m + 1) continue;
            a.edges[k++] = e;
            u = edges[abs(e) - 1][e > 0];
        } else {
            e = a.edges[--r] = a.edges[--k];
            u = edges[abs(e) - 1][e < 0];
        }
    }
    if (r) return nullopt;
    a.vertices[0] = u;
    for (int e : a.edges) a.vertices[++r] = edges[abs(e) - 1][e > 0];
    return a;
}

struct BlockRmq {
    vector<int> a;
    vector<uint32_t> mask;
    vector<vector<int>> st;

    BlockRmq(vector<int> v) : a(move(v)), mask(a.size()), st(1) {
        uint32_t s = 0;
        for (int i = 1; i < ssize(a); ++i) {
            s <<= 1;
            while (s && a[i - countr_zero(s)] >= a[i]) s &= s - 1;
            mask[i] = s |= 1;
            if (i % 32 == 0) st[0].push_back(inside(i - 31, i));
        }
        int n = st[0].size();
        for (int d = 1, k = 1; 2 * d <= n; d *= 2, ++k) {
            auto& t = st.emplace_back(n - 2 * d + 1);
            auto& p = st[k - 1];
            for (int i = 0; i < ssize(t); ++i) t[i] = min(p[i], p[i + d]);
        }
    }

    int inside(int l, int r) const { return a[l + countl_zero(mask[r] << (31 - r + l))]; }
    int query(int l, int r) const {
        if (r - l < 32) return inside(l, r);
        int x = (l - 1) / 32 + 1, y = (r - 1) / 32;
        int ans = min(inside(l, l + 31), inside(r - 31, r));
        if (x >= y) return ans;
        int k = bit_width((u64)(y - x)) - 1;
        return min({ans, st[k][x], st[k][y - (1LL << k)]});
    }
};

vector<int> suffix_array(string_view s) {
    int n = s.size();
    if (n > UINT32_MAX) throw length_error("suffix_array");
    vector<uint32_t> sa(n);
    {
        vector<uint32_t> r(n), t(n), h(max(n, 256LL));
        for (int i = 0; i < n; ++i) ++h[r[i] = (unsigned char)s[i]];
        partial_sum(h.begin(), h.begin() + 256, h.begin());
        for (int i = 0; i < n; ++i) sa[--h[r[i]]] = i;

        for (int k = 1; k < n; k *= 2) {
            auto put = [&](int x) { t[h[r[x]]++] = x; };
            for (int i = n - k; i < n; ++i) put(i);
            for (int x : sa)
                if (x >= k) put(x - k);
            if (t == sa) break;
            sa.swap(t);
            int m = 0;
            h[0] = t[sa[0]] = 0;
            for (int i = 1; i < n; ++i) {
                int x = sa[i - 1], y = sa[i];
                if (r[x] != r[y] || x + k == n || r[x + k] != r[y + k]) h[++m] = i;
                t[y] = m;
            }
            if (m + 1 == n) break;
            r.swap(t);
        }
    }
    return {sa.begin(), sa.end()};
}

vector<int> kasai(string_view s, auto& rank, vector<int> sa) {
    int n = s.size();
    rank.resize(n);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    if (n) sa[0] = 0;
    for (int i = 0, h = 0; i < n; ++i) {
        int r = rank[i] + 1;
        if (r == n) continue;
        while (i + h < n && s[i + h] == s[sa[r] + h]) ++h;
        sa[r] = h;
        if (h) --h;
    }
    return sa;
}

struct SuffixLcp {
    string data;
    vector<uint32_t> rank;
    BlockRmq rmq;
    explicit SuffixLcp(string_view s) : data(s), rmq(kasai(s, rank, suffix_array(s))) {}

    int lcp(int i, int j) const {
        int n = rank.size();
        if (i == j) return n - i;
        if (i == n || j == n || data[i] != data[j]) return 0;
        int x = rank[i], y = rank[j];
        return rmq.query(min(x, y) + 1, max(x, y));
    }

    int compare(int l1, int r1, int l2, int r2) const {
        int a = r1 - l1, b = r2 - l2;
        if (min(a, b) && data[l1] != data[l2])
            return (unsigned char)data[l1] < (unsigned char)data[l2] ? -1 : 1;
        if (lcp(l1, l2) >= min(a, b)) return (a > b) - (a < b);
        return rank[l1] < rank[l2] ? -1 : 1;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    string text;
    for (int i = 0; i < 2 * n; ++i) {
        string word;
        cin >> word;
        text += word;
    }
    SuffixLcp index(text);
    using Key = array<int, 3>;
    auto less_part = [&](Key a, Key b) {
        if (a[0] != b[0]) return a[0] < b[0];
        return index.compare(a[1], a[2], b[1], b[2]) < 0;
    };
    for (int split = 0; split < m; ++split) {
        map<Key, int, decltype(less_part)> ids(less_part);
        auto id = [&](int part, int l, int r) {
            return ids.try_emplace({part, l, r}, ssize(ids) + 1).first->second;
        };
        vector<array<int, 2>> edges;
        for (int i = 0; i < 2 * n; ++i) {
            int side = i >= n;
            int l = i * m, r = l + m, mid = side ? r - split : l + split;
            edges.push_back({id(side, l, mid), id(!side, mid, r)});
        }
        // 即使两段等长也要分两类，保证回路中两组的边交替出现。
        auto trail = euler_path(ssize(ids), edges, true, true);
        if (!trail) continue;
        for (int side = 0; side < 2; ++side) {
            for (int e : trail->edges)
                if ((e > n) == side) cout << e - side * n << ' ';
            cout << '\n';
        }
        return 0;
    }
    cout << "-1\n";
}
