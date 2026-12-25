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
