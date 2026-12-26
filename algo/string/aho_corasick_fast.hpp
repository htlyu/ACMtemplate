#ifndef ACM_STRING_AHO_CORASICK_FAST
#define ACM_STRING_AHO_CORASICK_FAST
// AC 自动机：一次扫描文本，统计许多模式串的出现次数。
// 字母编码位于 [Base,Base+Sigma)，如 BasicAho<2,'0'> 匹配二进制串。
template <int Sigma, int Base> struct BasicAho
{
  struct Node
  {
    // go[x] 是读入第 x 个字母后到达的状态，0 是根。
    // 这张表很大，用 32 位存，省内存也更快。
    array<int32_t, Sigma> go{};
    // 走到此状态时，所有刚好在此结束的模式串的权值和。
    int score = 0;
  };
  vector<Node> tr{{}};
  // fail[u] 是 u 去掉开头若干字母后，仍在树上的最长后缀的状态。
  // ends[i] 是第 i 个模式串的结束状态。
  // 状态编号都用 32 位存，省内存也更快。
  vector<int32_t> fail{0}, ends;

  static int id(char c) { return (unsigned char)c - Base; }
  int step(int u, char c) const { return tr[u].go[id(c)]; }

  // 只收录下标不小于 first 的词，平时用默认值 0 即可。
  explicit BasicAho(const vector<string>& words, const vector<int>& weight = {},
                    int first = 0)
      : ends(words.size() - first)
  {
    // active 是还没走完的词。d 是当前层，即已读入的字母数。
    vector<int> active(ends.size());
    iota(active.begin(), active.end(), first);
    for (int d = 0; !active.empty(); ++d)
    {
      // 补齐第 d 层的状态：先照抄 fail 状态的整行转移和权值。
      // fail 状态更浅，已经算完。
      while (tr.size() < fail.size()) tr.push_back(tr[fail[tr.size()]]);
      // 还没走完的词往前挪，m 是留下的个数。
      int m = 0;
      // cap 估计至少会有多少个状态，用来提前申请内存。
      int cap = tr.size();
      for (int i : active)
      {
        auto& u = ends[i - first];
        if (d == ssize(words[i]))
        {
          // 换题改这里：每个词在终点上记什么。
          tr[u].score += weight.empty() ? 1 : weight[i];
          continue;
        }
        // 编号小于 tr.size() 的转移是抄来的，说明真孩子还没建。
        // 抄来的旧值正好是新孩子的 fail。
        auto& v = tr[u].go[id(words[i][d])];
        if (v < ssize(tr))
        {
          cap += words[i].size() - d;
          fail.push_back(v);
          v = fail.size() - 1;
        }
        u = v;
        active[m++] = i;
      }
      // 同层新孩子各选一个词，剩余部分互不重合，所以能相加估计。
      if (fail.size() > tr.capacity()) tr.reserve(max<int>(cap, 2 * tr.size()));
      active.resize(m);
    }
  }
  // 返回每个模式串在 s 中的出现次数。
  vector<int> occurrences(string_view s) const
  {
    vector<int> cnt(tr.size()), ans(ends.size());
    int u = 0;
    // cnt[u] 先记走到 u 的次数，起点也算一次。
    cnt[0] = 1;
    for (char c : s)
    {
      u = step(u, c);
      ++cnt[u];
    }
    // 走到 i 时，它的后缀 fail[i] 也出现了。
    // fail 编号更小，倒着加就能一路传上去。
    for (int i = ssize(tr) - 1; i; --i) cnt[fail[i]] += cnt[i];
    for (int i = 0; i < ssize(ans); ++i) ans[i] = cnt[ends[i]];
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
#endif
