#ifndef ACM_GRAPH_GLOBAL_MIN_CUT
#define ACM_GRAPH_GLOBAL_MIN_CUT
// 全局最小割：把无向图的点分成两边，使跨两边的边权和最小。
// 返回最小边权和，以及其中一边的点。
inline pair<int, vector<int>> global_min_cut(int n, const vector<array<int, 3>>& edges)
{
  // g 是邻接矩阵，重边相加，对角线上的数不会用到。
  // in[u] 是已经并进 u 的原点，这些点合起来叫一个团。
  vector g(n + 1, vector<int>(n + 1));
  vector<vector<int>> in(n + 1);
  vector<int> p, side;
  int best = inf;
  for (auto [u, v, c] : edges) g[u][v] += c, g[v][u] += c;
  for (int u = 1; u <= n; ++u) p.push_back(u), in[u] = {u};
  // p 是还没排队的团，r 是这一轮排好的团。每轮至少少一个团。
  while (p.size() > 1)
  {
    // w[v] 是 v 与所有已排好的团之间的边权和，每次挑 w 最大的。
    // k 是下一个要挑的团在 p 里的位置，top 是找它时见过的最大 w。
    vector<int> w(n + 1), r;
    int k = 0;
    while (!p.empty())
    {
      // deg 是 t 连向其余所有团的边权和，也就是把 t 单独割开的代价。
      int t = p[k], top = -1, deg = w[t];
      p[k] = p.back();
      p.pop_back();
      // 把 t 的边加进 w，顺便找出下一个 k。
      for (int i = 0; i < ssize(p); ++i)
      {
        int v = p[i];
        w[v] += g[t][v];
        deg += g[t][v];
        if (w[v] > top) top = w[v], k = i;
      }
      if (deg < best) best = deg, side = in[t];
      if (r.empty() || w[t] < best)
      {
        r.push_back(t);
        continue;
      }
      // 分开 t 和前一个团 s 的代价不小于 best，把 t 并进 s。
      int s = r.back();
      for (auto a : {&r, &p})
        for (int v : *a) g[v][s] = g[s][v] += g[t][v];
      in[s].insert(in[s].end(), in[t].begin(), in[t].end());
    }
    p = r;
  }
  return {best, side};
}
#endif
