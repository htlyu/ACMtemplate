#ifndef ACM_STRING_SUBTREE_DISTANCE_XOR
#define ACM_STRING_SUBTREE_DISTANCE_XOR
// 子树内 a[v]+dist(u,v) 的异或和，边长为一。
template <int Bits = 64>
vector<u64> subtree_distance_xor(const vector<int>& p, const vector<u64>& a) {
    static_assert(1 <= Bits && Bits <= 64);
    constexpr u64 mask = ~0ULL >> (64 - Bits);
    vector<conditional_t<Bits <= 32, unsigned, u64>> t;
    vector<u64> ans(max<int>(1, ssize(p)));
    // t[r] 第 k 位存低 k 位为 r 的键的个数奇偶。相同余数一次处理。
    auto parity = [&](u64 x, bool add = false) {
        u64 s = 0;
        for (u64 z = x, m = mask; m && (x ^ z) < t.size(); z &= z - 1) {
            u64 b = (z ^ (z - 1)) & m;
            auto& r = t[x ^ z];
            if (add) r ^= b;
            s |= r & b;
            m ^= b;
        }
        return s;
    };
    // 已接入点暂存 DFS 后继。沿父链补齐缺点，倒序插到父亲紧后。
    ans[0] = ans.size();
    for (int i = 1; i < ssize(p); ++i) {
        int v = 0;
        for (int u = i; !ans[u]; u = p[u]) ans[u] = exchange(v, u);
        while (v) v = exchange(ans[v], exchange(ans[p[v]], v));
    }
    size_t h = 0;
    for (int u = exchange(ans[0], 0), v; u < ssize(ans); u = v) {
        v = exchange(ans[u], 0);
        int stop = v < ssize(ans) ? p[v] : 0;
        if (u == stop) ans[u] = parity(h++);
        while (u != stop) {
            t.resize(min<size_t>(h, 1ULL << (Bits - 1)));
            ans[u] ^= a[u] & mask;
            parity(a[u] + h, true);
            if (p[u]) ans[p[u]] ^= ans[u];
            u = p[u];
            if (u != stop) ans[u] ^= parity(--h);
        }
    }
    return ans;
}
#endif
