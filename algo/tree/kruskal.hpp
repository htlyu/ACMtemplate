#ifndef ACM_DATA_STRUCTURE_DSU
#define ACM_DATA_STRUCTURE_DSU
// 并查集：合并两组，查询是否同组。
struct Dsu
{
  // p[x] 为负：x 是组的代表，-p[x] 是组的大小。
  // p[x] 为正：p[x] 是 x 的上级。
  vector<int> p;
  explicit Dsu(int n) : p(n + 1, -1) {}

  // 往上找代表，并把沿途的点直接挂到代表名下。
  int find(int x) { return p[x] < 0 ? x : p[x] = find(p[x]); }
  int size(int x) { return -p[find(x)]; }
  bool same(int u, int v) { return find(u) == find(v); }
  bool unite(int u, int v)
  {
    u = find(u);
    v = find(v);
    if (u == v) return false;
    // 存的是负数，值更大说明组更小。让 u 是较大的组。
    if (p[u] > p[v]) swap(u, v);
    p[u] += p[v];
    p[v] = u;
    return true;
  }
};
#endif

#ifndef ACM_TREE_KRUSKAL
#define ACM_TREE_KRUSKAL
// 求最小生成树，返回 {总权, 选中的边号}，不连通时返回空。边是 (u,v,w)。
inline optional<pair<int, vector<int>>> kruskal(int n, const vector<array<int, 3>>& edges)
{
  // 每项是 {边权, 边号, 两端}。边权放最前面，直接排序就是从轻到重。
  vector<array<int, 4>> a;
  a.reserve(edges.size());
  for (auto [u, v, w] : edges) a.push_back({w, ssize(a) + 1, u, v});
  // 换题改这里：求最大生成树就写 sort(a.rbegin(), a.rend())。
  sort(a.begin(), a.end());
  Dsu d(n);
  int sum = 0;
  vector<int> id;
  // 两端还不连通才选这条边。已经连通的再选就成环了。
  for (auto [w, i, u, v] : a)
    if (d.unite(u, v)) sum += w, id.push_back(i);
  if (ssize(id) < n - 1) return nullopt;
  return pair(sum, id);
}
#endif
