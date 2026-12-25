// 输入 n,m,q,t、m 条无向边和 q 次 l r。输出仅取编号 [l,r] 的边时的连通块数。
// 若 t>0，两端点先按 (原值+上次答案)%m+1 解码，初始答案为 0。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
const int inf = 4e18;

// 依次加边。一旦成环，就删掉环上最早加入的那条边。
struct RecentForest
{
  // 每条实链用一棵伸展树存，中序就是链上点的顺序。
  // 块指伸展树里一个点的整棵子树，对应链上连续的一段。
  struct Node
  {
    // c 是左右孩子。p 为正是伸展树里的父亲。
    // p 为负说明本点是伸展树的根，-p 是整条链往上接到的点。
    // w 是本块与父亲之间那条边的编号，没有就是 inf。
    // low 的绝对值是一个点，块内最早的边就记在它的 w 里。
    // low 为负表示这一块还欠一次左右翻转。
    // 点号用 32 位存，省内存也更快。
    int32_t c[2]{}, p = 0, low = 0;
    int w = inf;
  };
  vector<Node> t;
  // time 是已经加过的边数，也就是最新一条边的编号。
  int time = 0;
  RecentForest(int n) : t(n + 1) {}
  // 从两个孩子重算 low，本块自己的 w 不算在内。
  void pull(int x)
  {
    auto better = [&](int a, int b) { return t[a].w < t[b].w ? a : b; };
    auto pick = [&](int c) { return better(c, abs(t[c].low)); };
    t[x].low = better(pick(t[x].c[0]), pick(t[x].c[1]));
  }
  // 下传翻转：交换左右孩子，把翻转标记交给它们。
  void push(int x)
  {
    auto& a = t[x];
    if (a.low >= 0) return;
    a.low = -a.low;
    swap(a.c[0], a.c[1]);
    for (int u : a.c) t[u].low = -t[u].low;
  }
  // 把 x 转到父亲 y 的上面。
  void rotate(int x)
  {
    int y = t[x].p, z = t[y].p, d = t[y].c[1] == x, b = t[x].c[!d];
    if (z > 0) t[z].c[t[z].c[1] == y] = x;
    t[x].p = z;
    t[b].p = t[x].c[!d] = y;
    t[y].p = x;
    t[y].c[d] = b;
    // x 接替 y 对外的边。中间块 b 换了父亲，它的边也要跟着换。
    swap(t[y].w, t[x].w);
    if (b) swap(t[y].w, t[b].w);
    // 只重算落下去的 y。x 还会继续动，最后由调用者重算。
    pull(y);
  }
  // 把 x 转到所在伸展树的根。
  void splay(int x)
  {
    // low 暂时只留正负号。单点的 low 是 0，存不下负号，
    // 所以先改成 1，免得上方晚些传来的翻转丢失。
    t[x].low = t[x].low < 0 ? -1 : 1;
    while (t[x].p > 0)
    {
      int y = t[x].p, z = t[y].p;
      if (z > 0) push(z);
      push(y);
      push(x);
      if (z > 0) rotate((t[y].c[1] == x) == (t[z].c[1] == y) ? y : x);
      rotate(x);
    }
    push(x);
  }
  // 把树根到 x 的路径变成一条实链，返回这条链的伸展树根。
  int access(int x)
  {
    int p = 0;
    for (int u = x; u; u = -t[u].p)
    {
      splay(u);
      // 断开 u 后面原来的一段，改接刚处理好的下段 p。
      int old = exchange(t[u].c[1], p);
      t[old].p = -u;
      t[p].p = u;
      pull(u);
      p = u;
    }
    return p;
  }

  // 加入边 u-v，返回被删边的编号，没删返回 0。
  int add(int u, int v)
  {
    ++time;
    if (u == v) return time;
    // 翻转根到 u 的路径，u 就成了整棵树的根。
    int a = access(u);
    t[a].low = -t[a].low;
    int path = access(v), old = 0, d = 0;
    // 条件成立说明 u、v 已连通，此时 path 这条链正是 u 到 v 的路径。
    if (a == path || t[a].p)
    {
      // 最早的边在 e 与它父亲 f 之间。把 f 转到根，再断开这条边。
      int e = t[path].low, f = t[e].p;
      old = t[e].w;
      splay(f);
      // d 为 1 表示断在 f 的右边。a 改成断下来的那一段。
      d = t[t[f].c[1]].w == old;
      a = exchange(t[f].c[d], 0);
    }
    // a 里已有新边的一个端点，x 是另一个。断在右边时 a 含 v，x 就是 u。
    int x = d ? u : v;
    splay(x);
    // 把 a 接到 x 空着的那一边，新边的编号就是当前时间。
    t[x].c[!d] = a;
    t[a].p = x;
    t[a].w = time;
    pull(x);
    return old;
  }
};

// 在线回答：只留编号 l 到 r 的边，还有几个连通块。
struct RangeComponents
{
  // 每 64 个数为一行，每层只看名次的某六位，叫它当前数字。
  // mask[d] 标出本行里小于 d 的位置，sum[d] 是到本行末尾的总个数。
  struct Block
  {
    u64 mask[65]{};
    int sum[65]{};
  };
  // n 是点数，m 是边数。
  // high[i]、loops[i] 只看前 i 条边：自环外的最大淘汰号、自环数。
  // last[v]：淘汰号不超过 v 的边最后出现在哪。
  // less[v]：整个边表里淘汰号小于 v 的边数。
  int n, m;
  vector<int> high, loops, last, less;
  // 名次从低往高每六位一段。第 0 段用 tail，第 k 段用 cnt[k]。
  vector<vector<Block>> cnt;
  vector<u64> tail;
  RangeComponents(int n, const vector<array<int, 2>>& e)
      : n(n), m(e.size()), high(m + 1), loops(m + 1), last(m + 1), less(m + 1),
        tail(m + 1)
  {
    // a[i] 是第 i 条边的淘汰号：它挤掉的边号，没有是 0，自环是 i。
    vector<int> a(m + 1);
    // i 是边号。f 写在 for 里，循环结束就释放，省内存。
    int i = 0;
    for (RecentForest f(n); auto [x, y] : e)
    {
      int old = f.add(x, y);
      a[++i] = old;
      ++less[old];
      last[old] = i;
      high[i] = max(high[i - 1], old < i ? old : 0);
      loops[i] = loops[i - 1] + (x == y);
    }
    // 全程没有环（自环除外），查询只走第一个判断，不用建表。
    if (!high.back()) return;
    for (int j = 1; j <= m; ++j) last[j] = max(last[j], last[j - 1]);
    vector<int> b(m + 1);
    // 把淘汰号换成 0 到 m-1 的不同名次，小的在前。
    // 循环结束后，less[v] 恰好变成淘汰号小于 v 的边数。
    partial_sum(less.begin(), less.end(), less.begin());
    for (int i = 1; i <= m; ++i) a[i] = --less[a[i]];
    cnt.resize((bit_width((u64)m) + 5) / 6);
    // 从高到低，每层按名次的六位（0 到 63）稳定地分成小组。
    for (int k = ssize(cnt) - 1; k > 0; --k)
    {
      cnt[k].resize(m / 64 + 1);
      // pos[d] 是已经读到的数字 d 的个数，read 是已经读了几个数。
      // h 是小组大小，64 个小组成一大组。前面的大组里每种数字
      // 恰有 h 个，所以 pos[d] 除以 h 的余数就是在自己小组里的偏移。
      // h 是 2 的幂：x & -h 是小组起点，& (h - 1) 是取余数。
      int h = 1LL << (6 * k), pos[64]{}, read = 0;
      for (auto& t : cnt[k])
      {
        for (int j = 0; j < 64 && read < m; ++j)
        {
          int x = a[++read], d = x >> (6 * k) & 63;
          t.mask[d + 1] |= 1ULL << j;
          b[(x & -h) + (pos[d] & (h - 1)) + 1] = x;
          ++pos[d];
        }
        // 把每种数字单独的标记和个数，累加成小于 d 的。
        int s = 0;
        for (int j = 1; j <= 64; ++j)
        {
          t.mask[j] |= t.mask[j - 1];
          t.sum[j] = s += pos[j - 1];
        }
      }
      a.swap(b);
    }
    // 现在每组 64 个。tail[x] 标出组内名次小于 x 的位置。
    for (int i = 1; i <= m; ++i) tail[a[i] + 1] = 1ULL << ((i - 1) % 64);
    for (int i = 1; i <= m; ++i) tail[i] = i % 64 ? tail[i] | tail[i - 1] : 0;
  }
  // 答案是 n 减去 l 到 r 号边中淘汰号小于 l 的条数。
  // 前 l-1 条边必定满足这个条件，先补上 l-1，就能直接数前 r 条。
  int count(int l, int r) const
  {
    int ans = n + l - 1;
    // 区间内除自环外，每条边都合并两块。
    if (l > high[r]) return ans - r + loops[r] - loops[l - 1];
    // 淘汰号小于 l 的边都在前 r 条里，直接减总数。
    int x = less[l];
    if (last[l - 1] <= r) return ans - x;
    // 逐层数名次小于 x 的个数，r 是当前层要看的前缀长度。
    for (int k = ssize(cnt) - 1; k > 0; --k)
    {
      // d 是 x 的当前数字。前面的大组里每种数字共 z 个，要扣掉。
      int h = 1LL << (6 * k), d = x >> (6 * k) & 63, z = (x >> 6) & -h;
      // 先取到行末的个数，再减去本行中 r 之后多算的。
      auto& t = cnt[k][r / 64];
      auto a = t.mask[d], b = t.mask[d + 1];
      int u = t.sum[d], v = t.sum[d + 1];
      // 数字比 d 小的直接计入，等于 d 的进入下一层继续比。
      ans -= u - d * z - popcount(a >> (r % 64));
      r = (x & -h) - z + v - u - popcount((a ^ b) >> (r % 64));
    }
    // 最后一组有 64 个，只看前 len 个位置，数名次小于 x 的。
    int len = r - (x & -64);
    if (len > 0) ans -= popcount(tail[x] & (~0ULL >> (64 - len)));
    return ans;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m, q, t, last = 0;
  cin >> n >> m >> q >> t;
  vector<array<int, 2>> edges(m);
  for (auto& [x, y] : edges) cin >> x >> y;
  RangeComponents graph(n, edges);
  while (q--)
  {
    int l, r;
    cin >> l >> r;
    if (t > 0)
    {
      l = (l + last) % m + 1;
      r = (r + last) % m + 1;
    }
    if (l > r) swap(l, r);
    last = graph.count(l, r);
    cout << last << '\n';
  }
}
