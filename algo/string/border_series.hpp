#ifndef ACM_STRING_BORDER_SERIES
#define ACM_STRING_BORDER_SERIES
struct BorderSeries {
    struct Item {
        int x, w;
        int32_t fail, jump;
    };
    vector<Item> s;
    int longest = -1;
    i128 sum = 0;
    i128 append(int x, int w) {
        if (s.size() >= INT32_MAX) throw length_error("BorderSeries");
        int n = s.size();
        int32_t p = exchange(longest, 0);
        s.push_back({x, w, p, p >= 0 && s[p].x == x ? s[p].jump : p});
        sum += w;
        // 成功时跳过所有同后继的 border。一次失败永久删除一个起点。
        while (p >= 0) {
            auto& a = s[p];
            if (a.x == x) {
                longest = max<int>(longest, p + 1);
                p = a.jump;
            } else {
                sum -= s[n - p].w;
                p = a.fail;
            }
        }
        return sum;
    }
};
#endif
