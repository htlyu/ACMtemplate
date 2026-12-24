#ifndef ACM_DATA_STRUCTURE_RANGE_BLOCKS
#define ACM_DATA_STRUCTURE_RANGE_BLOCKS
struct RangeBlocks {
    int n, b;
    vector<i128> a, tag;
    vector<int> id, t;
    RangeBlocks(const vector<int>& v)
        : n(v.size()), b(sqrt(n) + 1), a(v.begin(), v.end()), tag(n / b + 1), id(n),
          t(b) {
        iota(id.begin(), id.end(), 0LL);
        for (int i = 1; i < n; i += b)
            sort(id.begin() + i, id.begin() + min(n, i + b),
                 [&](int x, int y) { return a[x] < a[y]; });
    }
    void add(int l, int r, int x) {
        for (int i = (l - 1) / b * b + 1, k = i / b; i <= r; i += b, ++k) {
            int j = min(n, i + b);
            if (l <= i && j <= r + 1) {
                tag[k] += x;
                continue;
            }
            // 负移改作给全块打标记，再让未选组右移。
            if (x < 0) tag[k] += x;
            int p = 0, q = 0, u = i;
            for (int h = i; h < j; ++h) {
                int z = id[h];
                if ((l <= z && z <= r) == (x >= 0))
                    a[z] += abs((i128)x), t[q++] = z;
                else {
                    while (p < q && a[t[p]] < a[z]) id[u++] = t[p++];
                    id[u++] = z;
                }
            }
            while (p < q) id[u++] = t[p++];
        }
    }
    int count_less(int l, int r, int x) const {
        int ans = 0;
        for (int i = (l - 1) / b * b + 1, k = i / b; i <= r; i += b, ++k) {
            int j = min(n, i + b);
            i128 y = x - tag[k];
            if (l <= i && j <= r + 1) {
                if (a[id[i]] >= y) continue;
                if (a[id[j - 1]] < y)
                    ans += j - i;
                else
                    ans += partition_point(id.begin() + i, id.begin() + j,
                                           [&](int z) { return a[z] < y; }) -
                           (id.begin() + i);
            } else
                for (int h = max(l, i); h < min(j, r + 1); ++h) ans += a[h] < y;
        }
        return ans;
    }
};
#endif
