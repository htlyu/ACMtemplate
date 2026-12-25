#ifndef ACM_GRAPH_DIRECTED_MST
#define ACM_GRAPH_DIRECTED_MST
// 最小树形图：选 n-1 条有向边，让 root 能走到所有点，总权最小。
// 返回 {总权, 每个点选中的入边编号}，走不到时返回 {inf, {}}。
inline pair<int, vector<int>> directed_mst(int n, const vector<array<int, 3>>& edges,
                                           int root)
{
  // 每个点把自己的入边放进一个小根堆，堆里的一个节点就是一条边。
  // 堆顶的 val 是真实边权，其余节点只存比父亲大多少。
  // 所以把堆顶的 val 减去 x，就等于整堆一起减去 x。
  // son 是第一个孩子，next 是下一个兄弟，from 是边的起点。
  // 编号用 32 位存，省内存也更快。
  struct Node
  {
    int val;
    int32_t son, next, from;
  };
  vector<Node> t(edges.size() + 1);
  // 环会合成新点，新点从 n+1 开始编号，总点数不到 2n。
  // up[u] 是 u 被合进了哪个新点，fa 是找最外层新点的并查集。
  // seen[u] 是第几轮走到 u 的，0 表示没走过。
  vector<int32_t> heap(2 * n + 1), up(2 * n + 1), fa(2 * n + 1), seen(2 * n + 1);
  // id[u] 是 u 选中的入边。
  vector<int> id(2 * n + 1);
  iota(fa.begin(), fa.end(), 0);
  // 合并两堆：堆顶大的当另一个的孩子，val 改存差值。
  auto meld = [&](int x, int y)
  {
    if (!x || !y) return x + y;
    if (t[y].val < t[x].val) swap(x, y);
    t[y].val -= t[x].val;
    t[y].next = t[x].son;
    t[x].son = y;
    return x;
  };
  // 边 e 的起点现在属于哪个点。
  auto from = [&](int e)
  {
    int x = t[e].from;
    while (x != fa[x]) x = fa[x] = fa[fa[x]];
    return x;
  };
  // 反复删堆顶，直到堆顶的边从 u 外面来。返回新堆顶，0 表示堆空。
  // del 是要删的边。删一条边，它的孩子就散成许多小堆。
  // 先相邻两个合并放进 q，再从后往前合成一堆。
  // 这样删一条边平均是 O(log m)，一个个依次合并会慢。
  vector<int32_t> del, q;
  auto clean = [&](int x, int u)
  {
    if (!x || from(x) != u) return x;
    del.assign(1, x);
    int res = 0;
    for (int i = 0; i < ssize(del); ++i)
    {
      // y 是还没配上对的小堆，next 合并时会改，先记下来。
      int y = 0;
      for (int e = t[del[i]].son, nxt; e; e = nxt)
      {
        nxt = t[e].next;
        // 父亲要删了，把差值还原成真实边权。
        t[e].val += t[del[i]].val;
        if (from(e) == u) del.push_back(e);
        else if (!y) y = e;
        else
        {
          q.push_back(meld(y, e));
          y = 0;
        }
      }
      for (; !q.empty(); q.pop_back()) y = meld(y, q.back());
      res = meld(res, y);
    }
    return res;
  };

  for (int i = 1; i < ssize(t); ++i)
  {
    auto [u, v, w] = edges[i - 1];
    t[i] = {w, 0, 0, (int32_t)u};
    heap[v] = meld(heap[v], i);
  }
  int cnt = n, sum = 0;
  seen[root] = -1;
  // 从 s 出发，每次沿最小入边倒着走，直到碰上以前几轮走过的点。
  for (int s = 1; s <= n; ++s)
    for (int u = s; !seen[u];)
    {
      seen[u] = s;
      int x = clean(heap[u], u);
      if (!x) return {inf, {}};
      heap[u] = id[u] = x;
      // 先付这条边的钱，整堆减去它。以后换成别的边只补差价。
      sum += t[x].val;
      t[x].val = 0;
      u = from(x);
      if (seen[u] != s) continue;
      // 走回本轮的点，成环了。绕环一圈，把环上的点合成新点 cnt。
      for (++cnt; u != cnt; u = from(id[u]))
      {
        fa[u] = up[u] = cnt;
        heap[cnt] = meld(heap[cnt], heap[u]);
      }
    }
  // 从外到内拆环：进环的边指向 v，v 所在的各层都改用这条边。
  // 和外层用同一条边的点已经改过了，跳过。
  for (int c = cnt; c > n; --c)
    if (id[c] != id[up[c]])
      for (int v = edges[id[c] - 1][1]; v != c; v = up[v]) id[v] = id[c];
  id.resize(n + 1);
  return {sum, id};
}
#endif
