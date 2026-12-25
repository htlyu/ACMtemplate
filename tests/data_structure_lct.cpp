#include "tests/test.hpp"
#include "algo/data_structure/link_cut_tree.hpp"
#include "algo/data_structure/dynamic_lca.hpp"

struct NaiveForest
{
  vector<set<int>> g;
  explicit NaiveForest(int n) : g(n + 1) {}
  vector<int> parents(int root) const
  {
    vector<int> p(g.size(), -1), q{root};
    p[root] = 0;
    for (size_t i = 0; i < q.size(); ++i)
      for (int v : g[q[i]])
        if (p[v] == -1) p[v] = q[i], q.push_back(v);
    return p;
  }
  vector<int> path(int x, int y) const
  {
    auto p = parents(x);
    vector<int> a;
    if (p[y] != -1)
      for (int i = y; i; i = p[i]) a.push_back(i);
    return a;
  }
  int size(int x, int parent = 0) const
  {
    int ans = 1;
    for (int u : g[x])
      if (u != parent) ans += size(u, x);
    return ans;
  }
};

int naive_lca(int x, int y, const vector<int>& p)
{
  set<int> ancestors;
  for (; x > 0; x = p[x]) ancestors.insert(x);
  for (; y > 0; y = p[y])
    if (ancestors.contains(y)) return y;
  return 0;
}

void test()
{
  // 回归：和与异或含义不同，更新必须作用到整条路径，非直接边不可切断。
  LinkCutTree tree(vector<int>{0, 3, 3, 7});
  CHECK(tree.link(1, 2) && tree.link(2, 3));
  CHECK(!tree.link(1, 3) && !tree.link(2, 2));
  CHECK(tree.query(1, 3) == 13);
  CHECK(tree.path_add(1, 3, 2));
  CHECK(tree.get(1) == 5 && tree.get(2) == 5 && tree.get(3) == 9);
  CHECK(!tree.cut(1, 3) && !tree.cut(1, 1));
  CHECK(tree.query(1, 3) == 19 && tree.edge_product(1, 2) == 2);
  CHECK(tree.cut(2, 1) && !tree.query(1, 3));
  CHECK(tree.path_size(1, 3) == 0 && !tree.path_add(1, 3, 2));
  CHECK(tree.get(1) == 5 && tree.get(3) == 9);
  CHECK(tree.tr[0].fa == 0 && !tree.tr[0].rev);
  LinkCutXor xors({0, 3, 3, 7});
  xors.link(1, 2);
  xors.link(2, 3);
  CHECK(xors.query(1, 3) == 7);
  LinkCutTree extremes(vector<int>{0, 1000000000, 1000000000});
  extremes.link(1, 2);
  CHECK(extremes.query(1, 2) == 2000000000);
  {
    int n = 150000;
    LinkCutTree chain(n);
    for (int i = 1; i < n; ++i) CHECK(chain.link(i, i + 1));
    CHECK(chain.lca(1, n / 2) == n / 2);
    CHECK(chain.path_size(1, n) == n);
    CHECK(chain.path_add(1, n, 1));
    CHECK(chain.query(1, n) == n);
    CHECK(chain.edge_product(n / 2, n / 2 + 1) == n / 2 * (n / 2));
    CHECK(chain.cut(n / 2, n / 2 + 1));
    CHECK(chain.component_size(1) == n / 2 && chain.component_size(n) == n / 2);
  }

  stress("link_cut_paths",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 14);
           record_case(n);
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -100, 100);
           auto b = a;
           LinkCutTree sum(a);
           LinkCutXor xo(a);
           LinkCutMin mi(a);
           NaiveForest g(n);
           for (int t = 0; t < 160; ++t)
           {
             int x = rnd(rng, 1, n), y = rnd(rng, 1, n), op = rnd(rng, 0, 11);
             if ((op == 3 || op == 4 || op == 8) && !g.g[x].empty() && (rng() & 1))
               y = *next(g.g[x].begin(), rnd(rng, 0, g.g[x].size() - 1));
             auto path = g.path(x, y);
             bool connected = !path.empty();
             CHECK(sum.connected(x, y) == connected);
             CHECK(sum.component_size(x) == g.size(x));
             if (op <= 2)
             {
               CHECK(sum.link(x, y) == !connected);
               CHECK(mi.link(x, y) == !connected);
               CHECK(xo.link(x, y) == !connected);
               if (!connected)
               {
                 g.g[x].insert(y);
                 g.g[y].insert(x);
               }
             }
             else if (op <= 4)
             {
               bool edge = g.g[x].contains(y);
               CHECK(sum.cut(x, y) == edge);
               CHECK(xo.cut(x, y) == edge);
               CHECK(mi.cut(x, y) == edge);
               g.g[x].erase(y);
               g.g[y].erase(x);
             }
             else if (op == 5)
             {
               int v = rnd(rng, -100, 100);
               a[x] = b[x] = v;
               sum.set(x, v);
               xo.set(x, v);
               mi.set(x, v);
             }
             else if (op <= 7)
             {
               int v = rnd(rng, -10, 10), m = rnd(rng, -1, 1);
               CHECK(sum.path_affine(x, y, m, v) == connected);
               for (int u : path) a[u] = a[u] * m + v;
             }
             else if (op == 8)
             {
               auto product = sum.edge_product(x, y);
               if (g.g[x].contains(y)) CHECK(product == g.size(x, y) * g.size(y, x));
               else CHECK(!product);
             }
             else if (op == 9)
             {
               sum.make_root(x);
               auto p = g.parents(x);
               int z = rnd(rng, 1, n);
               if (p[y] >= 0) CHECK(sum.subtree_size(y) == g.size(y, p[y]));
               if (p[y] >= 0 || p[z] >= 0) CHECK(sum.lca(y, z) == naive_lca(y, z, p));
             }
             else
             {
               CHECK(sum.path_size(x, y) == static_cast<int>(path.size()));
               int expected = 0, mn = LLONG_MAX, value = 0;
               for (int u : path)
               {
                 expected += a[u];
                 mn = min(mn, b[u]);
                 value ^= b[u];
               }
               if (connected)
               {
                 CHECK(sum.query(x, y) == expected);
                 CHECK(mi.query(x, y) == mn);
                 CHECK(xo.query(x, y) == value);
               }
               else CHECK(!sum.query(x, y) && !mi.query(x, y) && !xo.query(x, y));
             }
             CHECK(sum.get(x) == a[x] && mi.get(y) == b[y] && xo.get(y) == b[y]);
             CHECK(sum.tr[0].fa == 0 && !sum.tr[0].rev);
           }
         });

  stress("link_cut_mod",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 15), mod = rng() % 3 ? rnd(rng, 1, 50) : 2000000000;
           record_case(n, mod);
           auto norm = [&](i128 v)
           {
             v %= mod;
             return static_cast<int>(v < 0 ? v + mod : v);
           };
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -500, 500);
           LinkCutTree tree(a, mod);
           for (int& x : a) x = norm(x);
           NaiveForest g(n);
           for (int i = 2; i <= n; ++i)
           {
             int p = rnd(rng, 1, i - 1);
             CHECK(tree.link(i, p));
             g.g[i].insert(p);
             g.g[p].insert(i);
           }
           for (int t = 0; t < 100; ++t)
           {
             int x = rnd(rng, 1, n), y = rnd(rng, 1, n);
             auto path = g.path(x, y);
             if (rng() % 3)
             {
               int m = static_cast<int>(rng()), v = static_cast<int>(rng());
               CHECK(tree.path_affine(x, y, m, v));
               for (int u : path) a[u] = norm(static_cast<i128>(a[u]) * m + v);
             }
             else
             {
               i128 value = 0;
               for (int u : path) value += a[u];
               CHECK(tree.query(x, y) == norm(value));
             }
           }
           for (int i = 1; i <= n; ++i) CHECK(tree.get(i) == a[i]);
         });

  DynamicLca lone(4);
  CHECK(lone.link(2, 1) && lone.link(3, 2));
  CHECK(!lone.link(3, 4) && !lone.link(1, 3) && !lone.cut_parent(1));
  CHECK(lone.lca(1, 3) == 1 && !lone.lca(3, 4));
  CHECK(lone.cut_parent(2) && !lone.cut_parent(2) && !lone.lca(3, 1));
  CHECK(lone.link(2, 4) && lone.lca(3, 4) == 4);
  stress("link_cut_rooted",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 22);
           record_case(n);
           LinkCutTree tree(n);
           DynamicLca rooted(n);
           vector<int> parent(n + 1);
           auto root = [&](int x)
           {
             while (parent[x]) x = parent[x];
             return x;
           };
           for (int t = 0; t < 140; ++t)
           {
             int x = rnd(rng, 1, n), y = rnd(rng, 1, n);
             if (rng() % 3)
             {
               if (parent[x]) CHECK(!rooted.link(x, y));
               x = root(x);
               bool ok = x != root(y);
               CHECK(tree.link(x, y) == ok);
               CHECK(rooted.link(x, y) == ok);
               if (ok) parent[x] = y;
             }
             else
             {
               CHECK(tree.cut_parent(x) == (parent[x] != 0));
               CHECK(rooted.cut_parent(x) == (parent[x] != 0));
               parent[x] = 0;
             }
             CHECK(tree.find_root(x) == root(x) && tree.find_root(y) == root(y));
             int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
             CHECK(tree.lca(u, v) == naive_lca(u, v, parent));
             CHECK(rooted.lca(u, v) == naive_lca(u, v, parent));
           }
         });
}
