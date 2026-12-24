// 输入 n,m,q,t、m 条无向边和 q 次 l r。输出仅取编号 [l,r] 的边时的连通块数。
// 若 t>0，两端点先按 (原值+上次答案)%m+1 解码，初始答案为 0。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using i128 = __int128_t;

struct RecentForest {
    // w 是本块与父亲相接的边，low 的绝对值为块内最早间隙所属的孩子号。
    struct Node {
        int32_t c[2]{}, p = 0, low = 0, w = INT32_MAX;
    };
    vector<Node> t;
    int m, time = 0;
    RecentForest(int n, int m) : m(m) {
        if (n > INT32_MAX || m >= INT32_MAX) throw length_error("RecentForest");
        t.resize(n + 1);
    }
    void pull(int x) {
        auto better = [&](int a, int b) { return t[a].w < t[b].w ? a : b; };
        auto pick = [&](int p) { return better(p, abs(t[p].low)); };
        t[x].low = better(pick(t[x].c[0]), pick(t[x].c[1]));
    }
    void push(int x) {
        auto& a = t[x];
        if (a.low >= 0) return;
        a.low = -a.low;
        swap(a.c[0], a.c[1]);
        for (int u : a.c) t[u].low = -t[u].low;
    }
    void rotate(int x) {
        int y = t[x].p, z = t[y].p, d = t[y].c[1] == x, b = t[x].c[!d];
        if (z > 0) t[z].c[t[z].c[1] == y] = x;
        t[x].p = z;
        t[b].p = t[x].c[!d] = y;
        t[y].p = x;
        t[y].c[d] = b;
        swap(t[y].w, t[x].w);
        if (b) swap(t[y].w, t[b].w);
        pull(y);
    }
    void splay(int x) {
        // 伸展路径只需保留符号。即使原来是单点，也要能接住迟到的翻转。
        t[x].low = t[x].low < 0 ? -1 : 1;
        while (t[x].p > 0) {
            int y = t[x].p, z = t[y].p;
            if (z > 0) push(z);
            push(y);
            push(x);
            if (z > 0) rotate((t[y].c[1] == x) == (t[z].c[1] == y) ? y : x);
            rotate(x);
        }
        push(x);
    }
    int access(int x) {
        int p = 0;
        for (int u = x; u; u = -t[u].p) {
            splay(u);
            int v = exchange(t[u].c[1], p);
            t[v].p = -u;
            t[p].p = u;
            pull(u);
            p = u;
        }
        return p;
    }

    int add(int x, int y) {
        assert(time < m);
        ++time;
        if (x == y) return time;
        int a = access(x);
        t[a].low = -t[a].low;
        int b = access(y), old = 0, d = 0;
        if (a == b || t[a].p) {
            int e = t[b].low;
            old = t[e].w;
            b = t[e].p;
            splay(b);
            d = t[t[b].c[1]].w == old;
            a = exchange(t[b].c[d], 0);
            if (d) y = x;
        }
        splay(y);
        t[y].c[!d] = a;
        t[a].p = y;
        t[a].w = time;
        pull(y);
        return old;
    }
};

struct RangeComponents {
    struct Block {
        u64 mask[65]{};
        int32_t sum[65]{};
    };
    int n, m;
    vector<int32_t> high, loops, last, less;
    vector<vector<Block>> cnt;
    vector<u64> tail;
    RangeComponents(int n, const vector<pair<int, int>>& e)
        : n(n), m(e.size()), high(m + 1), loops(m + 1), last(m + 1), less(m + 1),
          tail(m + 1) {
        vector<int32_t> a(m + 1);
        int i = 0;
        for (RecentForest f(n, m); auto [x, y] : e) {
            int old = f.add(x, y);
            ++less[a[++i] = old];
            last[old] = i;
            high[i] = max<int>(high[i - 1], old < i ? old : 0);
            loops[i] = loops[i - 1] + (x == y);
        }
        if (!high.back()) return;
        for (int j = 1; j <= m; ++j) last[j] = max(last[j], last[j - 1]);
        vector<int32_t> b(m + 1);
        // 倒发名次后 less[l] 恰为整表中淘汰号小于 l 的个数。
        partial_sum(less.begin(), less.end(), less.begin());
        for (int i = 1; i <= m; ++i) a[i] = --less[a[i]];
        cnt.resize(((int)bit_width((u64)m) + 5) / 6);
        // 完整父段每个数字各有 h 项，累计出现次数模 h 就是段内偏移。
        for (int k = ssize(cnt) - 1; k > 0; --k) {
            cnt[k].resize(m / 64 + 1);
            int h = 1LL << (6 * k), pos[64]{}, i = 0;
            for (auto& t : cnt[k]) {
                for (int j = 0; j < 64 && i < m; ++j) {
                    int x = a[++i], d = x >> (6 * k) & 63;
                    t.mask[d + 1] |= 1ULL << j;
                    b[(x & -h) + (pos[d]++ & (h - 1)) + 1] = x;
                }
                int s = 0;
                for (int j = 1; j <= 64; ++j) {
                    t.mask[j] |= t.mask[j - 1];
                    t.sum[j] = s += pos[j - 1];
                }
            }
            a.swap(b);
        }
        for (int i = 1; i <= m; ++i) tail[a[i] + 1] = 1ULL << ((i - 1) % 64);
        for (int i = 1; i <= m; ++i) tail[i] = i % 64 ? tail[i] | tail[i - 1] : 0;
    }
    int count(int l, int r) const {
        int ans = n + l - 1;
        if (l > high[r]) return ans - r + loops[r] - loops[l - 1];
        int x = less[l];
        if (last[l - 1] <= r) return ans - x;
        for (int k = ssize(cnt) - 1; k > 0; --k) {
            int h = 1LL << (6 * k), d = x >> (6 * k) & 63, z = (x >> 6) & -h;
            // 行末前缀减去行内未取的后缀，再扣掉先前父段的贡献。
            auto& t = cnt[k][r / 64];
            auto a = t.mask[d], b = t.mask[d + 1];
            int u = t.sum[d], v = t.sum[d + 1];
            ans -= u - d * z - popcount(a >> (r % 64));
            r = (x & -h) - z + v - u - popcount((a ^ b) >> (r % 64));
        }
        return ans - popcount(tail[x] & (-u64(r > (x & -64)) >> (-r & 63)));
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q, t, last = 0;
    cin >> n >> m >> q >> t;
    vector<pair<int, int>> edges(m);
    for (auto& [x, y] : edges) cin >> x >> y;
    RangeComponents graph(n, edges);
    while (q--) {
        int l, r;
        cin >> l >> r;
        if (t > 0) {
            l = (static_cast<i128>(l) + last) % m + 1;
            r = (static_cast<i128>(r) + last) % m + 1;
        }
        if (l > r) swap(l, r);
        last = graph.count(l, r);
        cout << last << '\n';
    }
}
