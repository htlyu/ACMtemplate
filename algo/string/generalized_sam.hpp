#ifndef ACM_STRING_SUFFIX_AUTOMATON
#define ACM_STRING_SUFFIX_AUTOMATON
// 一个状态的全部出边。to[x] 是接字符 x 后到的状态，0 表示没有边。
// 换题改这里：字符集不是小写字母时，改 26 和 symbol。
struct LetterRow
{
  // 表很大，用 int32_t 省内存。
  array<int32_t, 26> to{};
  static int symbol(char c) { return c - 'a'; }
  int get(int x) const { return to[x]; }
  void set(int x, int v) { to[x] = v; }
};

// 字符是任意整数时，改用 map 存出边。
// 用不到就不抄，最后定义 SparseSam 的那一行也删掉。
struct MapRow
{
  map<int, int32_t> to;
  static int symbol(char c) { return (unsigned char)c; }
  int get(int x) const
  {
    auto it = to.find(x);
    return it == to.end() ? 0 : it->second;
  }
  void set(int x, int v) { to[x] = v; }
};

// 后缀自动机：存下所有子串，状态数最多约为总长的两倍。
template <class Row> struct BasicSam
{
  // 一个状态代表一批子串，它们在原串中的结束位置完全相同。
  // len 是其中最长的长度。这批串最短的再去掉首字符，就归 link 管。
  // ends 是直接记在这里的次数，还没算别的状态交上来的。
  struct State
  {
    // 状态很多，编号和长度用 32 位存，省内存也更快。
    int32_t len = 0, link = -1;
    int ends = 0;
  };
  // 状态 0 是空串。row[p] 是状态 p 的出边。
  vector<State> st{{}};
  vector<Row> row{{}};
  // total 是不同子串的个数。
  int total = 0;

  explicit BasicSam(string_view s = {})
  {
    st.reserve(2 * s.size() + 1);
    row.reserve(2 * s.size() + 1);
    insert(s);
  }

  // 把字符换成边上的编号。
  static int symbol(char c) { return Row::symbol(c); }

  // 从状态 p 走字符 x，没有边时返回 0。
  int go(int p, int x) const { return row[p].get(x); }

  // p 走 x 到 q，但 q 里混着更长的串。把较短的拆到新状态 r。
  int split(int p, int x)
  {
    int q = go(p, x), r = st.size();
    // r 照抄 q 的出边和 link，再让 q 的 link 指向 r。
    st.push_back({st[p].len + 1, st[q].link, 0});
    row.push_back(row[q]);
    st[q].link = r;
    // p 和它更短的后缀，原来走到 q 的都改成走到 r。
    for (; p >= 0 && go(p, x) == q; p = st[p].link) row[p].set(x, r);
    return r;
  }

  // 在 p 的最长串后面接字符 x，返回新串所在的状态，次数加 w。
  int extend(int p, int x, int w = 1)
  {
    int q = go(p, x);
    // 边已存在，说明这个串以前出现过，不用建全新的状态。
    if (q)
    {
      if (st[q].len != st[p].len + 1) q = split(p, x);
      st[q].ends += w;
      return q;
    }
    int u = st.size();
    st.push_back({st[p].len + 1, 0, w});
    row.emplace_back();
    // 沿 link 往更短的后缀走，给没有 x 边的状态补上。
    for (; p >= 0 && !go(p, x); p = st[p].link) row[p].set(x, u);
    // 停在已有 x 边的状态上，那条边的终点就是 u 的 link。
    if (p >= 0)
    {
      q = go(p, x);
      st[u].link = st[q].len == st[p].len + 1 ? q : split(p, x);
    }
    // u 新带来的子串，长度从 link 的 len+1 到自己的 len。
    total += st[u].len - st[st[u].link].len;
    return u;
  }

  // 从头插入一个串，每个前缀的次数加 1，返回整串所在的状态。
  int insert(string_view s)
  {
    int p = 0;
    for (char c : s) p = extend(p, symbol(c));
    return p;
  }

  // 算出每个状态的子串总共出现几次。
  vector<int> occurrences() const
  {
    int n = st.size();
    vector<int> cnt(n);
    // 按 len 做计数排序，order 里 len 从小到大。32 位省内存。
    vector<int32_t> pos(n), order(n);
    for (auto& s : st) ++pos[s.len];
    for (int i = 1; i < n; ++i) pos[i] += pos[i - 1];
    for (int i = 0; i < n; ++i)
    {
      order[--pos[st[i].len]] = i;
      cnt[i] = st[i].ends;
    }
    // 从长到短，把次数加给 link。order[0] 是空串，不用再交。
    for (int i = n - 1; i; --i) cnt[st[order[i]].link] += cnt[order[i]];
    return cnt;
  }

  // 不同的非空子串个数。
  int distinct() const { return total; }

  // 对 s 的每个位置，求以它结尾、且在自动机里出现过的最长一段。
  vector<array<int, 2>> matches(string_view s) const
  {
    vector<array<int, 2>> ans;
    ans.reserve(s.size());
    int p = 0, len = 0;
    for (char c : s)
    {
      int x = symbol(c);
      // 接不上 x 就丢掉开头几个字符，换成更短的后缀再试。
      while (p && !go(p, x))
      {
        p = st[p].link;
        len = st[p].len;
      }
      if (go(p, x))
      {
        p = go(p, x);
        ++len;
      }
      ans.push_back({p, len});
    }
    return ans;
  }
};

using SuffixAutomaton = BasicSam<LetterRow>;
using SparseSam = BasicSam<MapRow>;
#endif

#ifndef ACM_STRING_TRIE
#define ACM_STRING_TRIE
// 字典树：每条边是一个字母，从根走到一个点就拼出一个前缀。
struct Trie
{
  struct Node
  {
    // ch[x] 是沿第 x 个字母走到的孩子，0 表示没有。
    // 这张表很大，用 32 位整数省内存。
    int32_t ch[26]{};
    // terminal 是恰好在此结束的权值和，pass 是经过此处的权值和。
    int terminal = 0, pass = 0;
  };
  // 0 号点是根。
  vector<Node> tr = vector<Node>(1);
  // 换题改这里：字符集。种类不是 26 时，ch 的大小也要改。
  static int id(char c) { return c - 'a'; }
  // 从点 u 沿字母 c 走一步，没有这条边返回 0。
  int step(int u, char c) const { return tr[u].ch[id(c)]; }
  // 插入 s，权值加 w，返回终点编号。
  int insert(string_view s, int w = 1)
  {
    int u = 0;
    tr[u].pass += w;
    for (char c : s)
    {
      int x = id(c);
      if (!tr[u].ch[x])
      {
        tr[u].ch[x] = tr.size();
        tr.emplace_back();
      }
      u = tr[u].ch[x];
      // 换题改这里：每个前缀要记的东西在这里更新。
      tr[u].pass += w;
    }
    tr[u].terminal += w;
    return u;
  }
  // 返回 s 走到的点，走不通返回 -1。
  int find(string_view s) const
  {
    int u = 0;
    for (char c : s)
    {
      u = step(u, c);
      if (!u) return -1;
    }
    return u;
  }
  int count(string_view s) const
  {
    int u = find(s);
    return u < 0 ? 0 : tr[u].terminal;
  }
};
#endif

#ifndef ACM_STRING_GENERALIZED_SAM
#define ACM_STRING_GENERALIZED_SAM
// 把字典树里所有词的子串放进同一个后缀自动机。
inline SuffixAutomaton generalized_sam(const Trie& trie)
{
  SuffixAutomaton sam;
  sam.st.reserve(2 * trie.tr.size());
  sam.row.reserve(2 * trie.tr.size());
  // 用栈做 DFS。栈里的点 u 等着沿字母 x 接到自动机状态 p 后面。
  struct Item
  {
    int u, x, p;
  };
  vector<Item> stk{{0, 0, 0}};
  while (!stk.empty())
  {
    auto [u, x, p] = stk.back();
    stk.pop_back();
    // pass 是经过 u 的词的权值和，当作这个前缀的出现次数。
    // 换题改这里：每个前缀的次数不按 pass 算时，改第三个参数。
    int s = u ? sam.extend(p, x, trie.tr[u].pass) : 0;
    for (int y = 0; y < 26; ++y)
      if (int v = trie.tr[u].ch[y]) stk.push_back({v, y, s});
  }
  return sam;
}
#endif
