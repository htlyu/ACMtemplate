// ABC210F。读 n 和每张卡片正反面的正整数，能否每张选一面使所选数两两互质。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 求强连通分量（能互相走到的一组点），不用递归。
// next(u) 每次给出 u 的一个邻点，给完返回 0。
auto scc_ids(int n, auto next)
{
  // id 为 0：没访问。负数：能回到的最早的访问号。正数：分量号。
  // p 先存父亲，点走完后改存栈里的下一个点。
  // 用 32 位存，省内存也更快。
  vector<int32_t> p(n + 1), id(n + 1);
  // t 是下一个访问号，从 -n 递增，所以始终是负数。top 是栈顶。
  int t = -n, cnt = 0, top = 0;
  for (int s = 1; s <= n; ++s)
  {
    // u 是当前点，v 是它的下一个邻点。u 退回 0 就结束这一轮。
    for (int u = 0, v = s;; v = next(u))
    {
      if (!v)
      {
        // u 的邻点走完了，记为 v，准备退回它的父亲。
        v = u;
        u = abs(p[v]);
        // 父亲记成负数，说明 v 能回到更早的点，先进栈等着。
        if (p[v] < 0) p[v] = exchange(top, v);
        else
        {
          // v 是根。栈顶那些 id 不小于 id[v] 的点与它同组。
          ++cnt;
          while (top && id[top] >= id[v])
          {
            id[top] = cnt;
            top = p[top];
          }
          id[v] = cnt;
        }
      }
      if (!id[v])
      {
        // 第一次见到 v，走进去。
        p[v] = u;
        u = v;
        id[u] = t++;
      }
      else if (id[v] < id[u])
      {
        // v 能回到更早的点，u 也能。用负号记下，重复设置也不变。
        p[u] = -abs(p[u]);
        id[u] = id[v];
      }
      if (!u) break;
    }
  }
  return pair{cnt, vector<int>(id.begin(), id.end())};
}

// 2-SAT：每条约束只涉及两个真假变量，求一组满足所有约束的取值。
// 写 i 表示变量 i 为真，写 -i 表示变量 i 为假。
struct TwoSat
{
  // n 只算原变量，后来新增的辅助变量不算。
  int n;
  // head[u] 是 u 最后加的边的编号，0 表示没有。
  // 每条边存成 {终点, 同一起点的前一条边}。
  // 用 32 位存，省内存也更快。
  vector<int32_t> head{0};
  vector<array<int32_t, 2>> edges{{}};

  TwoSat(int n) : n(n) { new_variable(n); }
  // 连续添加 k 个变量，返回第一个的编号。
  int new_variable(int k = 1)
  {
    int p = ssize(head) / 2;
    head.resize(2 * (p + k) + 1);
    return p + 1;
  }
  // 变量 i 占两个图上的点：为真是 2i，为假是 2i-1。
  static int id(int x) { return 2 * abs(x) - (x < 0); }
  // 只连 x 推出 y 这一条单向边。
  void arc(int x, int y)
  {
    int u = id(x);
    edges.push_back({(int32_t)id(y), head[u]});
    head[u] = ssize(edges) - 1;
  }
  // x 成立则 y 成立。反过来 y 不成立时 x 也不成立，所以连两条边。
  void imply(int x, int y)
  {
    arc(x, y);
    arc(-y, -x);
  }
  void add_or(int x, int y) { imply(-x, y); }
  // x 不成立会推出 x 成立，等于逼着 x 必须成立。
  void force(int x) { arc(-x, x); }

  // a 中至多一项成立。a 是普通列表，第一项就是有效数据。
  template <class A = vector<int>> void at_most_one(const A& a)
  {
    int m = a.size();
    // 项数少时两两互斥：一个成立，另一个就不成立。
    if (m <= 7)
    {
      for (int i = 0; i < m; ++i)
        for (int j = 0; j < i; ++j) imply(a[i], -a[j]);
      return;
    }
    // 项数多时排成 h 行 w 列，每行、每列各配一个辅助变量。
    int w = ceil(sqrt(m)), h = (m + w - 1) / w;
    int col = new_variable(w + h), row = col + w;
    // 某一项成立，它所在的列和行就成立。
    for (int i = 0; i < m; ++i)
    {
      imply(a[i], col + i % w);
      imply(a[i], row + i / w);
    }
    // 至多一列、至多一行成立，于是至多一个格子成立。
    at_most_one(views::iota(col, row));
    at_most_one(views::iota(row, row + h));
  }

  optional<vector<int>> solve() const
  {
    // c[u] 是点 u 所在强连通分量的编号，能互相到达的点编号相同。
    // p 是 head 的副本，遍历时只改它，所以 solve 可以反复调用。
    // mutable 表示允许改 p。没边时取到 0 号空边，v 是 0，表示给完了。
    auto [cnt, c] = scc_ids(ssize(head) - 1,
                            [&, p = head](int u) mutable
                            {
                              auto [v, i] = edges[p[u]];
                              p[u] = i;
                              return v;
                            });
    vector<int> a(n + 1);
    for (int i = 1; 2 * i < ssize(head); ++i)
    {
      // 真和假能互相推出，矛盾。辅助变量也要查。
      if (c[2 * i] == c[2 * i - 1]) return nullopt;
      // 编号小的分量在箭头方向的后面，选它不会再推出它的反面。
      if (i <= n) a[i] = c[2 * i] < c[2 * i - 1];
    }
    return a;
  }
};

// 由质因子列表生成全部约数，相同的质因子要挨在一起。
inline vector<int> divisors_from_factors(const vector<int>& factors)
{
  // p 是当前质数，e 是它已出现的次数。
  // 约数个数 cnt 是每个质数的（次数 + 1）相乘，先算好，一次开够。
  // 同一个质数的次数从 e - 1 变成 e，它贡献的那一项就从 e 变成 e + 1。
  int cnt = 1, p = 0, e = 0;
  for (int x : factors)
  {
    if (x != p) p = x, e = 0;
    ++e;
    cnt = cnt / e * (e + 1);
  }
  vector<int> d{1};
  d.reserve(cnt);
  // b 是第一次遇到当前质数时已有的约数个数。
  int b = 0;
  p = 0;
  for (int x : factors)
  {
    int n = d.size();
    if (x != p) p = x, b = n;
    // 最近 b 个约数各乘一次 x，得到 b 个新约数。
    for (int j = n; j < n + b; ++j) d.push_back(d[j - b] * x);
  }
  return d;
}

// 线性筛：求 n 以内的质数，以及每个数的最小质因子。
struct Sieve
{
  // min_prime[x] 是 x 的最小质因子，primes 从小到大存质数。
  // 用 32 位存，省内存。
  vector<int32_t> min_prime, primes;
  explicit Sieve(int n) : min_prime(n + 1)
  {
    for (int x = 2; x <= n; ++x)
    {
      // 轮到 x 时还没被填过，说明 x 是质数。
      // 换题改这里：在大括号里填质数 x 的函数值。
      if (!min_prime[x])
      {
        min_prime[x] = x;
        primes.push_back(x);
      }
      // 用 x 乘不超过其最小质因子的质数，这样每个合数只填一次。
      for (int p : primes)
      {
        if (x * p > n) break;
        // 换题改这里：在 break 之前由 x 推出 x * p 的函数值。
        min_prime[x * p] = p;
        if (p == min_prime[x]) break;
      }
    }
  }
  // 不断除以最小质因子，除到 1 为止。
  // 质因子不会超过 32 个，先留够位置，避免反复扩容。
  vector<int> factors(int x) const
  {
    vector<int> f;
    f.reserve(32);
    for (; x > 1; x /= min_prime[x]) f.push_back(min_prime[x]);
    return f;
  }
  vector<int> divisors(int x) const { return divisors_from_factors(factors(x)); }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, limit = 1;
  cin >> n;
  vector<array<int, 2>> cards(n);
  for (auto& [a, b] : cards)
  {
    cin >> a >> b;
    limit = max({limit, a, b});
  }
  TwoSat sat(n);
  {
    Sieve s(limit);
    vector<vector<int>> group(s.primes.size());
    // 质数自己的最小质因子就是它本身，改存负的组号。
    for (int i = 0; i < ssize(s.primes); ++i) s.min_prime[s.primes[i]] = -i - 1;
    auto add = [&](int x, int lit)
    {
      while (x > 1)
      {
        int p = s.min_prime[x] < 0 ? x : s.min_prime[x];
        group[-s.min_prime[p] - 1].push_back(lit);
        while (x % p == 0) x /= p;
      }
    };
    for (int i = 1; i <= n; ++i)
    {
      auto [a, b] = cards[i - 1];
      add(a, i);
      add(b, -i);
    }
    for (auto& a : group) sat.at_most_one(a);
  }
  cout << (sat.solve() ? "Yes" : "No") << '\n';
}
