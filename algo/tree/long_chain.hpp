#ifndef ACM_TREE_LONG_CHAIN
#define ACM_TREE_LONG_CHAIN
// 长链剖分：每个点选子树最深的孩子接成链，其余孩子另起一条链。
struct LongChain
{
  // parent 是父亲，depth 是深度（根为 0），order 里父亲在孩子前面。
  // son 是子树最深的孩子（长儿子），没有为 0。len 是子树有几层。
  int n;
  vector<int> parent, depth, son, len, order;
  // 每条链在 ladder 里占一段，深一层下标就加一，pos[u] 是 u 的下标。
  // 链顶前面还存着它的祖先，个数是链长减一，走过根的填 0。
  // jump[h][u] 是 u 往上走 2 的 h 次方步的点。用 32 位存，省内存也更快。
  vector<int32_t> pos, ladder;
  vector<vector<int32_t>> jump;

  // table 传 false 就不建跳跃表，省内存，只能做 dp。
  explicit LongChain(const vector<vector<int>>& g, int root = 1, bool table = true)
      : n(g.size() - 1), parent(n + 1), depth(n + 1), son(n + 1), len(n + 1), order{root},
        pos(n + 1), ladder(2 * n + 1)
  {
    order.reserve(n);
    for (int i = 0; i < n; ++i)
    {
      int u = order[i];
      for (int v : g[u])
        if (v != parent[u])
        {
          parent[v] = u;
          depth[v] = depth[u] + 1;
          order.push_back(v);
        }
    }
    // 倒着走，孩子都已算完。u 比父亲现有的长儿子更深，就换成 u。
    // 根的父亲是 0，所以 son[0] 会被写成根，后面用不到它。
    for (int u : views::reverse(order))
    {
      int& s = son[parent[u]];
      len[u] = len[son[u]] + 1;
      if (len[u] > len[s]) s = u;
    }
    // 还没有位置的点就是链顶，放在下标 p。
    // v 沿链往下、往后填，w 沿父亲往上、往前填。
    int p = 0;
    for (int u : order)
    {
      if (pos[u]) continue;
      p += len[u];
      for (int i = 0, v = u, w = u; v; ++i, v = son[v], w = parent[w])
      {
        ladder[p + i] = v;
        ladder[p - i] = w;
        pos[v] = p + i;
      }
      p += len[u];
    }
    if (table) build_jump();
  }

  // 建跳跃表，kth_ancestor 要用。
  void build_jump()
  {
    jump.assign(1, {parent.begin(), parent.end()});
    for (int h = 1; (1LL << h) < len[order[0]]; ++h)
    {
      jump.emplace_back(n + 1);
      auto &a = jump[h - 1], &b = jump[h];
      for (int u = 1; u <= n; ++u) b[u] = a[a[u]];
    }
  }
  // 向上走 k 步，走过了根返回 0。
  int kth_ancestor(int u, int k) const
  {
    if (k > depth[u]) return 0;
    if (!k) return u;
    // 先跳不超过 k 的最大的 2 的幂，剩下的步数在 ladder 里直接减。
    int h = bit_width((u64)k) - 1;
    return ladder[pos[jump[h][u]] - (k - (1LL << h))];
  }
};

// 对每个点 u，求子树里哪一层的点最多，返回离 u 几步，并列取最近的。
inline vector<int> long_chain_widest(const vector<vector<int>>& g, const LongChain& h)
{
  // f 由所有链共用，每条链只写自己那一段，链底后面空一格，值是 0。
  vector<int> f(2 * h.n + 1), best(h.n + 1);
  for (int u : views::reverse(h.order))
  {
    // a[d] 是 u 往下恰好 d 步的点数。长儿子的数组正好从 a[1] 开始，
    // 不用搬动，只要把它的答案加一步。
    int* a = &f[h.pos[u]];
    int k = best[h.son[u]] + 1;
    // 换题改这里：u 自己的贡献。
    a[0] = 1;
    if (a[k] <= a[0]) k = 0;
    for (int v : g[u])
    {
      if (v == h.parent[u] || v == h.son[u]) continue;
      // 换题改这里：把其余孩子的数组并进来，b[d] 对应 a[d + 1]。
      int* b = &f[h.pos[v]];
      for (int d = 1; d <= h.len[v]; ++d)
      {
        a[d] += b[d - 1];
        if (a[d] > a[k] || (a[d] == a[k] && d < k)) k = d;
      }
    }
    // 换题改这里：此时 a 已完整，读答案。处理完父亲后它会被改掉。
    best[u] = k;
  }
  return best;
}
#endif
