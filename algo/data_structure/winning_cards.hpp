#ifndef ACM_DATA_STRUCTURE_WINNING_CARDS
#define ACM_DATA_STRUCTURE_WINNING_CARDS
// 候选牌在 [1,p] × [1,q] × [1,r]，逐张至少胜两项。
inline i128 winning_cards(int p, int q, int r, const vector<array<int, 3>>& input) {
    if (!p || !q || !r) return 0;
    vector<pair<int, int>> a{{0, r}, {q, r}};
    vector<array<int, 3>> cards;
    a.reserve(input.size() + 2);
    cards.reserve(input.size());
    pair<int, int> best[3]{};
    auto good = [&](int i, int x, int y) {
        auto& [a, b] = best[i];
        if (x <= a && y <= b) return false;
        if ((i128)x * y > (i128)a * b) best[i] = {x, y};
        return true;
    };
    int n = input.size();
    for (int i = 1; i <= n; ++i) {
        auto [x, y, z] = input[i & 1 ? i / 2 : n - i / 2];
        x = clamp(x, 0LL, p);
        y = clamp(y, 0LL, q);
        z = clamp(z, 0LL, r);
        bool xwin = good(0, x, y) | good(1, x, z);
        if (xwin) cards.push_back({x, y, z});
        if (good(2, y, z)) a.emplace_back(y, r - z);
    }
    ranges::sort(a, less{}, &pair<int, int>::first);
    ranges::sort(cards, greater{}, [](auto& c) { return c[0]; });
    int l = 0, h = ssize(a) - 1, cap = r;
    auto area = [&](int i) { return (i128)(a[i].first - a[i - 1].first) * a[i].second; };
    i128 s = 0, ans = 0;
    for (int i = h; i; --i) {
        a[i - 1].second = min(a[i - 1].second, a[i].second);
        s += area(i);
    }
    auto count = [&]() { return s + (i128)(q - a[h].first) * cap; };
    // 抬高第二项下界、压低第三项可选数。每列至多从一端删掉。
    for (auto [x, y, z] : cards) {
        ans += count() * (p - x);
        p = x;
        cap = min(cap, r - z);
        while (l < h && a[l + 1].first <= y) s -= area(++l);
        if (a[l].first < y) {
            if (l < h) s -= (i128)(y - a[l].first) * a[l + 1].second;
            a[l].first = y;
        }
        while (h > l && a[h].second > cap) s -= area(h--);
    }
    return ans + count() * p;
}
#endif
