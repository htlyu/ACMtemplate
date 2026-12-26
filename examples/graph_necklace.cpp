// CF1361C。读 n 对 20 位非负整数，每对已有连线，再两两配对成环。
// 最大化所有新连线两端相同的低位数 k。输出 k 及依次经过的 2n 个珍珠编号。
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
  vector<array<int, 2>> pairs(n);
  for (auto& [u, v] : pairs) cin >> u >> v;
  auto check = [&](int k)
  {
    vector<int> id(1LL << k);
    int count = 0, mask = (1LL << k) - 1;
    auto edges = pairs;
    for (auto& edge : edges)
      for (int& x : edge)
      {
        int& label = id[x & mask];
        if (!label) label = ++count;
        x = label;
      }
    return euler_path(count, edges, false, true);
  };
  int l = 0, r = 20;
  while (l < r)
  {
    int mid = (l + r + 1) / 2;
    if (check(mid)) l = mid;
    else r = mid - 1;
  }
  cout << l << '\n';
  auto trail = check(l);
  for (int id : trail->edges)
  {
    int a = abs(id) * 2 - 1, b = a + 1;
    if (id < 0) swap(a, b);
    cout << a << ' ' << b << ' ';
  }
  cout << '\n';
}
