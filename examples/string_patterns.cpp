// 读 n 个模式串和一个文本串。输出至少出现一次的模式串编号数量，重复串分别计数。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// AC 自动机：一次扫描文本，统计许多模式串的出现次数。
struct AhoCorasick
{
  struct Node
  {
    // go[x] 是读入第 x 个字母后到达的状态，0 是根。
    // 这张表很大，用 32 位整数省内存。
    int32_t go[26]{};
    // 走到此状态时，所有刚好在此结束的模式串的权值和。
    int score = 0;
  };
  vector<Node> tr = vector<Node>(1);
  // fail[u] 是 u 去掉开头若干字母后，仍在树上的最长后缀的状态。
  // order 是 BFS 序，浅的状态在前。ends[i] 是第 i 个模式串的终点。
  // fail 和 order 也用 32 位省内存。
  vector<int32_t> fail, order;
  vector<int> ends;

  // 只收录下标不小于 first 的词，平时用默认值 0 即可。
  explicit AhoCorasick(const vector<string>& words, const vector<int>& weight = {},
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
        int x = c - 'a';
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
  // 第二步：按 BFS 序求 fail，并补上树上没有的转移。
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
      for (int x = 0; x < 26; ++x)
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
      u = tr[u].go[c - 'a'];
      ++cnt[u];
    }
    // 走到 u 时，它的后缀 fail[u] 也出现了。从深到浅往上加。
    for (int i = ssize(order) - 1; i; --i) cnt[fail[order[i]]] += cnt[order[i]];
    for (int v : ends) ans.push_back(cnt[v]);
    return ans;
  }
  // 返回所有出现的权值之和。
  int total(string_view s) const
  {
    int u = 0, ans = tr[0].score;
    for (char c : s)
    {
      u = tr[u].go[c - 'a'];
      ans += tr[u].score;
    }
    return ans;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;
  vector<string> words(n);
  for (auto& s : words) cin >> s;
  string text;
  cin >> text;
  auto occ = AhoCorasick(words).occurrences(text);
  cout << ranges::count_if(occ, [](int k) { return k > 0; }) << '\n';
}
