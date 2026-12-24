#include <sys/resource.h>
#include "contest.hpp"
#include "algo/data_structure/block_rmq.hpp"
#include "algo/data_structure/hash_table.hpp"
#include "algo/data_structure/historical_sum.hpp"
#include "algo/data_structure/jump_forest.hpp"
#include "algo/data_structure/link_cut_tree.hpp"
#include "algo/data_structure/persistent_kth.hpp"
#include "algo/data_structure/range_components.hpp"
#include "algo/data_structure/range_fenwick_2d.hpp"
#include "algo/data_structure/segment_beats.hpp"
#include "algo/data_structure/sparse_table.hpp"
#include "algo/data_structure/sparse_table_2d.hpp"
#include "algo/data_structure/winning_cards.hpp"
#include "algo/dp/dynamic_independent_set.hpp"
#include "algo/dp/top_k_penalty.hpp"
#include "algo/graph/balanced_assignment.hpp"
#include "algo/graph/dense_dijkstra.hpp"
#include "algo/graph/dijkstra.hpp"
#include "algo/graph/dinic.hpp"
#include "algo/graph/two_sat.hpp"
#include "algo/linear_algebra/xor_basis.hpp"
#include "algo/math/sieve.hpp"
#include "algo/misc/dynamic_bitset.hpp"
#include "algo/misc/fast_io.hpp"
#include "algo/misc/pbds.hpp"
#include "algo/string/persistent_trie.hpp"
#include "algo/string/sam_endpos.hpp"
#include "algo/string/subtree_distance_xor.hpp"
#include "algo/string/sais.hpp"
#include "algo/string/suffix_array.hpp"
#include "algo/string/suffix_automaton.hpp"
#include "algo/tree/hld.hpp"
#include "algo/tree/lca_rmq.hpp"
#include "grid_values.hpp"

mt19937_64 rng(20261224);

int random_in(int n) {
    return 1 + rng() % n;
}

pair<int, int> interval(int n) {
    int l = random_in(n), r = random_in(n);
    if (l > r) swap(l, r);
    return {l, r};
}

vector<int> random_array(int n) {
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = random_in(10000000000LL);
    return a;
}

vector<vector<int>> random_tree(int n) {
    vector<vector<int>> g(n + 1);
    for (int i = 2; i <= n; ++i) {
        int p = random_in(i - 1);
        g[i].push_back(p);
        g[p].push_back(i);
    }
    return g;
}

u64 measure(string_view name) {
    u64 check = 0;
    auto mix = [&](u64 x) { check = check * 1000003 + x; };

    if (name == "sparse" || name == "block") {
        int n = 500000;
        auto a = random_array(n);
        auto run = [&](const auto& table) {
            for (int i = 0; i < 500000; ++i) {
                auto [l, r] = interval(n);
                mix(table.query(l, r));
            }
        };
        if (name == "sparse")
            run(SparseTable(a, true));
        else
            run(BlockRmq(a));
    } else if (name == "grid" || name == "grid_values") {
        int n = 480;
        vector<vector<int>> grid(n + 1);
        for (int i = 1; i <= n; ++i) grid[i] = random_array(n);
        auto run = [&](const auto& table) {
            for (int i = 0; i < 150000; ++i) {
                auto [x1, x2] = interval(n);
                auto [y1, y2] = interval(n);
                mix(table.query(x1, y1, x2, y2));
            }
        };
        if (name == "grid")
            run(SparseTable2D(grid));
        else
            run(GridValues(grid));
    } else if (name == "range_grid") {
        int n = 1200;
        RangeFenwick2D t(n, n);
        for (int i = 0; i < 200000; ++i) {
            auto [a, b] = interval(n);
            auto [c, d] = interval(n);
            if (i & 1)
                mix(t.sum(a, c, b, d));
            else
                t.add(a, c, b, d, random_in(100) - 51);
        }
    } else if (name == "kth" || name == "kth_sum") {
        int n = 150000;
        PersistentKth tree(random_array(n), name == "kth_sum");
        for (int i = 0; i < 100000; ++i) {
            auto [l, r] = interval(n);
            mix(tree.kth(l, r, random_in(r - l + 1)));
        }
    } else if (name == "beats") {
        int n = 200000;
        SegmentBeats tree(random_array(n));
        for (int i = 0; i < n; ++i) {
            auto [l, r] = interval(n);
            int x = random_in(10000000000LL);
            switch (i % 4) {
                case 0:
                    tree.add(l, r, x % 100 - 50);
                    break;
                case 1:
                    tree.chmin(l, r, x);
                    break;
                case 2:
                    tree.chmax(l, r, x);
                    break;
                default:
                    mix(tree.query(l, r).sum);
            }
        }
    } else if (name == "cards") {
        int n = 200000, p = 1000000000000LL;
        vector<array<int, 3>> cards(n);
        for (auto& a : cards)
            for (auto& x : a) x = random_in(p);
        i128 answer = winning_cards(p, p, p, move(cards));
        mix(answer);
        mix(answer >> 64);
    } else if (name == "history") {
        int n = 500000;
        HistoricalSum t(n);
        for (int i = 0; i < 300000; ++i) {
            auto [l, r] = interval(n);
            if (i % 3 == 0)
                t.add(l, r, i);
            else if (i % 3 == 1)
                t.sample(l, r);
            else
                mix(t.query(l, r).second);
        }
    } else if (name == "lct") {
        int n = 100000;
        LinkCutTree<> t(vector<int>(n + 1, 1));
        for (int i = 2; i <= n; ++i) t.link(i - 1, i);
        for (int i = 0; i < n; ++i) {
            auto [l, r] = interval(n);
            auto value = t.query(l, r);
            if (value != r - l + 1) throw logic_error("LCT");
            mix(*value);
        }
    } else if (name == "jumps") {
        int n = 300000;
        JumpForest t(vector<int>(n + 1, 1));
        if (t.jumps(1) != n) throw logic_error("JumpForest");
        for (int i = 0; i < n; ++i) {
            int x = random_in(n);
            if (i & 1)
                t.set(x, random_in(40));
            else
                mix(t.jumps(x));
        }
    } else if (name == "components") {
        int n = 80000, m = 200000;
        vector<pair<int, int>> edges(m);
        for (auto& [x, y] : edges) x = random_in(n), y = random_in(n);
        RangeComponents t(n, edges);
        for (int i = 0; i < m; ++i) {
            auto [l, r] = interval(m);
            mix(t.count(l, r));
        }
    } else if (name == "hash" || name == "unordered" || name == "pbds") {
        int n = 300000;
        vector<int> keys(n);
        for (auto& x : keys) x = random_in(2 * n);
        auto run = [&](auto& table) {
            for (int x : keys) ++table[x];
            for (int x : keys) mix(table[x]);
        };
        if (name == "hash") {
            HashTable table(300007);
            run(table);
        } else if (name == "pbds") {
            PbdsMap table;
            run(table);
        } else {
            unordered_map<int, int> table;
            table.reserve(n);
            run(table);
        }
    } else if (name == "hld" || name == "lca") {
        int n = 200000;
        auto g = random_tree(n);
        auto run = [&](const auto& t) {
            for (int i = 0; i < 1000000; ++i) {
                int x = random_in(n), y = random_in(n);
                mix(t.lca(x, y));
            }
        };
        if (name == "hld")
            run(Hld(g));
        else
            run(LcaRmq(g));
    } else if (name == "dynamic_dp") {
        int n = 100000;
        auto g = random_tree(n);
        DynamicIndependentSet tree(g, random_array(n));
        for (int i = 0; i < 50000; ++i) {
            int u = random_in(n);
            tree.set(u, random_in(1000000000));
            mix(tree.best());
        }
    } else if (name == "top_k") {
        vector<pair<int, int>> a(200000);
        for (auto& [x, y] : a) x = random_in(1000000000), y = random_in(1000000000);
        for (i128 answer : top_k_penalty(move(a))) mix(answer);
    } else if (name == "dijkstra") {
        int n = 200000;
        WeightedGraph g(n + 1);
        for (int i = 1; i < n; ++i) g[i].push_back({i + 1, 1});
        for (int i = n - 1; i < 500000; ++i)
            g[random_in(n)].push_back({random_in(n), random_in(100)});
        for (int d : dijkstra(g, 1).dist) mix(d);
    } else if (name == "dense" || name == "dense_heap") {
        int n = 2000;
        if (name == "dense") {
            vector g(n + 1, vector<int>(n + 1, graph_inf));
            for (int u = 1; u <= n; ++u)
                for (int v = 1; v <= n; ++v)
                    if (u != v) g[u][v] = random_in(100000);
            for (int d : dense_dijkstra(g, 1)) mix(d);
        } else {
            WeightedGraph g(n + 1);
            for (int u = 1; u <= n; ++u) {
                g[u].reserve(n - 1);
                for (int v = 1; v <= n; ++v)
                    if (u != v) g[u].push_back({v, random_in(100000)});
            }
            for (int d : dijkstra(g, 1).dist) mix(d);
        }
    } else if (name == "scc") {
        int n = 500000;
        vector<vector<int>> g(n + 1);
        for (int i = 1; i < n; ++i) g[i].push_back(i + 1);
        Scc s(g);
        if (s.count != n) throw logic_error("SCC");
        mix(s.count);
    } else if (name == "sat") {
        int n = 100000;
        TwoSat sat(n);
        vector<int> ids(n);
        iota(ids.begin(), ids.end(), 1LL);
        sat.at_most_one(ids);
        sat.force(n);
        auto solution = sat.solve();
        if (!solution || ranges::count(*solution, 1LL) != 1 || !solution->back())
            throw logic_error("2-SAT");
        mix(sat.edges.size());
    } else if (name == "dinic") {
        int n = 20000, s = 2 * n + 1, t = s + 1;
        Dinic d(t);
        for (int i = 1; i <= n; ++i) {
            d.add_edge(s, i, 1);
            d.add_edge(n + i, t, 1);
            d.add_edge(i, n + i, 1);
            for (int j = 0; j < 3; ++j) d.add_edge(i, n + random_in(n), 1);
        }
        auto flow = d.max_flow(s, t);
        if (flow != n) throw logic_error("Dinic");
        mix(flow);
    } else if (name == "balanced") {
        int n = 18;
        vector a(n + 1, vector<int>(n + 1));
        auto b = a;
        for (auto* matrix : {&a, &b})
            for (auto& row : *matrix)
                for (int& x : row) x = random_in(10000) - 5000;
        mix(balanced_assignment(a, b));
    } else if (name.starts_with("suffix") || name.starts_with("sais")) {
        string s(500000, 'a');
        for (int i = 0; i < ssize(s); ++i)
            s[i] = name.ends_with("repeat") ? "abacaba"[i % 7] : 'a' + rng() % 26;
        auto order = name.starts_with("sais") ? sais(s) : suffix_array(s);
        for (int x : order) mix(x);
    } else if (name == "sam") {
        string s(150000, 'a');
        for (char& c : s) c += rng() % 26;
        mix(SuffixAutomaton(s).distinct());
    } else if (name == "endpos" || name == "endpos_repeat") {
        int n = 100000;
        string s(n, 'a');
        if (name == "endpos")
            for (char& c : s) c += rng() % 8;
        SamEndpos t(s);
        for (int i = 0; i < n; ++i) {
            int l = random_in(n) - 1, r = min(n, l + random_in(20));
            auto [total, best, id] = t.query(1, n, l, r);
            if (name == "endpos_repeat" &&
                (total != n - (r - l) + 1 || best != 1 || id != r - l))
                throw logic_error("SamEndpos");
            mix(total);
            mix(best);
            mix(id);
        }
    } else if (name == "persistent_trie") {
        int n = 150000;
        PersistentTrie trie(30, n);
        for (int i = 0; i < n; ++i) trie.append(rng() % (1ULL << 30));
        for (int i = 0; i < 100000; ++i) {
            auto [l, r] = interval(n);
            mix(trie.max_xor(l, r, rng() % (1ULL << 30)).value());
        }
    } else if (name == "comb") {
        int n = 530000;
        vector<vector<int>> g(n + 1);
        vector<u64> a(n + 1);
        for (int u = 2; u <= n; ++u) {
            int p = u <= n / 2 ? u - 1 : u - n / 2;
            g[u].push_back(p);
            g[p].push_back(u);
            a[u] = rng() % (1ULL << 20);
        }
        for (auto x : subtree_distance_xor<32>(Hld(g).parent, a)) mix(x);
    } else if (name == "sieve") {
        mix(Sieve(5000000).primes.size());
    } else if (name == "xor") {
        XorBasis b;
        for (int i = 0; i < 500000; ++i) {
            b.insert(rng());
            mix(b.max_xor(rng()));
        }
    } else if (name == "bitset" || name == "fixed") {
        constexpr int n = 1LL << 20;
        auto run = [&](auto bits) {
            bits.set(0);
            for (int i = 0; i < 1000; ++i) {
                bits |= bits << random_in(2000);
                mix(bits.count());
            }
        };
        if (name == "bitset")
            run(DynamicBitset(n));
        else
            run(bitset<n>{});
    } else if (name == "iostream") {
        int x;
        while (cin >> x) {
            cout << x << '\n';
            mix(x);
        }
        cout.flush();
    } else if (name == "fast_io") {
        FastIo io;
        int x;
        while (io.read(x)) {
            if (!io.write(x)) throw runtime_error("write");
            mix(x);
        }
        if (!io.flush()) throw runtime_error("flush");
    } else {
        throw invalid_argument("unknown benchmark");
    }
    return check;
}

signed main(signed argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (argc != 2) return 2;
    auto start = chrono::steady_clock::now();
    u64 checksum = measure(argv[1]);
    chrono::duration<double, milli> elapsed = chrono::steady_clock::now() - start;
    // Linux 的 ru_maxrss 可能保留 exec 前父进程的峰值，优先读本进程映像的 VmHWM。
    int peak = 0;
    ifstream status("/proc/self/status");
    for (string key; status >> key;) {
        if (key == "VmHWM:") {
            status >> peak;
            break;
        }
        status.ignore(LLONG_MAX, '\n');
    }
    if (!peak) {
        rusage usage{};
        if (getrusage(RUSAGE_SELF, &usage)) return 1;
        peak = usage.ru_maxrss;
    }
    cerr << fixed << setprecision(3) << elapsed.count() << ' ' << peak << ' ' << checksum
         << '\n';
}
