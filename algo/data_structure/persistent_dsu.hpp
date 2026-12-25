#ifndef ACM_DATA_STRUCTURE_PERSISTENT_DSU
#define ACM_DATA_STRUCTURE_PERSISTENT_DSU
// 可持久化并查集：每次合并得到一个新版本，旧版本还能查、还能接着改。
struct PersistentDsu
{
  // 每个版本是一个数组 p，存在一棵八叉树里，版本号就是树根的编号。
  // p[x] 为正是 x 的上级，否则 x 是代表，组里有 1 - p[x] 个点。
  // 0 号节点的孩子全是 0，正好表示每个点单独一组。
  // 节点很多，用 32 位存省内存。
  vector<array<int32_t, 8>> t{{}};
  // 点号每 3 个二进制位决定走第几个孩子，top 是根那层右移的位数。
  int top;
  explicit PersistentDsu(int n) : top((bit_width((u64)n) - 1) / 3 * 3) {}

  // 读版本 v 的 p[x]。
  int get(int v, int x) const
  {
    for (int s = top; s >= 0; s -= 3) v = t[v][x >> s & 7];
    return v;
  }
  // 在以 u 为根的子树里把 p[x] 改成 val，返回新的根。
  // 编号小于 old 的节点属于旧版本，抄一份再改，其余的直接改。
  int set(int u, int s, int x, int val, int old)
  {
    if (s < 0) return val;
    if (u < old)
    {
      t.push_back(t[u]);
      u = ssize(t) - 1;
    }
    int c = set(t[u][x >> s & 7], s - 3, x, val, old);
    t[u][x >> s & 7] = c;
    return u;
  }

  // 不能把沿途的点直接挂到代表名下，那样每次查询都要新建节点。
  int find(int v, int x) const
  {
    for (int p = get(v, x); p > 0; p = get(v, x)) x = p;
    return x;
  }
  int size(int v, int x) const { return 1 - get(v, find(v, x)); }
  bool same(int v, int x, int y) const { return find(v, x) == find(v, y); }

  // 在版本 v 上合并 x 和 y 的组，返回新版本号。同组就返回 v。
  int unite(int v, int x, int y)
  {
    x = find(v, x);
    y = find(v, y);
    if (x == y) return v;
    // a、b 等于 1 减组的大小，所以值更大的组更小。
    int a = get(v, x), b = get(v, y), old = t.size();
    if (a > b) swap(x, y);
    // 现在 x 是较大的组，把 y 挂到 x 下面。
    v = set(v, top, y, x, old);
    // 1 减去新的大小 (1-a) + (1-b)，得到 a + b - 1。
    return set(v, top, x, a + b - 1, old);
  }
};
#endif
