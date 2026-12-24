#ifndef ACM_DATA_STRUCTURE_PERSISTENT_MEX
#define ACM_DATA_STRUCTURE_PERSISTENT_MEX
struct PersistentMex {
    struct Node {
        int32_t id, last;
    };
    vector<Node> tr{{}}, root;

    PersistentMex(const vector<int>& a) : root(a.size()) {
        int n = ssize(a) - 1;
        if (n <= 0) return;
        if (n > INT32_MAX) throw length_error("PersistentMex");

        // 第一遍借 id 标见过的值，last 记每个前缀的 mex。
        int m = 0, k = 0;
        for (int i = 1; i <= n; ++i) {
            int x = a[i];
            if (0 <= x && x < n) {
                root[x].id = 1;
                if (x <= m) {
                    while (root[m].id) ++m;
                    k += bit_width((u64)m);
                }
            }
            root[i].last = m;
        }
        if (k + m > INT32_MAX) throw length_error("PersistentMex");
        // 每批主路径以外，值 j 额外写入的点不超过 countr_zero(j)。
        tr.reserve(k + m + 1);
        int b = 1LL << bit_width((u64)m);
        vector<Node> t(2 * b);
        root[0] = {};
        for (int i = 1; i <= n; ++i) {
            root[i].id = root[i - 1].id;
            int x = a[i], z = root[i].last;
            if (x < 0 || x >= m) continue;
            t[b + x].last = i;
            if (x >= z) continue;
            // mex 增长时补入刚越过的所有值，否则只更新当前值。
            int y = x == root[i - 1].last ? z - 1 : x, p = b >> bit_width((u64)z);
            // 右、左、根的后序。最后更新的孩子紧挨父亲，只存另一个孩子。
            for (int j = y; j >= x; --j)
                for (int u = b + j; u > p && (j == x || !(u & 1)); u /= 2) {
                    auto [s, v] = t[u ^ 1];
                    tr.push_back({u & 1 ? ~s : s, t[u & ~1LL].last});
                    t[u / 2] = {(int32_t)(tr.size() - 1), min(t[u].last, v)};
                }
            root[i].id = t[p].id;
        }
    }
    int query(int l, int r) const {
        if (l == 1) return root[r].last;
        int p = root[r].id, d = bit_width((u64)root[r].last);
        int x = 0;
        while (d--) {
            if (!p) return x << (d + 1);
            auto [s, t] = tr[p];
            x = 2 * x + (t >= l);
            if (t < l) s = ~s;
            p = s >= 0 ? s : p - 1;
        }
        return x;
    }
};
#endif
