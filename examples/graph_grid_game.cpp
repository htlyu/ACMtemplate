// 读 n m 和由 .、# 组成的棋盘。先手放子，之后轮流走向相邻且没到过的空格。
// 无法行动者输。输出 WIN 和所有必胜放子坐标，否则输出 LOSE。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 二分图最大匹配：左右两侧配对，每个点最多用一次。
struct BipartiteMatching
{
  // size 是匹配对数，left 和 right 存对方的编号，0 表示没配上。
  int size = 0;
  vector<int> left, right;
  BipartiteMatching(int n, int m, const vector<array<int, 2>>& edges)
      : left(n + 1), right(m + 1)
  {
    // start 先数每个左点有几条边，rows 是有边的左点。
    vector<int> start(n + 2), rows;
    for (auto [u, v] : edges)
    {
      if (!start[u]) rows.push_back(u);
      ++start[u];
      // 先贪心：两端都空着就直接配上。
      if (!left[u] && !right[v]) left[u] = v, right[v] = u, ++size;
    }
    // 匹配数的上限。达到上限就不用再找。
    int bound = min<int>(m, rows.size());
    if (size == bound) return;
    // 把边按左点排好：u 能配的右点是 to[start[u]] 到 to[start[u+1]-1]。
    partial_sum(start.begin(), start.end(), start.begin());
    vector<int> to(edges.size()), d(n + 1), q;
    for (auto [u, v] : edges) to[--start[u]] = v;
    // 每轮先 BFS 分层，再沿层找一批能多配一对的路。
    while (size < bound)
    {
      // d[u] 是左点 u 的层号，用负数记：没配上的左点是 -1，
      // 往后 -2、-3，0 是没到过。q 是 BFS 的队列。
      // 没配上的右点满足 right[v]=0，所以 d[0] 表示走到了空右点。
      // 只重置有边的左点，点多边少时更快。
      q.clear();
      d[0] = 0;
      for (int u : rows)
      {
        d[u] = left[u] ? 0 : -1;
        if (!left[u]) q.push_back(u);
      }
      for (int j = 0; j < ssize(q) && !d[0]; ++j)
      {
        int u = q[j];
        for (int i = start[u]; i < start[u + 1]; ++i)
        {
          // w 是这个右点现在的搭档。
          int w = right[to[i]];
          if (!d[w]) d[w] = d[u] - 1, q.push_back(w);
        }
      }
      // 走不到空右点，已经是最大匹配。
      if (!d[0]) break;
      // 从每个空左点出发 DFS，q 改当栈用，栈里是路上的左点。
      // 左点进栈时，d 从层号换成下一条要试的边。
      // 它不再是负数，和任何层号都不相等，所以不会重复走。
      for (int s : rows)
        if (!left[s])
        {
          q.assign(1, s), d[s] = start[s];
          while (!q.empty())
          {
            int u = q.back(), i = d[u];
            ++d[u];
            // u 的边都试完了，退回上一个左点。
            if (i == start[u + 1]) q.pop_back();
            else
            {
              // w 是 v 的搭档，0 表示 v 还空着。
              // 栈里有几个左点，u 就在第几层。只往下一层走。
              int v = to[i], w = right[v];
              if (d[w] != -ssize(q) - 1) continue;
              if (w) q.push_back(w), d[w] = start[w];
              else
              {
                // 找到空右点，多配一对。从栈顶往回，
                // 每个左点改配新的 v，让出旧的给上一个左点。
                ++size;
                for (int x : q | views::reverse) right[v] = x, swap(left[x], v);
                q.clear();
              }
            }
          }
        }
    }
  }
};

// 最小点覆盖，以及每个最大匹配都会用到的点。
struct BipartiteCover
{
  int size;
  // left、right 标记选进覆盖的点。
  // required_left、required_right 标记每个最大匹配都会用到的点。
  vector<char> left, right, required_left, required_right;
  BipartiteCover(int n, int m, const vector<array<int, 2>>& e)
      : BipartiteCover(BipartiteMatching(n, m, e), e)
  {
  }
  // 已有同一张图的最大匹配时，不用再求一遍。
  BipartiteCover(const BipartiteMatching& f, const vector<array<int, 2>>& e)
      : right(f.right.size()), required_left(f.left.size()),
        required_right(f.right.size())
  {
    size = f.size;
    vector<int> next;
    // 处理一侧。side 是本侧在边里的下标，mate 是本侧各点的搭档，
    // rev 是对侧各点的搭档，req 是要填的标记。
    auto mark = [&](int side, auto& mate, auto& rev, auto& req)
    {
      vector<int> q;
      // 先假设配上的点都必须用，没配上的点放进队列作起点。
      for (int i = 1; i < ssize(mate); ++i)
        if (mate[i]) req[i] = 1;
        else q.push_back(i);
      if (q.empty()) return;
      // 把边按本侧端点串成链表：h 是第一条边，next 是下一条。
      vector<int> h(mate.size(), -1);
      next.resize(e.size());
      for (int i = 0; i < ssize(e); ++i) next[i] = exchange(h[e[i][side]], i);
      // 从 q[j] 走任意边到对侧，再走匹配边回到本侧的 v。
      // q[j] 可以抢走 v 的搭档，让 v 空出来，所以 v 不是必须用的。
      for (int j = 0; j < ssize(q); ++j)
        for (int i = h[q[j]]; i >= 0; i = next[i])
        {
          int v = rev[e[i][!side]];
          if (req[v]) req[v] = 0, q.push_back(v);
        }
    };
    mark(0, f.left, f.right, required_left);
    mark(1, f.right, f.left, required_right);
    // 每对搭档选一个：左点必须用就选左点，否则选右点。
    left = required_left;
    for (int v = 1; v < ssize(right); ++v) right[v] = f.right[v] && !left[f.right[v]];
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;
  vector<string> grid(n + 1);
  vector<vector<int>> id(n + 2, vector<int>(m + 2));
  int left = 0, right = 0;
  for (int i = 1; i <= n; ++i)
  {
    cin >> grid[i];
    for (int j = 1; j <= m; ++j)
      if (grid[i][j - 1] == '.') id[i][j] = ((i + j) & 1) ? ++left : ++right;
  }
  vector<array<int, 2>> edges;
  for (int i = 1; i <= n; ++i)
    for (int j = 1; j <= m; ++j)
      if (id[i][j] && ((i + j) & 1))
        for (int v : {id[i - 1][j], id[i + 1][j], id[i][j - 1], id[i][j + 1]})
          if (v) edges.push_back({id[i][j], v});
  BipartiteCover cover(left, right, edges);
  bool win = false;
  for (int i = 1; i <= n; ++i)
    for (int j = 1; j <= m; ++j)
    {
      int v = id[i][j];
      if (!v) continue;
      // 从某个最大匹配可不覆盖的点出发，先手可沿匹配边应对。
      if (((i + j) & 1) ? cover.required_left[v] : cover.required_right[v]) continue;
      if (!win) cout << "WIN\n";
      win = true;
      cout << i << ' ' << j << '\n';
    }
  if (!win) cout << "LOSE\n";
}
