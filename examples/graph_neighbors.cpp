// 读 n 和两列长度 n-1 的序列 b、c，分别为相邻数的最小值、最大值，两列同步打乱。
// 输出任意可行的原数组，无解输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 一笔画：每条边恰好走一次，求走法。
struct EulerPath
{
  // 依次经过的点和边。边号为负表示从输入的终点走向起点。
  vector<int> vertices, edges;
};
inline optional<EulerPath> euler_path(int n, const vector<array<int, 2>>& edges,
                                      bool directed = false, bool circuit = false,
                                      int start = 0)
{
  int m = ssize(edges);
  // start 为 0 时自动选点。空边集只经过起点，没点时两个表都空。
  if (!m) return EulerPath{vector<int>(n > 0, start ? start : 1), {}};
  // 第 i 条边正着走是弧 2*i，反着走是弧 2*i+1。
  // next 是同一起点的下一条弧。用 32 位存，省内存也更快。
  struct Arc
  {
    int32_t to, next;
  };
  vector<Arc> arc(2 * m + 2);
  // head[u] 是 u 的第一条还没试过的弧，0 表示没有。
  // deg：无向图是度数，有向图是出边数减入边数。
  vector<int> head(n + 1), deg(n + 1);
  auto add = [&](int i, int u, int v)
  {
    arc[i].to = v;
    arc[i].next = head[u];
    head[u] = i;
  };
  // 换题改这里：后加的弧先走，要字典序最小就改加弧的顺序。
  for (int i = 1; i <= m; ++i)
  {
    auto [u, v] = edges[i - 1];
    add(2 * i, u, v);
    if (!directed) add(2 * i + 1, v, u);
    ++deg[u];
    deg[v] += directed ? -1 : 1;
  }
  // 检查度数，选起点 s。odd 是 deg 为奇数的点的个数。
  int s = edges[0][0], odd = 0;
  for (int u = 1; u <= n; ++u)
  {
    if (directed && abs(deg[u]) > 1) return nullopt;
    if (deg[u] % 2 == 0) continue;
    ++odd;
    if (!directed || deg[u] == 1) s = u;
  }
  if (odd > (circuit ? 0 : 2)) return nullopt;
  // 开路的起点必须出度多 1（有向）或度数为奇数（无向）。
  if (start)
  {
    if (odd && (directed ? deg[start] != 1 : deg[start] % 2 == 0)) return nullopt;
    s = start;
  }
  // stk 存一路走来的弧。弧 0 是假的，当作走进起点的那条。
  arc[0].to = s;
  vector<int32_t> stk{0};
  vector<char> used(m + 1);
  EulerPath a;
  stk.reserve(m + 1);
  a.vertices.reserve(m + 1);
  a.edges.reserve(m);
  while (!stk.empty())
  {
    int i = stk.back(), u = arc[i].to, j = head[u];
    if (j)
    {
      // 试下一条弧，这条边没走过就走过去。
      head[u] = arc[j].next;
      if (used[j / 2]) continue;
      used[j / 2] = true;
      stk.push_back(j);
    }
    else
    {
      // 没路可走，退回一步，记下这个点和走进它的边。
      stk.pop_back();
      a.vertices.push_back(u);
      if (i) a.edges.push_back(i % 2 ? -(i / 2) : i / 2);
    }
  }
  // 有的边从起点走不到。
  if (ssize(a.edges) < m) return nullopt;
  // 退回时是从终点往起点记的，翻转过来。
  reverse(a.vertices.begin(), a.vertices.end());
  reverse(a.edges.begin(), a.edges.end());
  return a;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;
  if (n == 1)
  {
    cout << "0\n";
    return 0;
  }
  vector<array<int, 2>> edges(n - 1);
  for (auto& e : edges) cin >> e[0];
  for (auto& e : edges) cin >> e[1];
  map<int, int> ids;
  vector<int> values(1);
  auto compress = [&](int x)
  {
    auto [it, fresh] = ids.try_emplace(x, ssize(values));
    if (fresh) values.push_back(x);
    return it->second;
  };
  for (auto& [u, v] : edges)
  {
    if (u > v)
    {
      cout << "-1\n";
      return 0;
    }
    u = compress(u);
    v = compress(v);
  }
  auto path = euler_path(ssize(ids), edges);
  if (!path)
  {
    cout << "-1\n";
    return 0;
  }
  for (int u : path->vertices) cout << values[u] << ' ';
  cout << '\n';
}
