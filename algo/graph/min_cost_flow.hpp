#ifndef ACM_GRAPH_INTEGER_COST_FLOW
#define ACM_GRAPH_INTEGER_COST_FLOW
// 最小费用流：先让流量最大，再让总费用最小。Cost 是单价的类型。
template <class Cost = int> struct MinCostFlow
{
  // to 是终点，cap 是残量，即这条弧还能再流多少。
  struct Arc
  {
    int to, cap;
  };
  int n;
  // 便宜不超过 eps 就不算更优。整数用 0，小数要留出舍入误差。
  Cost eps;
  // cost[id] 是第 id 条边的单价，正弧和反向弧共用。0 号不用。
  vector<Cost> cost{0};
  // g[u] 存 u 出发的弧号。边 id 的正弧是 2*id，反向弧是 2*id+1。
  vector<vector<int>> g;
  vector<Arc> arc{{}, {}};
  explicit MinCostFlow(int n, Cost eps = is_floating_point_v<Cost> ? 1e-9 : 0)
      : n(n), eps(eps), g(n + 1)
  {
  }
  int add_edge(int u, int v, int c, Cost w)
  {
    int i = ssize(arc);
    g[u].push_back(i);
    g[v].push_back(i + 1);
    cost.push_back(w);
    arc.push_back({v, c});
    arc.push_back({u, 0});
    return i / 2;
  }
  // 反向弧的残量就是已经流过的量。
  int flow(int id) const { return arc[2 * id + 1].cap; }
  // 弧 i 的单价。走反向弧是退流，要取相反数。
  Cost price(int i) const { return i & 1 ? -cost[i / 2] : cost[i / 2]; }
  optional<pair<int, Cost>> send(int s, int t, int limit = inf)
  {
    // total、spent 是本次流量和费用，last 是上一轮最短路的单价。
    int total = 0;
    // 正负批次抵消前，整数费用可能超出 long long。
    using Sum = conditional_t<is_floating_point_v<Cost>, Cost, i128>;
    Sum spent = 0;
    Cost last = 0;
    if (s == t) return pair{total, Cost(0)};
    // d[v] 是 s 到 v 的最低单价，p[v] 是走进 v 的弧，0 表示走不到。
    vector<Cost> d(n + 1);
    vector<int> p(n + 1);
    queue<int> q;
    while (total < limit)
    {
      fill(p.begin(), p.end(), 0);
      d[s] = 0;
      p[s] = -1;
      q.push(s);
      // 按轮求最短路，p 为负表示点在队中。
      // 没有负环时 n 轮内必停，还没停就返回空。
      for (int r = n; !q.empty(); --r)
      {
        if (!r) return nullopt;
        for (int k = ssize(q); k; --k)
        {
          int u = q.front();
          q.pop();
          p[u] = -p[u];
          for (int i : g[u])
          {
            auto [v, cap] = arc[i];
            if (!cap) continue;
            Cost z = d[u] + price(i);
            if (p[v] && d[v] - z <= eps) continue;
            // 自环还能让自己更便宜，说明它就是负环。
            if (u == v) return nullopt;
            d[v] = z;
            if (p[v] >= 0) q.push(v);
            p[v] = -i;
          }
        }
      }
      // 换题改这里：只要费用最小，不要求流量最大时，
      // 条件改成 !p[t] || d[t] >= 0，再送也不省钱就停。
      if (!p[t]) break;
      // 先沿 p 送一条路。单价与上一轮相同时，再搜其他同价的路。
      // 搜索时 p 为负表示点在当前路上，0 表示是死路。
      // cur[u] 是 u 正在试第几条弧。
      bool same = max(last - d[t], d[t] - last) <= eps;
      vector<int> cur;
      int u = t;
      while (u)
      {
        if (u == t)
        {
          // 到了 t：x 取沿路最小的残量，整条路送 x。
          int x = limit - total;
          Cost unit = 0;
          for (int v = t; v != s; v = arc[p[v] ^ 1].to)
          {
            p[v] = abs(p[v]);
            x = min(x, arc[p[v]].cap);
            // 有容差时，同一批路的单价未必相等，沿实际弧计费。
            if (eps) unit += price(p[v]);
          }
          for (int v = t; v != s; v = arc[p[v] ^ 1].to)
            arc[p[v]].cap -= x, arc[p[v] ^ 1].cap += x;
          spent += Sum(x) * (eps ? unit : d[t]);
          total += x;
          if (total == limit || !same) break;
          cur.resize(n + 1);
          u = s;
          p[s] = -1;
        }
        else if (cur[u] == ssize(g[u]))
        {
          // u 的弧都试完，退回上一个点。
          // s 的标记是 -1，会退到 0 号弧的终点 0，搜索结束。
          int i = -p[u];
          p[u] = 0;
          u = arc[i ^ 1].to;
        }
        else
        {
          // 最短路已求完，不会有更便宜的弧，只需判断贵不超过 eps。
          int i = g[u][cur[u]], v = arc[i].to;
          if (p[v] > 0 && arc[i].cap && d[u] + price(i) - d[v] <= eps) p[v] = -i, u = v;
          else ++cur[u];
        }
      }
      last = d[t];
    }
    return pair{total, Cost(spent)};
  }
};
#endif

#ifndef ACM_GRAPH_MIN_COST_FLOW
#define ACM_GRAPH_MIN_COST_FLOW
// 单价是小数的最小费用流，用法和整数版一样。
// 第二个参数 eps 是比较误差，默认 1e-9。
using RealCostFlow = MinCostFlow<long double>;
#endif
