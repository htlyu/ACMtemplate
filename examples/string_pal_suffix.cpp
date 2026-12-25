// 读一个小写字符串。对每个前缀，输出它的非空回文后缀数量。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 回文自动机：每种不同的回文是一个状态，可逐字添加、撤销。
struct PalindromeTree
{
  struct Node
  {
    // ends 是它当过几次最长回文后缀，suffixes 是回文后缀数（含自己）。
    int len = 0, ends = 0, suffixes = 0;
    // link 是比它短的最长回文后缀，前一个字母记为 y。
    // quick 是比 link 更短、前一个字母不是 y 的最长回文后缀。
    int link = 1, quick = 1;
    // ch[x] 是两边各加字母 x 得到的状态，0 表示没有。用 32 位省内存。
    array<int32_t, 26> ch{};
  };
  // 0 是空串，1 是长度 -1 的虚拟状态，真正的回文从 2 开始。
  vector<Node> st = vector<Node>(2);
  // 每次添加前的 last，撤销时用。
  vector<int> history;
  string text;
  // 当前整串的最长回文后缀。
  int last = 0;
  bool rollback;
  explicit PalindromeTree(string_view s = {}, bool rollback = false) : rollback(rollback)
  {
    st[1].len = -1;
    st.reserve(s.size() + 2);
    for (char c : s) append(c);
  }
  // 给状态 p 两边各加字母 x，没有这种回文就返回 0。
  int go(int p, int x) const { return st[p].ch[x]; }
  // 新字符 c 已放进 text，看回文后缀 p 的前一个字符是不是 c。
  bool fits(int p, char c) const
  {
    int i = ssize(text) - 2 - st[p].len;
    return i >= 0 && text[i] == c;
  }
  // 从 p 开始往更短的回文后缀找，直到前一个字符是 c。
  // link 不行时，和它前一个字母相同的都不行，直接跳到 quick。
  // 状态 1 的前一个字符就是 c 自己，所以一定会停。
  int find(int p, char c) const
  {
    while (!fits(p, c)) p = fits(st[p].link, c) ? st[p].link : st[p].quick;
    return p;
  }
  int append(char c)
  {
    if (rollback) history.push_back(last);
    text.push_back(c);
    // p 两边包上 c，就是新的最长回文后缀。
    int x = c - 'a', p = find(last, c);
    if (!st[p].ch[x])
    {
      // 这种回文第一次出现，新建状态。q 是它的 link，单个字符时为 0。
      int q = st[find(st[p].link, c)].ch[x], r = st[q].link;
      Node a;
      a.len = st[p].len + 2;
      a.link = q;
      // 换题改这里：沿 link 累加的量，例如把 1 换成 a.len 就是长度和。
      a.suffixes = st[q].suffixes + 1;
      // q 和 r 的前一个字母相同，就沿用 q 的 quick，否则正好是 r。
      // r 为 1 时读到的是 text 末尾的空字符，一定不相同。
      int i = ssize(text) - 1;
      a.quick = text[i - st[q].len] == text[i - st[r].len] ? st[q].quick : r;
      st[p].ch[x] = st.size();
      st.push_back(a);
    }
    last = st[p].ch[x];
    ++st[last].ends;
    return last;
  }
  // 撤掉最后一个字符。
  bool pop()
  {
    if (history.empty()) return false;
    int u = last;
    last = history.back();
    history.pop_back();
    // 次数归零，说明 u 正是这次添加时新建的，把它删掉。
    --st[u].ends;
    if (!st[u].ends)
    {
      char c = text.back();
      st[find(last, c)].ch[c - 'a'] = 0;
      st.pop_back();
    }
    text.pop_back();
    return true;
  }
  // 每种回文的出现次数，下标是状态编号。
  vector<int> occurrences() const
  {
    vector<int> cnt(st.size());
    // link 的编号总比自己小，倒着加就能把次数传给更短的后缀。
    for (int i = ssize(st) - 1; i >= 2; --i)
    {
      cnt[i] += st[i].ends;
      cnt[st[i].link] += cnt[i];
    }
    return cnt;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  string s;
  cin >> s;
  PalindromeTree t;
  for (int i = 0; i < ssize(s); ++i)
  {
    int p = t.append(s[i]);
    cout << (i ? " " : "") << t.st[p].suffixes;
  }
  cout << '\n';
}
