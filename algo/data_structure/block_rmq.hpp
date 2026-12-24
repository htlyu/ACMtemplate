#ifndef ACM_DATA_STRUCTURE_BLOCK_RMQ
#define ACM_DATA_STRUCTURE_BLOCK_RMQ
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
#endif
