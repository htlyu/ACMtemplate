#ifndef ACM_DATA_STRUCTURE_RECENT_FOREST
#define ACM_DATA_STRUCTURE_RECENT_FOREST
// 依次加边。一旦成环，就删掉环上最早加入的那条边。
struct RecentForest
{
  // 每条实链用一棵伸展树存，中序就是链上点的顺序。
  // 块指伸展树里一个点的整棵子树，对应链上连续的一段。
  struct Node
  {
    // c 是左右孩子。p 为正是伸展树里的父亲。
    // p 为负说明本点是伸展树的根，-p 是整条链往上接到的点。
    // w 是本块与父亲之间那条边的编号，没有就是 inf。
    // low 的绝对值是一个点，块内最早的边就记在它的 w 里。
    // low 为负表示这一块还欠一次左右翻转。
    // 点号用 32 位存，省内存也更快。
    int32_t c[2]{}, p = 0, low = 0;
    int w = inf;
  };
  vector<Node> t;
  // time 是已经加过的边数，也就是最新一条边的编号。
  int time = 0;
  RecentForest(int n) : t(n + 1) {}
  // 从两个孩子重算 low，本块自己的 w 不算在内。
  void pull(int x)
  {
    auto better = [&](int a, int b) { return t[a].w < t[b].w ? a : b; };
    auto pick = [&](int c) { return better(c, abs(t[c].low)); };
    t[x].low = better(pick(t[x].c[0]), pick(t[x].c[1]));
  }
  // 下传翻转：交换左右孩子，把翻转标记交给它们。
  void push(int x)
  {
    auto& a = t[x];
    if (a.low >= 0) return;
    a.low = -a.low;
    swap(a.c[0], a.c[1]);
    for (int u : a.c) t[u].low = -t[u].low;
  }
  // 把 x 转到父亲 y 的上面。
  void rotate(int x)
  {
    int y = t[x].p, z = t[y].p, d = t[y].c[1] == x, b = t[x].c[!d];
    if (z > 0) t[z].c[t[z].c[1] == y] = x;
    t[x].p = z;
    t[b].p = t[x].c[!d] = y;
    t[y].p = x;
    t[y].c[d] = b;
    // x 接替 y 对外的边。中间块 b 换了父亲，它的边也要跟着换。
    swap(t[y].w, t[x].w);
    if (b) swap(t[y].w, t[b].w);
    // 只重算落下去的 y。x 还会继续动，最后由调用者重算。
    pull(y);
  }
  // 把 x 转到所在伸展树的根。
  void splay(int x)
  {
    // low 暂时只留正负号。单点的 low 是 0，存不下负号，
    // 所以先改成 1，免得上方晚些传来的翻转丢失。
    t[x].low = t[x].low < 0 ? -1 : 1;
    while (t[x].p > 0)
    {
      int y = t[x].p, z = t[y].p;
      if (z > 0) push(z);
      push(y);
      push(x);
      if (z > 0) rotate((t[y].c[1] == x) == (t[z].c[1] == y) ? y : x);
      rotate(x);
    }
    push(x);
  }
  // 把树根到 x 的路径变成一条实链，返回这条链的伸展树根。
  int access(int x)
  {
    int p = 0;
    for (int u = x; u; u = -t[u].p)
    {
      splay(u);
      // 断开 u 后面原来的一段，改接刚处理好的下段 p。
      int old = exchange(t[u].c[1], p);
      t[old].p = -u;
      t[p].p = u;
      pull(u);
      p = u;
    }
    return p;
  }

  // 加入边 u-v，返回被删边的编号，没删返回 0。
  int add(int u, int v)
  {
    ++time;
    if (u == v) return time;
    // 翻转根到 u 的路径，u 就成了整棵树的根。
    int a = access(u);
    t[a].low = -t[a].low;
    int path = access(v), old = 0, d = 0;
    // 条件成立说明 u、v 已连通，此时 path 这条链正是 u 到 v 的路径。
    if (a == path || t[a].p)
    {
      // 最早的边在 e 与它父亲 f 之间。把 f 转到根，再断开这条边。
      int e = t[path].low, f = t[e].p;
      old = t[e].w;
      splay(f);
      // d 为 1 表示断在 f 的右边。a 改成断下来的那一段。
      d = t[t[f].c[1]].w == old;
      a = exchange(t[f].c[d], 0);
    }
    // a 里已有新边的一个端点，x 是另一个。断在右边时 a 含 v，x 就是 u。
    int x = d ? u : v;
    splay(x);
    // 把 a 接到 x 空着的那一边，新边的编号就是当前时间。
    t[x].c[!d] = a;
    t[a].p = x;
    t[a].w = time;
    pull(x);
    return old;
  }
};
#endif
