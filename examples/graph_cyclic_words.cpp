// 读 n m 及两组各 n 个长度 m 的串。各组独立重排并拼接，要求两个结果循环同构。
// 输出两行排列，无解输出 -1。用后缀 LCP 精确比较片段，避免哈希碰撞。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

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

// 省内存的区间最小值查询，数组不能修改。
struct BlockRmq
{
  vector<int> a;
  // mask[r] 的第 j 位为 1，表示右端点是 r 时，
  // 位置 r-j 还可能是答案。
  // 必须用无符号 32 位，左移时太旧的位置才会自动被挤掉。
  vector<uint32_t> mask;
  // st[k][x] 是从第 x 块起、连续 2^k 块的最小值，块从 0 数。
  vector<vector<int>> st;

  BlockRmq(vector<int> v) : a(move(v)), mask(a.size()), st(1)
  {
    uint32_t s = 0;
    for (int i = 1; i < ssize(a); ++i)
    {
      // i 前进一格，旧位置都左移一位，超出 32 位的被挤掉。
      s <<= 1;
      // 最低位的 1 是最近留下的位置。它不比 a[i] 小，就扔掉。
      while (s && a[i - countr_zero(s)] >= a[i]) s &= s - 1;
      s |= 1;
      mask[i] = s;
      // 凑满 32 个数，记下这一块的最小值。
      if (i % 32 == 0) st[0].push_back(inside(i - 31, i));
    }
    // 对各块的最小值建稀疏表。
    int n = st[0].size();
    for (int d = 1, k = 1; 2 * d <= n; d *= 2, ++k)
    {
      auto& t = st.emplace_back(n - 2 * d + 1);
      auto& p = st[k - 1];
      for (int i = 0; i < ssize(t); ++i) t[i] = min(p[i], p[i + d]);
    }
  }

  // 长度不超过 32 的区间：左移挤掉 l 之前的位置，
  // 剩下的最高位就是最早留下的位置，那里的数最小。
  int inside(int l, int r) const { return a[l + countl_zero(mask[r] << (31 - r + l))]; }
  int query(int l, int r) const
  {
    if (r - l < 32) return inside(l, r);
    // 两端各查 32 个，中间剩下的完整块是第 x 到 y-1 块。
    int x = (l - 1) / 32 + 1, y = (r - 1) / 32;
    int ans = min(inside(l, l + 31), inside(r - 31, r));
    if (x >= y) return ans;
    int k = bit_width((u64)(y - x)) - 1;
    return min({ans, st[k][x], st[k][y - (1LL << k)]});
  }
};

// 后缀数组：返回所有非空后缀按字典序排好后的起点。
vector<int> suffix_array(string_view s)
{
  int n = s.size();
  vector<int> sa(n);
  // rk[i] 是后缀 i 的组号，前 k 个字节相同就同组。tmp 是临时数组。
  // pos[c] 是第 c 组下一个要放的位置。
  vector<int> rk(n), tmp(n), pos(max(n, 256LL));
  // 先按首字节做计数排序，转成无符号才能正确处理负的 char。
  for (int i = 0; i < n; ++i)
  {
    rk[i] = (unsigned char)s[i];
    ++pos[rk[i]];
  }
  partial_sum(pos.begin(), pos.begin() + 256, pos.begin());
  // 倒着往前放，放完后 pos 正好停在每组的开头。
  for (int i = 0; i < n; ++i) sa[--pos[rk[i]]] = i;

  // 已按前 k 个字节排好，这一轮排到前 2k 个。
  for (int k = 1; k < n; k *= 2)
  {
    auto put = [&](int x) { tmp[pos[rk[x]]++] = x; };
    // 先放没有后半段的后缀，它们的后半段为空，最小。
    // 再按后半段从小到大放。
    for (int i = n - k; i < n; ++i) put(i);
    for (int x : sa)
      if (x >= k) put(x - k);
    // 顺序没变，说明已经完全排好。
    if (tmp == sa) break;
    // 旧排列用完了，tmp 改存新组号。pos 改存每组的开头。
    sa.swap(tmp);
    int m = 0;
    pos[0] = tmp[sa[0]] = 0;
    for (int i = 1; i < n; ++i)
    {
      // 前后两半都相同才算同组。
      // x + k == n 表示 x 没有后半段，不与后面的同组。
      int x = sa[i - 1], y = sa[i];
      if (rk[x] != rk[y] || x + k == n || rk[x + k] != rk[y + k]) pos[++m] = i;
      tmp[y] = m;
    }
    // 每个后缀单独成组，已经排好。
    if (m + 1 == n) break;
    rk.swap(tmp);
  }
  return sa;
}

// 由后缀数组求名次 rank 和相邻两名的最长公共前缀长度。
vector<int> kasai(const auto& s, vector<int>& rank, vector<int> sa)
{
  // sa 必须与 s 同长。这样字符串字面量的末尾零也不会被算入。
  int n = sa.size();
  rank.resize(n);
  for (int i = 0; i < n; ++i) rank[sa[i]] = i;
  if (n) sa[0] = 0;
  // h 是后缀 i 与它后一名的公共前缀长度。i 右移一位时最多少 1。
  for (int i = 0, h = 0; i < n; ++i)
  {
    int r = rank[i] + 1;
    if (r == n) continue;
    // 后一名字典序更大，不会先到结尾，只需检查 i 这边。
    while (i + h < n && s[i + h] == s[sa[r] + h]) ++h;
    // sa[r] 只在这里用到，之后不再需要，可以直接改存答案。
    sa[r] = h;
    if (h) --h;
  }
  return sa;
}

// 快速求两个后缀的公共前缀长度，并比较任意两个子串。
struct SuffixLcp
{
  string data;
  // rmq 查相邻公共前缀长度的最小值。
  BlockRmq rmq;
  // rank[i] 是后缀 i 的名次。用 32 位存，省内存也更快。
  vector<uint32_t> rank;
  // r 不用传，只是建立时临时放名次的地方。
  explicit SuffixLcp(string_view s, vector<int> r = {})
      : data(s), rmq(kasai(s, r, suffix_array(s))), rank(r.begin(), r.end())
  {
  }

  // 返回从 i 和 j 开始，最多有多少个字节相同。
  int lcp(int i, int j) const
  {
    int n = rank.size();
    if (i == j) return n - i;
    // 空后缀或首字节不同，不用查表。
    if (i == n || j == n || data[i] != data[j]) return 0;
    // height 记的是与前一名比较的结果，所以从较小名次加 1 开始。
    int x = rank[i], y = rank[j];
    return rmq.query(min(x, y) + 1, max(x, y));
  }

  // 比较子串 [l1,r1) 与 [l2,r2)，小于、等于、大于返回 -1、0、1。
  int compare(int l1, int r1, int l2, int r2) const
  {
    int a = r1 - l1, b = r2 - l2;
    if (min(a, b) && data[l1] != data[l2])
      return (unsigned char)data[l1] < (unsigned char)data[l2] ? -1 : 1;
    // 较短的一个完全匹配时，比长度。否则由后缀名次决定。
    if (lcp(l1, l2) >= min(a, b)) return (a > b) - (a < b);
    return rank[l1] < rank[l2] ? -1 : 1;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;
  string text;
  for (int i = 0; i < 2 * n; ++i)
  {
    string word;
    cin >> word;
    text += word;
  }
  SuffixLcp index(text);
  using Key = array<int, 3>;
  auto less_part = [&](Key a, Key b)
  {
    if (a[0] != b[0]) return a[0] < b[0];
    return index.compare(a[1], a[2], b[1], b[2]) < 0;
  };
  for (int split = 0; split < m; ++split)
  {
    map<Key, int, decltype(less_part)> ids(less_part);
    auto id = [&](int part, int l, int r)
    { return ids.try_emplace({part, l, r}, ssize(ids) + 1).first->second; };
    vector<array<int, 2>> edges;
    for (int i = 0; i < 2 * n; ++i)
    {
      int side = i >= n;
      int l = i * m, r = l + m, mid = side ? r - split : l + split;
      edges.push_back({id(side, l, mid), id(!side, mid, r)});
    }
    // 即使两段等长也要分两类，保证回路中两组的边交替出现。
    auto trail = euler_path(ssize(ids), edges, true, true);
    if (!trail) continue;
    for (int side = 0; side < 2; ++side)
    {
      for (int e : trail->edges)
        if ((e > n) == side) cout << e - side * n << ' ';
      cout << '\n';
    }
    return 0;
  }
  cout << "-1\n";
}
