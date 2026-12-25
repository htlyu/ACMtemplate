#ifndef ACM_TREE_LCA_RMQ
#define ACM_TREE_LCA_RMQ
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
#endif

#ifndef ACM_GRAPH_CACTUS_FAST
#define ACM_GRAPH_CACTUS_FAST
namespace fast
{
// 仙人掌（每条边至多在一个环里）上求两点最短距离。
// 环顶是环上最先访问的点，环尾是最后访问的点，两者有边相连。
struct Cactus
{
  LcaRmq f;
  // d 是到根的最短距离，side 区分该从环的哪一侧走到环顶。
  // tail 是环尾。next 的正负有不同含义：
  // next > 0：本点在某个环上且不是它的环顶，next 是环上的下一点。
  // next < 0：沿桥往上，第一个这样的环上点是 -next，tail 也取自它。
  // tail 和 next 只存点号，用 32 位存，省内存也更快。
  struct Point
  {
    int d, side;
    int32_t tail, next;
  };
  // h[u] 是点 u 的上述信息，n+1 是虚根。
  vector<Point> h;
  Cactus(int n, const vector<array<int, 3>>& edges)
  {
    h.resize(n + 2);
    // 每条边拆成编号 i 和 i^1 的两个方向，连成邻接链表。
    vector<int> head(n + 1), nxt(2 * edges.size() + 2);
    for (int i = 2; i < ssize(nxt); ++i)
    {
      int u = edges[i / 2 - 1][i & 1];
      nxt[i] = head[u];
      head[u] = i;
    }
    // p 存 DFS 父亲，f.up 存访问顺序，都直接放进 LCA 的数组里。
    // n+1 是虚根，所有连通块都挂在它下面。
    auto& p = f.mask;
    p.resize(n + 2);
    f.in.resize(n + 2);
    f.up = {0, (unsigned)n + 1};
    f.up.reserve(n + 2);
    for (int s = 1; s <= n; ++s)
    {
      if (p[s]) continue;
      p[s] = n + 1;
      f.up.push_back(s);
      for (int u = s; u != n + 1;)
      {
        int i = head[u];
        if (!i)
        {
          u = p[u];
          continue;
        }
        // 取走这个方向并记 -1，若反方向已走过就跳过。
        head[u] = exchange(nxt[i], -1);
        if (nxt[i ^ 1] < 0) continue;
        auto [a, b, w] = edges[i / 2 - 1];
        int v = a ^ b ^ u;
        // 新点：side 暂存沿树走下来的长度，d 暂存到父亲的边长。
        if (!p[v])
        {
          p[v] = u;
          h[v].side = h[u].side + w;
          h[v].d = w;
          f.up.push_back(v);
          u = v;
          continue;
        }
        // 遇到祖先 v，得到一个环：v 是环顶，u 是环尾，len 是环长。
        // 从 u 往上，把环顶以外的点都记到这个环上。
        int len = h[u].side - h[v].side + w;
        for (int x = u, y = v; x != v; y = x, x = p[x])
        {
          // 到环顶有两个方向：沿树走 down，反着走 len - down。
          int down = h[x].side - h[v].side;
          h[x].d = min(down, len - down);
          h[x].side = down > len - down ? len : 0;
          h[x].tail = u;
          h[x].next = y;
        }
      }
    }
    // 从上往下累加到根的距离。v 是起算的点：环上点从环顶算，环尾 z
    // 的下一点就是环顶。其余的点从父亲算。
    // 设环顶到根距离为 D，两侧的点 side 分别是 2D 和 2D+环长。
    for (int i = 1; i <= n + 1; ++i)
    {
      int x = f.up[i], z = h[x].tail, v = z ? h[z].next : p[x];
      f.in[x] = i;
      h[x].d += h[v].d;
      if (z) h[x].side += 2 * h[v].d;
      else
      {
        h[x].tail = h[v].tail;
        h[x].next = -at(v);
      }
    }
    f.build();
  }
  // 从 u 沿桥往上（含 u），第一个 next > 0 的点，没有则为 0。
  int at(int u) const { return h[u].next > 0 ? u : -h[u].next; }
  // 不连通返回 inf。
  int distance(int u, int v) const
  {
    int s = h[u].d + h[v].d;
    int x = at(u), y = at(v);
    // 若两点挂在同一个环的不同位置，可直接套最后的公式。
    if (h[u].tail != h[v].tail || x == y)
    {
      // 否则重新找 x、y，先看 LCA 在不在环上。
      x = f.lca(u, v);
      if (x == ssize(h) - 1) return inf;
      int z = h[x].tail, c = h[x].next;
      // LCA 下方没有同一个环的点，两条路在 LCA 会合即可。
      if (c <= 0 || x == z) return s - 2 * h[x].d;
      if (f.in[u] > f.in[v]) swap(u, v);
      // u、v 至多一个在 c 的子树里，按访问顺序选出可能的那个。
      // y 是它走到这个环时的位置，若都不在则 y 等于 x。
      int p = f.in[u] >= f.in[c] ? u : v;
      y = f.lca(p, z);
    }
    // x、y 在同一环上。同侧直接相减，异侧比较经环顶和不经环顶。
    int d = h[x].d, e = h[y].d, a = h[x].side, b = h[y].side;
    return s - (a == b ? 2 * min(d, e) : max(min(a, b), 2 * (d + e) - max(a, b)));
  }
};
} // namespace fast
#endif
