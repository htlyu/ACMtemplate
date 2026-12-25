#ifndef ACM_GRAPH_WEIGHTED_GENERAL_MATCHING
#define ACM_GRAPH_WEIGHTED_GENERAL_MATCHING
// 一般图最大权匹配：选一些没有公共点的边，让边权和最大。
struct WeightedGeneralMatching
{
  // weight 是最大边权和，mate[v] 是 v 的搭档，0 表示没配上。
  int weight = 0;
  vector<int> mate;

  WeightedGeneralMatching(int n, const vector<array<int, 3>>& edges) : mate(n + 1)
  {
    // 奇环缩成的团叫花，花里可以有花。编号 1 到 n 是原来的点，
    // 再往后是花。同时存在的花不超过 n/2 朵，编号可以重复用。
    // Arc 记一条原边 {自己这头的点, 外面那头的点}。
    using Arc = array<int, 2>;
    int m = n + n / 2;
    // top[x] 是包住 x 的最外层花，没被包住就是 x 自己，0 表示编号空闲。
    // kind[x]：1 是白点，-1 是黑点，0 是还没搜到或在花里面。
    // label 是点和花的顶标，开始时每个点取自己最大的边权。
    // gap[x]、best[x] 是 x 到其他白点最小的差距和对应的边。
    vector<int> top(m + 1), kind(m + 1), label(m + 1), gap(m + 1);
    // match[x] 是 x 的匹配边，up[x] 是搜索时通向父亲的边。
    // x 在花里时，up[x] 改存环上通向下一个孩子的边。
    vector<Arc> match(m + 1), up(m + 1), best(m + 1);
    // child[b] 按环的顺序存花 b 的孩子。
    // near[x][v] 是 x 里面到点 v 差距最小的点，x 没拆就不会变。
    // 它有 1.5 * n * n 个数，用 32 位存省内存。
    vector<vector<int>> child(m + 1);
    vector near(m + 1, vector<int32_t>(n + 1));
    // 0 号当成虚拟的点：顶标和到它的边权都是 0，永远空着。
    // 走到它就是有个白点的顶标降到了 0，让这个点改成不配。
    vector w(n + 1, vector<int>(n + 1));
    for (auto [u, v, c] : edges)
    {
      w[u][v] = w[v][u] = max(w[u][v], c);
      label[u] = max(label[u], c);
      label[v] = max(label[v], c);
    }
    for (int v = 1; v <= n; ++v)
    {
      top[v] = v;
      match[v] = {v, 0};
      ranges::fill(near[v], v);
    }

    auto rev = [](Arc e) { return Arc{e[1], e[0]}; };
    // 差距为 0 的边才能用。
    auto slack = [&](int u, int v) { return label[u] + label[v] - 2 * w[u][v]; };
    // 把 x 和它里面所有东西的最外层改成 r，搜索信息清空。
    auto paint = [&](auto&& self, int x, int r) -> void
    {
      top[x] = r;
      kind[x] = 0;
      gap[x] = inf;
      for (int y : child[x]) self(self, y, r);
    };
    // 用 x 与外面每个点之间的边，更新两头的 gap。
    auto scan = [&](int x)
    {
      for (int v = 0; v <= n; ++v)
      {
        int y = top[v];
        // 两头都不是白点的边现在用不上，跳过。
        if (y == x || (kind[x] != 1 && kind[y] != 1)) continue;
        int u = near[x][v], s = slack(u, v);
        if (s < gap[y] && kind[x] == 1) gap[y] = s, best[y] = {v, u};
        if (s < gap[x] && kind[y] == 1) gap[x] = s, best[x] = {u, v};
      }
    };
    auto white = [&](int x)
    {
      kind[x] = 1;
      up[x] = match[x];
      scan(x);
    };
    // 拆开花 b：连着外面匹配边的孩子转到最前，其余沿环两两配对。
    auto open = [&](int b)
    {
      auto c = exchange(child[b], {});
      top[b] = kind[b] = 0;
      gap[b] = inf;
      for (int x : c) paint(paint, x, x);
      ranges::rotate(c, ranges::find(c, top[match[b][0]]));
      match[c[0]] = match[b];
      for (int i = 1; i < ssize(c); i += 2)
      {
        match[c[i]] = up[c[i]];
        match[c[i + 1]] = rev(up[c[i]]);
      }
      return c;
    };

    // 每次从一个没配上的点 r 开始搜，走到另一个空着的点为止，0 号也算。
    for (int r = 1; r <= n; ++r)
    {
      if (match[top[r]][1]) continue;
      ranges::fill(kind, 0);
      ranges::fill(gap, inf);
      white(top[r]);
      while (true)
      {
        // 顶标最多还能动 d，到时 x 处会出现能用的边，或 x 是要拆的花。
        int d = inf, x = 0;
        for (int y = 0; y <= m; ++y)
        {
          // 两头都是白点时，顶标减 1，差距少 2，所以除以 2。
          int t = inf;
          if (kind[y] >= 0) t = gap[y] >> kind[y];
          else if (y > n) t = label[y];
          if (t < d) d = t, x = y;
        }
        // 白点顶标减 d，黑点加 d，花正好相反。
        for (int y = 0; d && y <= m; ++y)
        {
          label[y] += y > n ? kind[y] * d : -kind[top[y]] * d;
          gap[y] -= (kind[y] + 1) * d;
        }
        Arc e = best[x];
        if (!kind[x] && !match[x][1])
        {
          // 走到空着的 x：这条路上的边选与不选全部对调。
          if (x) match[x] = e;
          for (int y = top[e[1]]; y; y = top[up[y][1]])
          {
            match[y] = kind[y] > 0 ? rev(e) : up[y];
            e = up[y];
          }
          break;
        }
        if (!kind[x])
        {
          // 搜到新的 x：它当黑点，它的搭档当白点。
          kind[x] = -1;
          up[x] = e;
          white(top[match[x][1]]);
        }
        else if (kind[x] < 0)
        {
          // 黑花顶标为 0，拆开。树从第 k 个孩子进来，从第 0 个出去。
          // 选中间孩子为偶数个的方向，黑白交替接回树上。
          Arc in = up[x];
          auto c = open(x);
          int k = ranges::find(c, top[in[0]]) - c.begin();
          int s = k % 2 ? -1 : 1;
          for (int j = k % 2 ? ssize(c) : 0; j != k; j += 2 * s)
          {
            int a = c[j % ssize(c)], b = c[j + s];
            kind[a] = -1;
            if (s < 0) up[a] = rev(up[b]);
            white(b);
          }
          kind[c[k]] = -1;
          up[c[k]] = in;
          for (int y : c)
            if (!kind[y]) scan(y);
        }
        else
        {
          // 两个白点相连。p、q 是两头各自走到树根的路。
          vector<int> p, q;
          for (int y = x; y; y = top[up[y][1]]) p.push_back(y);
          for (int y = top[e[1]]; y; y = top[up[y][1]]) q.push_back(y);
          // 去掉两条路的公共部分，剩下的奇环缩成花 b。
          while (min(p.size(), q.size()) > 1 && p.end()[-2] == q.end()[-2])
          {
            p.pop_back();
            q.pop_back();
          }
          int b = n + 1;
          while (top[b]) ++b;
          match[b] = match[q.back()];
          // 环的顺序：会合处，沿 q 往下，过边 e，再沿 p 往上。
          e = rev(e);
          for (int y : q) swap(up[y], e), e = rev(e);
          ranges::reverse(q);
          q.insert(q.end(), p.begin(), p.end() - 1);
          near[b] = near[q[0]];
          for (int y : q)
            for (int v = 0; v <= n; ++v)
              if (slack(near[y][v], v) < slack(near[b][v], v)) near[b][v] = near[y][v];
          child[b] = q;
          paint(paint, b, b);
          white(b);
        }
      }
    }
    // 从外到里拆开所有花，得到每个点的搭档。
    for (int v = 1; v <= n; ++v)
    {
      while (top[v] > n) open(top[v]);
      mate[v] = match[v][1];
      if (mate[v] < v) weight += w[v][mate[v]];
    }
  }
};
#endif
