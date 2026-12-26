// CF710F。读 q 次在线操作，1 s 增加，2 s 删除，3 t 输出所有模式在 t 中的出现次数和。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

// AC 自动机：一次扫描文本，统计许多模式串的出现次数。
// 字母编码位于 [Base,Base+Sigma)，如 BasicAho<2,'0'> 匹配二进制串。
template <int Sigma, int Base> struct BasicAho
{
  struct Node
  {
    // go[x] 是读入第 x 个字母后到达的状态，0 是根。
    // 这张表很大，用 32 位整数省内存。
    int32_t go[Sigma]{};
    // 走到此状态时，所有刚好在此结束的模式串的权值和。
    int score = 0;
  };
  vector<Node> tr = vector<Node>(1);
  // fail[u] 是 u 去掉开头若干字母后，仍在树上的最长后缀的状态。
  // order 是 BFS 序，浅的状态在前。ends[i] 是第 i 个模式串的终点。
  // fail 和 order 也用 32 位省内存。
  vector<int32_t> fail, order;
  vector<int> ends;

  static int id(char c) { return (unsigned char)c - Base; }
  int step(int u, char c) const { return tr[u].go[id(c)]; }

  // 只收录下标不小于 first 的词，平时用默认值 0 即可。
  explicit BasicAho(const vector<string>& words, const vector<int>& weight = {},
                    int first = 0)
  {
    // 状态数最多是总长加一，先留好空间，省掉扩容时的双倍内存。
    // 重复的词很多时总长会偏大，所以最多先留 2·10⁶ 个。
    int len = 1;
    for (int i = first; i < ssize(words); ++i) len += words[i].size();
    tr.reserve(min<int>(len, 2000000));
    // 第一步：把所有词插进字典树。
    for (int i = first; i < ssize(words); ++i)
    {
      int u = 0;
      for (char c : words[i])
      {
        int x = id(c);
        if (!tr[u].go[x])
        {
          tr[u].go[x] = tr.size();
          tr.emplace_back();
        }
        u = tr[u].go[x];
      }
      // 换题改这里：每个词在终点上记什么。
      tr[u].score += weight.empty() ? 1 : weight[i];
      ends.push_back(u);
    }
    build();
  }
  // 仅构造时调用一次。按 BFS 序求 fail，补全转移后不能再当字典树。
  void build()
  {
    fail.resize(tr.size());
    order.reserve(tr.size());
    order.push_back(0);
    for (int i = 0; i < ssize(order); ++i)
    {
      // b 是 a 的 fail，它更浅，已经处理完。
      int u = order[i];
      auto &a = tr[u], &b = tr[fail[u]];
      // 换题改这里：a 从更短的后缀 b 那里继承什么。
      if (u) a.score += b.score;
      for (int x = 0; x < Sigma; ++x)
      {
        // f 是 b 走 x 后到的状态。根的孩子的 fail 是根。
        int v = a.go[x], f = u ? b.go[x] : 0;
        if (v)
        {
          fail[v] = f;
          order.push_back(v);
        }
        else a.go[x] = f;
      }
    }
  }
  // 返回每个模式串在 s 中的出现次数。
  vector<int> occurrences(string_view s) const
  {
    vector<int> cnt(tr.size()), ans;
    int u = 0;
    // cnt[u] 先记走到 u 的次数，起点也算一次。
    cnt[0] = 1;
    for (char c : s)
    {
      u = step(u, c);
      ++cnt[u];
    }
    // 走到 u 时，它的后缀 fail[u] 也出现了。从深到浅往上加。
    for (int i = ssize(order) - 1; i; --i) cnt[fail[order[i]]] += cnt[order[i]];
    for (int v : ends) ans.push_back(cnt[v]);
    return ans;
  }
  // 返回所有出现的权值之和。
  i128 wide_total(string_view s) const
  {
    int u = 0;
    i128 ans = tr[0].score;
    for (char c : s)
    {
      u = step(u, c);
      ans += tr[u].score;
    }
    return ans;
  }
  int total(string_view s) const { return wide_total(s); }
};

using AhoCorasick = BasicAho<26, 'a'>;

// 可以随时增删模式串的 AC 自动机。
template <int Sigma, int Base> struct BasicDynamicAho
{
  // 按时间顺序保存每次更新的词和权值。
  vector<string> words;
  vector<int> weight;
  // 每组是一段连续的更新，组的大小都是 2 的幂，从大到小。
  vector<BasicAho<Sigma, Base>> groups;

  // 删除传 -1。换题改这里：串带权值 w 时，加入传 w，删除传 -w。
  void add(string s, int delta = 1)
  {
    words.push_back(move(s));
    weight.push_back(delta);
    int n = words.size();
    // n 的二进制末尾有几个 0，就拆掉最后几组，像加一时的进位。
    for (int x = n; x % 2 == 0; x /= 2) groups.pop_back();
    // n & -n 是 n 最低位的 1 代表的数，最后这么多条合成一组重建。
    groups.emplace_back(words, weight, n - (n & -n));
  }
  // 返回当前所有串在 s 中每次出现的权值之和。
  int total(string_view s) const
  {
    i128 ans = 0;
    for (auto& g : groups) ans += g.wide_total(s);
    return ans;
  }
};

using DynamicAho = BasicDynamicAho<26, 'a'>;

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int q;
  cin >> q;
  DynamicAho ac;
  while (q--)
  {
    int op;
    string s;
    cin >> op >> s;
    if (op == 3) cout << ac.total(s) << endl;
    else ac.add(move(s), op == 1 ? 1 : -1);
  }
}
