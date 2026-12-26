// 读 n m q、m 条无向非负边和 q 次独立修改 (边号,新权)。输出 1 到 n 的距离。
// 新权 -1 表示临时删边，不可达输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
const int inf = 4e18;

// 基数堆：弹出的距离不会变小时才能用。距离相同则后进先出。
struct RadixHeap
{
  // 0 号桶放距离等于 last 的点。其余 240 个桶对应十六进制的
  // 16 个位置，每个位置 15 种数字（1 到 15）。
  // 点号用 32 位存，省内存。
  vector<int32_t> b[241];
  // d[v] 是 v 当前的距离，in[v] 表示 v 还在堆里。
  vector<int>& d;
  vector<char> in;
  // last 是当前的最小距离，之后放进来的都不能比它小。
  int last = 0;

  explicit RadixHeap(vector<int>& d) : d(d), in(d.size()) {}
  void push(int v, int x)
  {
    in[v] = 1;
    d[v] = x;
    // 把 x 和 last 写成十六进制，j 是最高的不同位（个位为 0），
    // digit 是 x 在这一位的数字。x 更大，所以 digit 不会是 0。
    int j = ((int)bit_width((u64)(last ^ x)) - 1) / 4;
    int digit = x >> (4 * j) & 15;
    b[x == last ? 0 : 15 * j + digit].push_back(v);
  }
  int pop()
  {
    for (int i = 1;;)
    {
      // 0 号桶里都是最近的点，从末尾取。in 为 0 的是旧记录。
      while (!b[0].empty())
      {
        int v = b[0].back();
        b[0].pop_back();
        if (!in[v]) continue;
        in[v] = 0;
        return v;
      }
      // 0 号桶空了，找下一个非空桶。全空就复位，返回 0。
      while (i < 241 && b[i].empty()) ++i;
      if (i == 241) return last = 0;
      // 倒着扫，每个点只留最后放入的一份，旧的改成 0。同时求最小值。
      last = LLONG_MAX;
      for (auto& v : b[i] | views::reverse)
      {
        if (in[v]) last = min(last, d[v]);
        else v = 0;
        // v 刚改成 0 时，这句只是清 in[0]，没有影响。
        in[v] = 0;
      }
      // last 变了，按原来的先后重新分桶，都会落到编号更小的桶。
      for (int v : b[i])
        if (v) push(v, d[v]);
      b[i].clear();
      // 桶占的内存太大就还回去。
      if (b[i].capacity() > d.size() / 241) b[i] = vector<int32_t>();
    }
  }
};

// 无向图，边权不为负。预处理后，每次询问只改一条边，互不影响。
struct ReplacementPaths
{
  // without[i]：不走边 i 的最短路。
  // through[i]：必须走边 i 的最短路，不算边 i 自己的长度。
  vector<int> without, through;

  ReplacementPaths(int n, const vector<array<int, 3>>& edges, int s, int t)
  {
    // 所有出边连续放进一个数组，跑得比每点一个 vector 快。
    // u 的边在 g 里占下标 start[u] 到 start[u + 1] - 1。
    vector<int> start(n + 2);
    // 编号用 32 位存，省内存也更快。
    struct Arc
    {
      int w;
      int32_t v, id;
    };
    vector<Arc> g(edges.size() * 2);
    for (auto [u, v, w] : edges) ++start[u], ++start[v];
    partial_sum(start.begin(), start.end(), start.begin());
    for (int i = ssize(edges); i; --i)
    {
      auto [u, v, w] = edges[i - 1];
      g[--start[u]] = {w, (int32_t)v, (int32_t)i};
      g[--start[v]] = {w, (int32_t)u, (int32_t)i};
    }
    // 从 s 出发的最短路连成一棵树。parent 存父亲，edge 存连向父亲的边，
    // order 是各点确定最短路的先后，父亲总排在孩子前面。
    vector<int> parent(n + 1), edge(n + 1), order;
    // 返回 from 到每个点的最短路。只有从 s 出发时才记录树。
    auto run = [&](int from)
    {
      vector<int> dist(n + 1, inf);
      RadixHeap q(dist);
      q.push(from, 0);
      while (int u = q.pop())
      {
        if (from == s) order.push_back(u);
        for (int i = start[u]; i < start[u + 1]; ++i)
        {
          auto [w, v, id] = g[i];
          if (dist[u] + w >= dist[v]) continue;
          q.push(v, dist[u] + w);
          if (from == s) parent[v] = u, edge[v] = id;
        }
      }
      return dist;
    };
    // ds 是到 s 的距离，dt 是到 t 的距离。
    auto ds = run(s), dt = s == t ? ds : run(t);
    int m = edges.size();
    without.assign(m + 1, ds[t]);
    through.assign(m + 1, inf);
    // 树上从 t 走回 s，经过的点就是主路上的点。
    vector<char> on_path(n + 1);
    for (int v = t; v; v = parent[v]) on_path[v] = 1;
    // path 是主路的边，从 s 排到 t。seg[v] 是段号：
    // 主路上第几个点，s 是 0。不在主路上的点，沿用父亲的段号。
    vector<int> path, seg(n + 1);
    for (int v : order)
    {
      if (on_path[v] && v != s) path.push_back(edge[v]);
      seg[v] = on_path[v] ? ssize(path) : seg[parent[v]];
    }

    // 边两端段号是 l 和 r，它能替代主路上第 l 到 r-1 条边（从 0 数）。
    // 按 r-l 的最高二进制位分组。第 j 组串成链表：head[j] 是第一条边，
    // next[id] 是 id 后面那条，0 表示没有了。比每组一个 vector 快。
    int k = path.size(), h = bit_width((u64)k);
    vector<int> head(h), next(m + 1);
    for (int id = 1; id <= m; ++id)
    {
      auto [u, v, w] = edges[id - 1];
      through[id] = min({inf, ds[u] + dt[v], ds[v] + dt[u]});
      auto [l, r] = minmax({seg[u], seg[v]});
      if (l == r || path[l] == id) continue;
      int j = bit_width((u64)(r - l)) - 1;
      next[id] = head[j];
      head[j] = id;
    }
    // 长度从大到小。tag[i] 管从 i 开始的 b 条主路边。
    // 同组的 l 到 r-1 用两个长为 b 的段就能盖住，
    // 两段可以重叠，因为只求最小值。
    vector<int> tag(k, inf);
    // 比最长替代区间更大的层没有标记，不用逐点下传。
    while (h && !head[h - 1]) --h;
    for (int j = h - 1; j >= 0; --j)
    {
      int b = 1LL << j;
      for (int id = head[j]; id; id = next[id])
      {
        auto [u, v, w] = edges[id - 1];
        auto [l, r] = minmax({seg[u], seg[v]});
        for (int i : {l, r - b}) tag[i] = min(tag[i], through[id] + w);
      }
      // 把长 b 的段拆成两半。左半还是 tag[i]，右半要更新过去。
      // 从后往前做，才不会读到这一层刚改过的值。
      if (j)
        for (int i = k - b; i >= 0; --i) tag[i + b / 2] = min(tag[i + b / 2], tag[i]);
    }
    // 段长已经是 1，tag[i] 就是删掉主路第 i 条边的答案。
    for (int i = 0; i < k; ++i) without[path[i]] = tag[i];
  }
  // 边 id 改成长 w 后的最短路。不写 w 表示删掉这条边。
  int query(int id, int w = inf) const { return min(without[id], through[id] + w); }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m, q;
  cin >> n >> m >> q;
  vector<array<int, 3>> edges(m);
  for (auto& [u, v, w] : edges) cin >> u >> v >> w;
  ReplacementPaths paths(n, edges, 1, n);
  while (q--)
  {
    int id, w;
    cin >> id >> w;
    int d = paths.query(id, w == -1 ? inf : w);
    cout << (d == inf ? -1 : d) << '\n';
  }
}
