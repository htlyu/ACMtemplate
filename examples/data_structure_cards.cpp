// 输入 n,p,q,r 及 n 张牌的三元属性。候选牌各属性为从 1 到对应上界的整数。
// 输出能够对每张已知牌都至少有两项严格更大的候选牌数。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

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

inline string to_decimal(i128 x) {
    char s[40], *p = s + 40;
    constexpr int b = 1'000'000'000'000'000'000LL;
    // 每份余数加上 b 得 19 位。只留下后 18 位，最高的 1 由下一份覆盖。
    while (x != int64_t(x)) {
        to_chars(p - 19, p, b + abs(int64_t(x % b)));
        p -= 18, x /= b;
    }
    char a[20];
    return {copy_backward(a, to_chars(a, a + 20, int64_t(x)).ptr, p), s + 40};
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, p, q, r;
    cin >> n >> p >> q >> r;
    vector<array<int, 3>> cards(n);
    for (auto& [x, y, z] : cards) cin >> x >> y >> z;
    cout << to_decimal(winning_cards(p, q, r, cards)) << '\n';
}
