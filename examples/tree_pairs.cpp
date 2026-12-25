// 多组输入，每组读 n,k 和 n-1 条带权树边，遇 0 0 结束。
// 每组输出路径权值和不超过 k 的无序异点对数量。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 一条出边：终点、边权、原边编号（不需要就不填）。
struct WeightedArc
{
  int to, weight, id = 0;
};
// g[u] 存从 u 出发的所有边。
using WeightedGraph = vector<vector<WeightedArc>>;

// 点分治：数树上有多少对点，路径权值和不超过 limit。
inline int centroid_pairs(const WeightedGraph& g, int limit)
{
  int n = ssize(g) - 1, ans = 0;
  if (n < 2) return 0;
  // fa 是本轮的父亲，siz 是子树大小，vis 标记已经删掉的重心。
  vector<int> fa(n + 1), siz(n + 1), vis(n + 1);
  // 一个分支里，q 是 BFS 序，d[i] 是 q[i] 到重心的距离。
  // all 收集所有分支的距离。
  vector<int> q, d, all;
  // todo 存每个待处理连通块的重心。第一块任选点 1。
  vector<int> todo{1};
  // 换题改这里：给一组到重心的距离，数出和不超过 limit 的对数。
  auto calc = [&](vector<int>& a)
  {
    ranges::sort(a);
    int res = 0, l = 0, r = ssize(a) - 1;
    while (l < r)
    {
      if (a[l] + a[r] <= limit)
      {
        // l 和 l+1 到 r 的每一个都能配对。
        res += r - l;
        ++l;
      }
      else --r;
    }
    return res;
  };
  while (!todo.empty())
  {
    int c = todo.back();
    todo.pop_back();
    // 删掉重心 c，剩下的每个分支互不相连。
    vis[c] = 1;
    // c 自己也算一个点，距离是 0。
    all.assign(1, 0);
    for (auto [s, len, id] : g[c])
      if (!vis[s])
      {
        // 从邻居 s 开始 BFS，走遍这个分支。
        q.assign(1, s);
        d.assign(1, len);
        fa[s] = c;
        for (int i = 0; i < ssize(q); ++i)
        {
          int u = q[i];
          siz[u] = 1;
          for (auto [v, w, k] : g[u])
            if (v != fa[u] && !vis[v])
            {
              fa[v] = u;
              q.push_back(v);
              d.push_back(d[i] + w);
            }
        }
        // 倒着走就是先孩子后父亲，累加子树大小。
        // 第一个占到一半的点就是这个分支的重心，留到以后处理。
        int i = ssize(q) - 1;
        while (siz[q[i]] * 2 < ssize(q))
        {
          siz[fa[q[i]]] += siz[q[i]];
          --i;
        }
        todo.push_back(q[i]);
        all.insert(all.end(), d.begin(), d.end());
        // 两端在同一分支的，路径不经过 c，先扣掉。
        ans -= calc(d);
      }
    // 所有点对一起算，合起来就只剩真正经过 c 的路径。
    ans += calc(all);
  }
  return ans;
}

// 把边表 {u,v,w} 转成邻接表。无向边拆成两条弧，编号相同。
inline WeightedGraph weighted_graph(int n, const vector<array<int, 3>>& edges,
                                    bool undirected = false)
{
  WeightedGraph g(n + 1);
  // 先数每个点有几条出边，一次开够空间，免得边加边扩容。
  vector<int> deg(n + 1);
  for (auto [u, v, w] : edges)
  {
    ++deg[u];
    if (undirected) ++deg[v];
  }
  for (int u = 1; u <= n; ++u) g[u].reserve(deg[u]);
  // 按输入顺序加边，编号从 1 开始。
  int id = 0;
  for (auto [u, v, w] : edges)
  {
    g[u].emplace_back(v, w, ++id);
    if (undirected) g[v].emplace_back(u, w, id);
  }
  return g;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, k;
  while (cin >> n >> k && n)
  {
    vector<array<int, 3>> edges(n - 1);
    for (auto& [u, v, w] : edges) cin >> u >> v >> w;
    cout << centroid_pairs(weighted_graph(n, edges, true), k) << '\n';
  }
}
