// 读 n m q、m 条无向非负权仙人掌边和 q 对点。每行输出最短距离，不可达输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
const int inf = 4e18;

// 树不变时，常数时间求最近公共祖先 LCA。
struct LcaRmq
{
  // in 是 DFS 序。label 是链的标签，标签相同的点连成一条竖链。
  // mask 的每个 1 对应根到该点途经的一条链。
  // up[i] 是 DFS 序为 i 的点所在链的链顶的父亲。
  // 用 32 位存，省内存也更快。
  vector<unsigned> in, label, mask, up;
  // 取出二进制最低位的 1，例如 6 得到 2。
  static int low(int x) { return x & -x; }

  explicit LcaRmq(const vector<vector<int>>& g = {}, int root = 1)
  {
    int n = ssize(g) - 1;
    if (n <= 0) return;
    in.resize(n + 1);
    mask.resize(n + 1);
    up.resize(n + 1);
    // up 左边存 DFS 序，右边当栈用，两边不会撞上。mask 暂存父亲。
    up[n] = root;
    for (int i = 1, k = n; i <= n; ++i)
    {
      int u = up[k++];
      up[i] = u;
      in[u] = i;
      for (int v : g[u])
        if (v != mask[u])
        {
          mask[v] = u;
          up[--k] = v;
        }
    }
    build();
  }
  // 直接借用树剖算好的 DFS 序和父亲。
  explicit LcaRmq(const auto& h)
      : in(h.in.begin(), h.in.end()), mask(h.parent.begin(), h.parent.end()),
        up(h.rev.begin(), h.rev.end())
  {
    build();
  }
  void build()
  {
    // 倒着走，孩子先于父亲。每个点取子树的 DFS 序中 low 最大的数。
    label = in;
    for (int u : views::reverse(up))
    {
      int p = mask[u];
      if (p && low(label[p]) < low(label[u])) label[p] = label[u];
    }
    // 正着走，父亲先于孩子。mask 和 up 从暂存内容改成最终含义。
    // 与父亲同链就沿用父亲那条链的答案，否则自己就是链顶。
    for (auto& x : up)
    {
      int u = x, p = mask[u];
      mask[u] = mask[p] | low(label[u]);
      x = label[u] == label[p] ? up[in[p]] : p;
    }
  }
  int lca(int u, int v) const
  {
    // d 是两个标签最高的不同位，比它低的位不可信，先去掉。
    // 剩下的公共位里最低的是 h，对应离两点最近的共同链。
    int d = bit_floor<u64>((label[u] ^ label[v]) | 1);
    int h = low(mask[u] & mask[v] & -d);
    // 把 x 提到这条共同链上。k 对应 x 往上走时，进入它之前的那条链。
    // 由 k 拼出那条链的标签。标签也是链上某点的 DFS 序，可直接查 up。
    auto lift = [&](int x)
    {
      int k = bit_floor<u64>(mask[x] & (h - 1));
      return k ? up[(label[x] & -k) | k] : x;
    };
    // 两点已在同一条竖链上，DFS 序较小的更靠上，就是 LCA。
    u = lift(u);
    v = lift(v);
    return in[u] < in[v] ? u : v;
  }
};

// 仙人掌（每条边至多在一个环里）上求两点最短距离，用圆方树。
// 圆方树：原来的点叫圆点，每个环新建一个方点，代替环上的边。
struct Cactus
{
  // 1 到 n 是圆点，root = n+1 是虚根，连着每个连通块，更大的是方点。
  // g 是圆方树，只存孩子。方点的孩子是环上除环顶外的点，从环尾往上排。
  // d 是圆点到所在连通块起点的最短距离。
  // s 是沿 DFS 树走到该点的长度，len 是方点对应的环长。
  // ring 是圆点的父亲方点的编号，父亲不是方点时为 0。
  // f 用来在圆方树上求 LCA。
  int root;
  vector<int> s, d, len;
  // 编号类的大数组用 32 位存，省内存也更快。
  vector<int32_t> ring;
  vector<vector<int>> g;
  LcaRmq f;
  // 换题改这里：环长为 l，两点在环上一个方向相距 t，返回该走多远。
  static int arc(int t, int l) { return min(t, l - t); }

  Cactus(int n, const vector<array<int, 3>>& edges)
      : root(n + 1), s(n + 2), d(n + 2), len(n + 2), ring(n + 2), g(n + 2)
  {
    // 链式前向星：edges[k] 拆成 2k+2 和 2k+3 两个方向，互为 i^1。
    vector<int32_t> head(n + 1), nxt(2 * edges.size() + 2);
    for (int i = 2; i < ssize(nxt); ++i)
    {
      int u = edges[i / 2 - 1][i & 1];
      nxt[i] = head[u];
      head[u] = i;
    }
    // fa 是 DFS 树上的父亲，方点的 fa 是环顶。order 按访问顺序存点。
    // from[u] 是从父亲走到 u 的那个方向的编号。
    vector<int32_t> fa(n + 2), from(n + 2), dfn(n + 2), order;
    order.reserve(n);
    auto visit = [&](int u, int p)
    {
      fa[u] = p;
      order.push_back(u);
      dfn[u] = ssize(order);
    };
    // 用循环写的 DFS，链很长也不会爆栈。head[u] 是 u 下一条要看的边。
    for (int st = 1; st <= n; ++st)
    {
      if (dfn[st]) continue;
      visit(st, root);
      for (int u = st; u != root;)
      {
        int i = head[u];
        if (!i)
        {
          u = fa[u];
          continue;
        }
        head[u] = nxt[i];
        // 不沿来时的边走回父亲。
        if (i == (from[u] ^ 1)) continue;
        auto [a, b, w] = edges[i / 2 - 1];
        int v = a ^ b ^ u;
        if (!dfn[v])
        {
          visit(v, u);
          from[v] = i;
          s[v] = s[u] + w;
          u = v;
        }
        else if (dfn[v] < dfn[u])
        {
          // 连回祖先 v，找到一个环：v 是环顶，u 是环尾。新建方点 q。
          int q = ssize(g);
          g.emplace_back();
          len.push_back(s[u] - s[v] + w);
          g[v].push_back(q);
          for (int x = u; x != v; x = fa[x])
          {
            ring[x] = q;
            g[q].push_back(x);
          }
          fa.push_back(v);
        }
      }
    }
    // 按访问顺序算 d，父亲先算好，再算孩子。
    for (int u : order)
    {
      int q = ring[u];
      if (q)
      {
        // u 在环上，p 是环顶，两个方向走较短的。
        int p = fa[q];
        d[u] = d[p] + arc(s[u] - s[p], len[q]);
      }
      else
      {
        // 不在环上的边照搬到圆方树里。
        int p = fa[u];
        g[p].push_back(u);
        d[u] = d[p] + s[u] - s[p];
      }
    }
    f = LcaRmq(g, root);
  }
  // 不连通返回 inf。
  int distance(int u, int v) const
  {
    int x = f.lca(u, v);
    if (x == root) return inf;
    // LCA 是圆点，两条路在它那里会合，套用树的公式。
    if (x < root) return d[u] + d[v] - 2 * d[x];
    // LCA 是方点，找出 u、v 各从环上哪个点进来，也就是 x 的哪个孩子。
    // 自己就在这个环上时答案是自己，否则按 DFS 序二分。
    // f 从后往前访问孩子，所以 g[x] 里的 DFS 序递减。
    auto child = [&](int u)
    {
      if (ring[u] == x) return u;
      auto later = [&](int c) { return f.in[c] > f.in[u]; };
      return *ranges::partition_point(g[x], later);
    };
    int a = child(u), b = child(v);
    return d[u] - d[a] + d[v] - d[b] + arc(abs(s[a] - s[b]), len[x]);
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m, q;
  cin >> n >> m >> q;
  vector<array<int, 3>> edges(m);
  for (auto& [u, v, w] : edges) cin >> u >> v >> w;
  Cactus cactus(n, edges);
  while (q--)
  {
    int u, v;
    cin >> u >> v;
    int d = cactus.distance(u, v);
    cout << (d == inf ? -1 : d) << '\n';
  }
}
