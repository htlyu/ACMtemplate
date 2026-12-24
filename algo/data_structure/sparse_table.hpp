#ifndef ACM_DATA_STRUCTURE_SPARSE_TABLE
#define ACM_DATA_STRUCTURE_SPARSE_TABLE
struct SparseTable {
    vector<int> a;
    vector<vector<uint32_t>> st;
    bool minimum;

    SparseTable(vector<int> v = {}, bool low = false) : a(move(v)), minimum(low) {
        int n = ssize(a) - 1;
        if (n > UINT32_MAX) throw length_error("SparseTable");
        st.emplace_back(a.size());
        iota(st[0].begin(), st[0].end(), 0U);
        for (int d = 1, k = 1; 4 * d <= n; d *= 4, ++k) {
            auto& t = st.emplace_back(n - 4 * d + 2);
            auto& p = st[k - 1];
            for (int i = 1; i < ssize(t); ++i)
                t[i] = better(better(p[i], p[i + d]), better(p[i + 2 * d], p[i + 3 * d]));
        }
    }

    int better(int i, int j) const {
        return (minimum ? a[i] < a[j] : a[i] > a[j]) ? i : j;
    }
    int arg_query(int l, int r) const {
        int k = (bit_width((u64)(r - l + 1)) - 1) / 2, d = 1LL << (k * 2);
        auto& t = st[k];
        r -= d - 1;
        return better(better(t[l], t[min(l + d, r)]), better(t[max(l, r - d)], t[r]));
    }
    int query(int l, int r) const { return a[arg_query(l, r)]; }
};
#endif
