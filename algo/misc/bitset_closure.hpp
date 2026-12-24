#ifndef ACM_MISC_BITSET_CLOSURE
#define ACM_MISC_BITSET_CLOSURE
template <size_t N> vector<bitset<N + 1>> bitset_closure(const vector<vector<int>>& g) {
    int n = max<int>(0, ssize(g) - 1), t = 0, id = n;
    if (size_t(n) > N) throw length_error("bitset capacity");
    vector<bitset<N + 1>> a(n + 1), tmp(2);
    auto &r = tmp[0], &d = tmp[1];
    // s 左端存未决点，右端存已完成分量的代表。low 弹出后改为负编号。
    vector<int> p(n + 1), e(n + 1), low(n + 1), s(n + 1);
    for (int i = 1; i <= n; ++i)
        for (int u = low[i] ? 0 : i; u;) {
            if (!low[u]) s[low[u] = ++t] = u;
            if (e[u] < ssize(g[u])) {
                int v = g[u][e[u]++];
                if (low[v] < 0) a[u].set(-low[v]);
                if (low[v] > 0) low[u] = min(low[u], low[v]);
                if (!low[v]) p[v] = u, u = v;
                continue;
            }
            if (int v = exchange(u, p[u]), k = low[v]; s[k] != v)
                a[u] |= a[v], low[u] = min(low[u], k);
            else {
                // 出栈前按分量号存直接后继，出栈时改存能到达的原顶点。
                if (d != a[v]) {
                    d = a[v];
                    r.reset();
                    for (int j = d._Find_first(); j <= n; j = d._Find_next(e[s[j]]))
                        if (int x = s[j]; !r[x]) g[x].empty() ? r.set(x) : r |= a[x];
                }
                // 继承下一分量保证可达的连续区间。
                e[v] = id < n && r[s[id + 1]] ? e[s[id + 1]] : id;
                a[v] = r;
                for (int j = k; j <= t; j++) a[v].set(s[j]);
                for (; t >= k; --t) a[s[t]] = a[v], low[s[t]] = -id;
                if (u) a[u].set(id);
                s[id--] = v;
            }
        }
    return a;
}
#endif
