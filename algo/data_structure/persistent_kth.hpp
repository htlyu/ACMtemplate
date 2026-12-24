#ifndef ACM_DATA_STRUCTURE_RANKS
#define ACM_DATA_STRUCTURE_RANKS
struct Ranks {
    vector<int> value, id;
    Ranks(const vector<int>& a) : value(a), id(a.size()) {
        auto p = value | views::drop(1);
        iota(p.begin(), p.end(), 1LL);
        ranges::sort(p, {}, [&](int i) { return a[i]; });
        int m = 0;
        for (int i : p) {
            if (!m || value[m] != a[i]) value[++m] = a[i];
            id[i] = m;
        }
        value.resize(m + !a.empty());
    }
    int size() const { return ssize(value) - !value.empty(); }
};
#endif

#ifndef ACM_DATA_STRUCTURE_PERSISTENT_KTH
#define ACM_DATA_STRUCTURE_PERSISTENT_KTH
struct PersistentKth {
    int n;
    vector<int> value;
    vector<vector<int32_t>> cnt;
    vector<vector<i128>> sums;

    PersistentKth(const vector<int>& a, bool with_sums = false)
        : n(max<int>(0, ssize(a) - 1)) {
        if (n > INT32_MAX) throw length_error("PersistentKth");
        Ranks t(a);
        int h = bit_width((u64)max(0LL, t.size() - 1));
        value = move(t.value);
        cnt.resize(h);
        if (with_sums) sums.resize(h + 1);
        vector<int> b(n + 1);
        for (int d = h - 1; d >= 0; --d) {
            cnt[d].resize(n + 1);
            int l = 0, r = n;
            for (int i = 1; i <= n; ++i) {
                int x = t.id[i];
                b[(x - 1) >> d & 1 ? ++l : r--] = x;
                cnt[d][i] = l;
            }
            // 只对本层的 1 组存和。
            if (with_sums) {
                auto& s = sums[d];
                s.resize(l + 1);
                for (int i = 1; i <= l; ++i) s[i] = s[i - 1] + value[b[i]];
            }
            t.id.swap(b);
        }
    }

    // 按第 k 大选择。给出 x 时改为丢掉不小于 x 的值，k 是尚余个数。
    int walk(int l, int r, int k, optional<int> x = {}, i128* sum = nullptr) const {
        int v = 1;
        --l;
        for (int d = ssize(cnt) - 1; d >= 0; --d) {
            int a = cnt[d][l], b = cnt[d][r], u = v + (1LL << d);
            if (x ? a < b && value[u] < *x : k <= b - a) {
                v = u;
                l = a;
                r = b;
            } else {
                k -= b - a;
                if (sum) *sum += sums[d][b] - sums[d][a];
                // 0 组倒序写入，原区间的右端映到左端。
                tie(l, r) = pair{n - r + b, n - l + a};
            }
        }
        if (sum) *sum += (i128)k * value[v];
        return x ? k : value[v];
    }
    int kth(int l, int r, int k) const {
        assert(1 <= k && k <= r - l + 1);
        return walk(l, r, r - l + 2 - k);
    }
    int count_less(int l, int r, int x) const {
        return x <= value[1] ? 0 : walk(l, r, r - l + 1, x);
    }
    i128 top_sum(int l, int r, int k) const {
        assert(!sums.empty() && 0 <= k && k <= r - l + 1);
        i128 ans = 0;
        if (k) walk(l, r, k, {}, &ans);
        return ans;
    }
};
#endif
