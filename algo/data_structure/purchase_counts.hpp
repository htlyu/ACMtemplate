#ifndef ACM_DATA_STRUCTURE_PURCHASE_COUNTS
#define ACM_DATA_STRUCTURE_PURCHASE_COUNTS
vector<int> purchases(vector<int> a, vector<int> c) {
    int n = ssize(a);
    vector<int> link(n), ans(n);
    if (c.empty()) return ans;
    ranges::reverse(c);
    c.pop_back();
    int zero = erase(c, 0), m = ssize(c), top = 0;
    vector<int> head(m + 1);
    for (int i = 1; i < n; ++i)
        if (a[i] >= 0)
            ans[i] = zero, top = max(top, a[i]), link[i] = exchange(head[m], i);
    // 金额不超过 hi。大于 b 的费用至多付一次。
    while (top) {
        int hi = exchange(top, 0), b = hi / 2, q = 0;
        i128 s = 0;
        // 断点 (t,k) 从小到大。k=-r 表示停在小价，k=r+1 表示付了一笔大价。
        deque<pair<i128, int>> v(1);
        for (int j = 1; j <= m; ++j) {
            int x = c[j - 1];
            if (x <= b)
                s -= c[q++] = x, v.emplace_front(s, -q);
            else if (x <= hi) {
                while (v.back().first >= s + x) v.pop_back();
                v.emplace_back(s + x, q + 1);
            }
            // 回挂位置至多 j，先取走本轮链。
            for (int i = exchange(head[j], 0); i;) {
                int r = q;
                if (a[i] > b) {
                    i128 y = s + a[i];
                    auto [t, k] = y >= v.back().first
                                      ? v.back()
                                      : *prev(ranges::upper_bound(v, pair{y, m}));
                    r = k > 0 ? k - 1 : -k;
                    a[i] += s - t;
                    ans[i] += q - r + (k > 0);
                }
                // 直接支付几笔，减少下一轮的二分。
                for (int h = max(0LL, r - 12); r > h && a[i];)
                    if (int x = c[--r]; x <= a[i]) a[i] -= x, ++ans[i];
                if (!a[i]) r = 0;
                if (r) top = max(top, a[i]);
                i = exchange(link[i], exchange(head[r], i));
            }
        }
        m = q;
    }
    return ans;
}
#endif
