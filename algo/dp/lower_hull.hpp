#ifndef ACM_DP_LOWER_HULL
#define ACM_DP_LOWER_HULL
struct LowerHull {
    struct Point {
        i128 x, y;
        i128 eval(i128 k) const { return u128(y) - u128(k) * x; }
    };
    // 点依次对应 h[first..]。h 只存每点首次取优的整数斜率。
    deque<Point> p;
    vector<i128> h;
    int first = 0;
    void add(i128 x, i128 y) {
        constexpr u128 B = u128(1) << 127;
        i128 t = 0;
        while (!p.empty()) {
            auto [u, v] = p.back();
            assert(x >= u);
            if (x == u && y >= v) return;
            if (x > u) {
                u128 d = u128(x) - u;
                bool up = y > v;
                u128 a = up ? u128(y) - v - 1 : u128(v) - y;
                if (d > 1) a /= d;
                if (up && a >= B - 1) return;
                t = up ? a + 1 : -min(a, B);
                if (t > h.back()) break;
            }
            p.pop_back();
            h.pop_back();
        }
        h.push_back(p.empty() ? i128(B) : t);
        p.push_back({x, y});
    }
    i128 query(i128 k) const {
        auto a = h.begin() + first;
        return p[upper_bound(a, h.end(), k) - a - 1].eval(k);
    }
    // 调用后，连普通查询的斜率也不能低于本次 k。
    i128 query_increasing(i128 k) {
        while (first + 1 < ssize(h) && h[first + 1] <= k) ++first, p.pop_front();
        if (first * 2 >= ssize(h)) h.erase(h.begin(), h.begin() + first), first = 0;
        return p.front().eval(k);
    }
};
#endif
