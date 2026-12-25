#ifndef ACM_STRING_PALINDROME_TREE_FAST
#define ACM_STRING_PALINDROME_TREE_FAST
namespace fast
{
// 回文自动机：每种不同的回文是一个状态，可逐字添加、撤销。
struct PalindromeTree
{
  struct Node
  {
    // ends 是它当过几次最长回文后缀，pos 是它在 quick 里的起点。
    int len = 0, ends = 0, pos = 0;
    // link 指向比它短的最长回文后缀，suffixes 是回文后缀数（含自己）。
    // head 是第一个孩子，next 是下一个兄弟。用 32 位存省内存。
    int32_t link = 1, suffixes = 0, head = 0, next = 0;
    // 第 x 位为 1：它有更短的回文后缀（可为空串），其前一个字母是 x。
    unsigned mask = 0;
    // 由父亲两边各加一个 c 得到。
    char c = 0;
  };
  // 0 是空串，1 是长度 -1 的虚拟状态，真正的回文从 2 开始。
  vector<Node> st = vector<Node>(2);
  // history 存每次添加前的 last，不为空就表示允许撤销。
  // quick 按后缀的前一个字母排好，存各状态的后缀，用法见 direct。
  vector<int32_t> history, quick;
  // 状态 0 和 1 的孩子直接查表，其余状态沿 head、next 找。
  array<array<int32_t, 26>, 2> root{};
  string text;
  // 当前整串的最长回文后缀。
  int last = 0;
  explicit PalindromeTree(string_view s = {}, bool rollback = false)
  {
    st[1].len = -1;
    st.reserve(s.size() * 2 + 2);
    if (rollback) history.push_back(0);
    for (char c : s) append(c);
  }
  // 给状态 p 两边各加字母 x，没有这种回文就返回 0。
  int go(int p, int x) const
  {
    if (p < 2) return root[p][x];
    for (int u = st[p].head; u; u = st[u].next)
      if (st[u].c == 'a' + x) return u;
    return 0;
  }
  // 在 p 的更短回文后缀中，找前一个字母是 x 的最长一个。
  // 找不到返回 1，它两边加字母就是单个字符，总能成功。
  int direct(int p, int x) const
  {
    auto& a = st[p];
    unsigned b = 1u << x;
    if (!(a.mask & b)) return 1;
    // 这些后缀的前一个字母都相同时，答案就是 link，不占 quick。
    // 否则数出比 x 小的字母有几个，得到它在 quick 里排第几。
    return a.mask == b ? a.link : quick[a.pos + popcount(a.mask & (b - 1))];
  }
  // 新字符 c 已放进 text。找 p 或 p 的后缀中，前一个字符是 c 的最长者。
  int extendible(int p, char c) const
  {
    int i = ssize(text) - 2 - st[p].len;
    return i >= 0 && text[i] == c ? p : direct(p, c - 'a');
  }
  int append(char c)
  {
    if (!history.empty()) history.push_back(last);
    text.push_back(c);
    // p 两边包上 c，就是新的最长回文后缀 u。
    int x = c - 'a', p = extendible(last, c), u = go(p, x);
    // u 为 0 说明这种回文第一次出现，要新建。
    if (!u)
    {
      // q 是新状态的 link，从 p 的更短后缀中用同样办法找。
      int32_t q = p == 1 ? 0 : go(extendible(st[p].link, c), x);
      u = st.size();
      Node a;
      a.len = st[p].len + 2;
      a.pos = quick.size();
      a.link = q;
      a.suffixes = st[q].suffixes + 1;
      // 插到 p 的孩子链最前面。
      a.next = st[p].head;
      a.c = c;
      st.push_back(a);
      st[p].head = u;
      if (p < 2) root[p][x] = u;

      // y 是 q 前面的字母。查 y 得到 q，查其他字母沿用 q 的答案。
      int y = text[ssize(text) - 1 - st[q].len] - 'a';
      st[u].mask = st[q].mask | (1u << y);
      if (!has_single_bit(st[u].mask))
        for (unsigned b = st[u].mask; b; b &= b - 1)
        {
          int i = countr_zero(b);
          quick.push_back(i == y ? q : direct(q, i));
        }
    }
    ++st[u].ends;
    return last = u;
  }
  // 撤掉最后一个字符。
  bool pop()
  {
    if (history.size() < 2) return false;
    int u = last;
    last = history.back();
    history.pop_back();
    // 次数归零，说明 u 正是这次添加时新建的，把它删掉。
    --st[u].ends;
    if (!st[u].ends)
    {
      int p = extendible(last, text.back());
      st[p].head = st[u].next;
      if (p < 2) root[p][text.back() - 'a'] = 0;
      quick.resize(st[u].pos);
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
} // namespace fast
#endif
