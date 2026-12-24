#ifndef ACM_GRAPH_INTEGER_COST_FLOW
#define ACM_GRAPH_INTEGER_COST_FLOW
struct FlowPrice;
template <class Cost = int> struct MinCostFlow {
    static constexpr bool real = is_floating_point_v<Cost>;
    using Sum = conditional_t<real, long double, i128>;
    using Price = conditional_t<real, FlowPrice, i128>;
    struct Arc {
        int to, cap;
    };
    vector<Sum> cost{0};
    int n;
    Sum eps;
    u128 cap = 1;
    vector<vector<int>> g;
    vector<Arc> arc{{}, {}};
    explicit MinCostFlow(int n, Sum eps = 0) : n(n), eps(eps), g(n + 1) {}
    int add_edge(int u, int v, int c, Sum w) {
        int i = ssize(arc);
        g[u].push_back(i);
        g[v].push_back(i + 1);
        if constexpr (real)
            if (w) cost[0] = max(cost[0], abs(w)), cap += c;
        cost.push_back(w);
        arc.push_back({v, c});
        arc.push_back({u, 0});
        return i / 2;
    }
    int flow(int id) const { return arc[2 * id + 1].cap; }
    optional<pair<int, Sum>> send(int s, int t, int limit = LLONG_MAX) {
        if (s == t || limit <= 0) return pair<int, Sum>{};
        if constexpr (real) return Price::send(*this, s, t, limit);
        return solve(s, t, limit, eps, cost);
    }
    template <class C>
    optional<pair<int, C>> solve(int s, int t, int limit, C eps, const vector<C>& price) {
        constexpr bool exact = is_floating_point_v<C>;
        using Label = conditional_t<exact, FlowPrice, i128>;
        int total = 0;
        Label spent{}, last{};
        if constexpr (!exact) last = price[0];
        vector<Label> d(n + 1);
        vector<int> p(n + 1);
        queue<int> q;
        // 正反弧共用原价。逆向在距离上直接做减法，避免取反 i128 最小值。
        auto relax = [&](int u, int i, bool tight) -> int {
            auto [v, cap] = arc[i];
            if (!cap) return 0;
            C w = price[i / 2];
            if constexpr (exact)
                return d[v].relax(d[u], i & 1 ? -w : w, eps, p[v], tight);
            else {
                i128 z;
                if (i & 1 ? __builtin_sub_overflow(d[u], w, &z)
                          : __builtin_add_overflow(d[u], w, &z))
                    return d[u] < 0 ? -1 : 0;
                if (tight) return z == d[v];
                if (p[v] && (z >= d[v] || u128(d[v]) - z <= u128(eps))) return 0;
                d[v] = z;
                return 1;
            }
        };
        while (total < limit) {
            fill(p.begin(), p.end(), 0);
            d[s] = {};
            p[s] = -1;
            q.push(s);
            // p 的负号表示在队中。无可达负环时，第 n 轮不应再有改善。
            for (int r = n; !q.empty(); --r) {
                if (!r) return nullopt;
                for (int k = ssize(q); k; --k) {
                    int u = q.front();
                    q.pop();
                    p[u] = -p[u];
                    for (int i : g[u]) {
                        int v = arc[i].to, ok = relax(u, i, false);
                        if (!ok) continue;
                        if (ok < 0 || u == v) return nullopt;
                        if (p[v] >= 0) q.push(v);
                        p[v] = -i;
                    }
                }
            }
            if (!p[t]) break;
            // 先沿前驱送一条。同价时试送紧路，复用 p 的负号标记当前栈。
            vector<int> cur;
            int before = total, u = t;
            while (u) {
                if (u == t) {
                    int x = limit - total;
                    for (int v = t; v != s; v = arc[p[v] ^ 1].to)
                        x = min(x, arc[p[v] = abs(p[v])].cap);
                    for (int v = t; v != s; v = arc[p[v] ^ 1].to)
                        arc[p[v]].cap -= x, arc[p[v] ^ 1].cap += x;
                    if ((total += x) == limit || last != d[t]) break;
                    cur.resize(n + 1);
                    p[u = s] = -1;
                } else if (cur[u] == ssize(g[u])) {
                    // 退到源点时，标记 −1 经反弧 0 回到哨兵点。
                    u = arc[(-exchange(p[u], 0)) ^ 1].to;
                } else {
                    int i = g[u][cur[u]], v = arc[i].to;
                    if (p[v] > 0 && relax(u, i, true) > 0)
                        p[v] = -i, u = v;
                    else
                        ++cur[u];
                }
            }
            last = d[t];
            if constexpr (exact)
                last.charge(spent, total - before);
            else
                spent = u128(spent) + u128(total - before) * last;
        }
        return pair{total, C(spent)};
    }
};
#endif

#ifndef ACM_GRAPH_MIN_COST_FLOW
#define ACM_GRAPH_MIN_COST_FLOW
struct FlowPrice {
    using F = long double;
    F h = 0;
    vector<F> t;
    static optional<pair<int, F>> send(auto& f, int s, int t, int limit) {
        bool sink = f.g[s].size() > f.g[t].size();
        u128 q = 1;
        for (int i : f.g[sink ? t : s]) q += f.arc[i ^ sink].cap;
        signed h;
        frexp(f.cost[0], &h);
        int b = h + int64_t(bit_width(min(f.cap, u128(f.n) * min<u128>(limit, q))));
        if (b >= LDBL_MAX_EXP) return f.solve(s, t, limit, f.eps, f.cost);
        int e = min<int>(LDBL_MAX_EXP - 1, min(126, 2 * LDBL_MANT_DIG) - b);
        // 只在每个单价都能精确缩放成整数时共用整数内核。
        F scale = ldexp(1.L, e);
        FlowPrice offset, sum;
        vector<i128> w(f.cost.size());
        for (int i = 1; i < ssize(w); ++i) {
            F x = f.cost[i];
            F y = x * scale;
            int hi = y * 0x1p-63L;
            F r = y - hi * 0x1p63L;
            if ((x && !y) || int64_t(r) != r) {
                int u = f.arc[2 * i + 1].to, v = f.arc[2 * i].to;
                if (u == v && x > 0 && !f.flow(i)) continue;
                if (f.g[u].size() != 1) swap(u, v), x = -x;
                if (f.g[u].size() != 1 || bit_width(u64(limit)) > LDBL_MANT_DIG)
                    return f.solve(s, t, limit, f.eps, f.cost);
                if (u == s || u == t) offset.add(u == s ? x : -x);
            } else
                w[i] = (i128(hi) << 63) + int64_t(r);
        }
        if (offset.h) {
            F k = offset.h * scale;
            w[0] = !k || !offset.t.empty() || k != i128(k) ? i128(1) << 126 : -i128(k);
        }
        i128 tol = f.eps && ilogb(f.eps) + e >= 127 ? numeric_limits<i128>::max()
                                                    : i128(f.eps * scale);
        auto z = f.solve(s, t, limit, tol, w);
        if (!z) return nullopt;
        // 补回整数转浮点的余数，按最近偶数舍入。
        F x = z->second;
        if (offset.h) offset.charge(sum, z->first);
        sum.add(x / scale);
        sum.add(F(z->second - i128(x)) / scale);
        return pair{z->first, F(sum)};
    }
    F diff(const FlowPrice& z, F eps = 0) const {
        F y = z.h;
        // 先减同号的项，过早上溢会掩盖与 eps 的平局。
        if (h > 0 && y < 0) swap(y, eps);
        auto d = *this;
        d.add(-y);
        d.add(-eps);
        for (F x : z.t) d.add(-x);
        return d.h;
    }
    bool operator==(const FlowPrice& z) const { return !diff(z); }
    // 返回就近舍入丢掉的尾项，a + b = 新 a + 返回值。
    static F merge(F& a, F b) {
        if (abs(a) < abs(b)) swap(a, b);
        F c = a + b;
        if (!isfinite(c)) return a = c, 0;
        return b - (c - exchange(a, c));
    }
    void add(F x) {
        if (!x) return;
        // 异号抵消前，先防止最大有限值与同号尾项相加溢出。
        if (!t.empty() && abs(x) == LDBL_MAX && signbit(x) != signbit(h)) add(x /= 2);
        int k = 0;
        for (F y : t)
            if (F e = merge(x, y)) t[k++] = e;
        t.resize(k);
        if (F e = merge(x, h)) t.push_back(e);
        h = x;
        if (!h && !t.empty()) {
            h = t.back();
            t.pop_back();
        }
    }
    int relax(const FlowPrice& a, F w, F eps, bool seen, bool tight) {
        if (t.empty() && a.t.empty()) {
            if (seen && a.h + w > h) return 0;
            F x = w;
            if (!merge(x, a.h) && isfinite(x) && (!seen || !eps || h - x != eps)) {
                if (tight) return x == h;
                if (seen && h - x <= eps) return 0;
                h = x;
                return 1;
            }
        }
        return slow(a, w, eps, seen, tight);
    }
    int slow(const FlowPrice& a, F w, F eps, bool seen, bool tight) {
        // 误差带外可直接判序。带内再用展开精算。
        bool easy = !seen;
        if (seen) {
            auto tail = [](const auto& v) { return v.t.empty() ? 0.L : abs(v.t.back()); };
            F e = 8 * ((abs(h) + abs(a.h) + abs(w) + eps) * LDBL_EPSILON + tail(a) +
                       tail(*this));
            F d = h - a.h - w - (tight ? 0 : eps);
            if (d < -e || (tight && d > e)) return 0;
            if (d > e) easy = true;
        }
        FlowPrice tmp;
        auto& z = easy ? *this : tmp;
        z = a;
        z.add(w);
        // 简单路均可表，正溢出不能改善最短路，负溢出必有可达负环。
        if (!isfinite(z.h)) {
            if (!seen) throw overflow_error("cost");
            return w < 0 ? -1 : 0;
        }
        if (tight) return z == *this;
        if (easy) return 1;
        if (diff(z, eps) <= 0) return 0;
        *this = move(z);
        return 1;
    }
    void charge(FlowPrice& cost, int k) const {
        if (u64(F(k)) != u64(k)) throw overflow_error("flow");
        auto pay = [&](F x) {
            F y = k * x;
            cost.add(fmal(x, k, -y));
            cost.add(y);
        };
        // 把整批增量的误差与尾项夹在两份主项之间。
        F x = h / 2, y = x * k;
        cost.add(y);
        cost.add(fmal(x, k, -y));
        for (F z : t) pay(z);
        pay(h - x);
        if (!isfinite(cost.h)) throw overflow_error("cost");
    }
    explicit operator F() const {
        F a = h;
        for (int j = ssize(t); j--;)
            if (F e = merge(a, t[j])) {
                // 舍入中点的下一小项同号，向相邻浮点数再走一步。
                if (j && signbit(e) == signbit(t[j - 1]) && (a + 2 * e) - a == 2 * e)
                    a += 2 * e;
                break;
            }
        return a;
    }
};
#endif
