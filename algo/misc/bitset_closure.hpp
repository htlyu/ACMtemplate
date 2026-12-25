#ifndef ACM_MISC_BITSET_CLOSURE
#define ACM_MISC_BITSET_CLOSURE
// 传递闭包：对每个点 i，求从 i 出发能走到哪些点。
// 下面的分量指强连通分量，即互相能到的一组点。
template <size_t N> vector<bitset<N + 1>> bitset_closure(const vector<vector<int>>& g)
{
  // t 是栈里的点数，id 是下一个分量的编号，从 n 往小发。
  int n = max<int>(0, ssize(g) - 1), t = 0, id = n;
  // a[u] 在分量算完前记 u 直接连到哪些分量，算完后记能到哪些点。
  // last 是上次处理的那批分量号，r 是从它们出发能到的点。
  vector<bitset<N + 1>> a(n + 1);
  bitset<N + 1> last, r;
  // p[u] 是搜索时的父亲，e[u] 是 u 下一条要看的边，st 是栈。
  // low[u]：0 没访问，正数是能回到的最前栈位置，负数是负分量号。
  // top[j] 是分量 j 的代表点。第 j 到 to[j] 号的分量，分量 j 全都能到。
  vector<int> p(n + 1), e(n + 1), st(n + 1), low(n + 1), top(n + 1), to(n + 1);
  for (int i = 1; i <= n; ++i)
    // 不用递归：u 是当前点，往下走时记父亲，走完退回 p[u]。
    for (int u = low[i] ? 0 : i; u;)
    {
      if (!low[u]) low[u] = ++t, st[t] = u;
      if (e[u] < ssize(g[u]))
      {
        int v = g[u][e[u]++];
        if (low[v] < 0) a[u].set(-low[v]);
        else if (low[v] > 0) low[u] = min(low[u], low[v]);
        else p[v] = u, u = v;
        continue;
      }
      // u 的边看完了，把它记成 v，u 退回父亲。
      int v = u, k = low[v];
      u = p[v];
      // v 能回到更前面的点，说明分量还没走完，把信息交给父亲。
      if (st[k] != v) a[u] |= a[v], low[u] = min(low[u], k);
      else
      {
        // 直接连到的分量和上次一样就沿用 r，否则重新合并。
        if (last != a[v])
        {
          last = a[v];
          r.reset();
          // 从小号并起，已在 r 里的不再并。跳过 j 能到的连续编号。
          // 没有出边的点只能到自己，记一位就够，不必合并整行。
          for (int j = last._Find_first(); j <= n; j = last._Find_next(to[j]))
            if (int x = top[j]; r[x]) continue;
            else if (g[x].empty()) r.set(x);
            else r |= a[x];
        }
        // 能到下一号分量，就也能到它后面那一段，直接沿用它的终点。
        to[id] = id < n && r[top[id + 1]] ? to[id + 1] : id;
        a[v] = r;
        // 栈中位置 k 到 t 是同一分量，互相能到，共用一份结果。
        for (int j = k; j <= t; ++j) a[v].set(st[j]);
        for (; t >= k; --t) a[st[t]] = a[v], low[st[t]] = -id;
        if (u) a[u].set(id);
        top[id--] = v;
      }
    }
  return a;
}
#endif
