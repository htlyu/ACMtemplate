#ifndef ACM_GRAPH_GENERAL_MATCHING
#define ACM_GRAPH_GENERAL_MATCHING
// 一般图最大匹配：任意两点都可能有边，每个点最多配一次。
struct GeneralMatching
{
  // size 是匹配对数，mate[v] 是 v 的搭档，0 表示没配上。
  // spare[v] 为 1：存在一种最大匹配不用 v。
  int size = 0;
  vector<int> mate;
  vector<char> spare;

  GeneralMatching(int n, const vector<array<int, 2>>& edges) : mate(n + 1), spare(n + 1)
  {
    vector<int> start(n + 2);
    for (auto [u, v] : edges)
    {
      ++start[u];
      ++start[v];
      // 先贪心：两端都空着就直接配上。
      if (u != v && !mate[u] && !mate[v]) mate[u] = v, mate[v] = u, ++size;
    }
    // 贪心就配满时，任何最大匹配都要用到所有点。
    if (2 * size == n) return;
    // u 的邻居连续放在 to[start[u]] 到 to[start[u+1]-1]。
    partial_sum(start.begin(), start.end(), start.begin());
    // 搜索时把点分两种：白点能让出自己的搭档，黑点暂时不能。
    // root[v] 是 v 所在的树的根，0 表示还没到过。
    // fa 是并查集，find(v) 是从 v 往根走的第一个黑点，含 v 自己，
    // 0 表示一路上没有黑点。
    // seen 是找会合处用的标记，q 是 BFS 队列。
    // 点号用 32 位存，省内存也更快。
    vector<int32_t> to(2 * edges.size()), root(n + 1), fa(n + 1), seen(n + 1), q;
    // from[v]={x,y}：白点 v 若要让出搭档，就改让 x 和 y 配对。
    // st 是栈，存还没换完的搭档。
    vector<pair<int32_t, int32_t>> from(n + 1), st;
    for (auto [u, v] : edges) to[--start[u]] = v, to[--start[v]] = u;
    auto find = [&](int v)
    {
      while (fa[v] != v) fa[v] = fa[fa[v]], v = fa[v];
      return v;
    };
    // 从黑点 v 往根走，跳到下一个黑点。
    auto up = [&](int v) { return find(from[mate[v]].first); };

    // 每轮从所有没配上的点一起 BFS，直到一对也加不了。
    int old, stamp = 0;
    do
    {
      old = size;
      q.clear();
      for (int v = 1; v <= n; ++v)
      {
        fa[v] = root[v] = 0;
        spare[v] = !mate[v];
        if (!mate[v]) root[v] = v, q.push_back(v);
      }
      // 队列里都是白点，也就是 spare 为 1 的点。
      // 根已经配上的树本轮作废，用 mate[根] 就能判断。
      for (int j = 0; j < ssize(q); ++j)
      {
        int x = q[j], r = root[x];
        for (int i = start[x]; i < start[x + 1] && !mate[r]; ++i)
        {
          int y = to[i], z = mate[y];
          if (!root[y])
          {
            // y 没到过：y 当黑点，它的搭档 z 当白点，接到 x 下面。
            root[y] = root[z] = r;
            fa[y] = fa[z] = y;
            from[z] = {x, y};
            spare[z] = 1;
            q.push_back(z);
          }
          else if (!spare[y] || mate[root[y]]) continue;
          else if (root[y] != r)
          {
            // 两棵树的白点相连，x 和 y 配对，两条路各自换搭档。
            // 栈里的 {v,w} 表示让 v 改配 w。
            ++size;
            st = {{x, y}, {y, x}};
            while (!st.empty())
            {
              auto [v, w] = st.back();
              st.pop_back();
              int t = mate[v];
              mate[v] = w;
              // 旧搭档 t 还指着 v，才要接着给别的点换。
              if (mate[t] != v) continue;
              auto [p, o] = from[v];
              st.push_back({p, o});
              st.push_back({o, p});
            }
          }
          else
          {
            // 同一棵树的白点相连，成了奇环。
            // a、c 是两边往根走的第一个黑点，相同就没有新的黑点可变。
            int a = find(x), c = find(y);
            if (a == c) continue;
            // 两边轮流往上跳，先碰到标记的 p 就是会合处，o 是另一边。
            int p = a, o = c;
            ++stamp;
            while (seen[p] != stamp)
            {
              seen[p] = stamp;
              p = up(p);
              if (o) swap(p, o);
            }
            // 环上的黑点也能当白点用：改走 x 和 y 这条边绕过来。
            for (int v : {a, c})
              for (; v != p; v = up(v))
              {
                from[v] = {x, y};
                spare[v] = 1;
                fa[v] = p;
                q.push_back(v);
              }
          }
        }
      }
    } while (size > old);
  }
};
#endif
