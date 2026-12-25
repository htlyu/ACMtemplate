#ifndef ACM_GRAPH_CHORDAL
#define ACM_GRAPH_CHORDAL
// 弦图：判断、完美消除序列、最少颜色数的染色。
struct ChordalGraph
{
  // ok 表示是不是弦图，colors 是用了几种颜色。
  // order[1] 到 order[n] 是完美消除序列，color[v] 是 v 的颜色。
  bool ok = true;
  int colors = 0;
  vector<int> order, color;

  ChordalGraph(int n, const vector<array<int, 2>>& edges) : order(n + 1), color(n + 1)
  {
    // 所有邻居挨着存：u 的邻居是 to[start[u]] 到 to[start[u+1]-1]。
    // 用 32 位存，省内存也更快。
    vector<int32_t> start(n + 2), to(2 * edges.size());
    for (auto [u, v] : edges) ++start[u], ++start[v];
    for (int u = 1; u <= n + 1; ++u) start[u] += start[u - 1];
    for (auto [u, v] : edges)
    {
      to[--start[u]] = v;
      to[--start[v]] = u;
    }

    // order 的前 i 个点还没选，按 cnt（已选的邻居数）从小到大排。
    // cnt 至少为 c 的点从 first[c] 开始。pos[v] 是 v 在 order 里的位置。
    // next[v] 是 order 里 v 后面离它最近的邻居。
    // mark[c] = v 表示颜色 c 已被 v 的邻居用掉。
    // 这几个数组用 32 位存，省内存也更快。
    vector<int32_t> pos(n + 1), cnt(n + 1), first(n + 2, 1), next(n + 1), mark(n + 2);
    iota(order.begin(), order.end(), 0);
    iota(pos.begin(), pos.end(), 0);
    for (int i = n; i; --i)
    {
      // 每次选 cnt 最大的点，也就是排在最后的 v。
      // 比 v 的 cnt 更大的点还没有，那一组先空着，从 i 开始。
      int v = order[i];
      first[cnt[v] + 1] = i;
      for (int j = start[v]; j < start[v + 1]; ++j)
      {
        int u = to[j];
        if (pos[u] > i) mark[color[u]] = v;
        if (pos[u] >= i || next[u] == v) continue;
        // u 和同组的最后一个点 x 交换，再把组的边界左移，cnt 就加了 1。
        ++cnt[u];
        int k = --first[cnt[u]], x = order[k];
        swap(order[pos[u]], order[k]);
        pos[x] = pos[u];
        pos[u] = k;
        next[u] = v;
      }
      // 涂没被已选邻居用过的最小颜色。
      color[v] = 1;
      while (mark[color[v]] == v) ++color[v];
      colors = max(colors, color[v]);
    }

    // 对每个 v，它后面的邻居都要和 next[v] 相邻，否则不是弦图。
    // mark 换个用处：mark[u] = w 表示 u 是 w 自己或 w 的邻居。
    ranges::fill(mark, 0);
    for (int w = 1; w <= n; ++w)
    {
      mark[w] = w;
      for (int j = start[w]; j < start[w + 1]; ++j) mark[to[j]] = w;
      for (int j = start[w]; j < start[w + 1]; ++j)
      {
        int v = to[j];
        if (pos[v] < pos[w] && mark[next[v]] != w) ok = false;
      }
    }
  }
};
#endif
