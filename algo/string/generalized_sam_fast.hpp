#ifndef ACM_STRING_SUFFIX_AUTOMATON_FAST
#define ACM_STRING_SUFFIX_AUTOMATON_FAST
namespace fast
{
// 一张出边表。to[x] 是接字符 x 后到的状态，0 表示没有边。
// 只有出边不止一条的状态才用它。
struct LetterRow
{
  // Key 是单独存一条边时，字符用的类型。
  // 表很大，用 32 位存，省内存也更快。
  using Key = int32_t;
  array<int32_t, 26> to{};
  static int symbol(char c) { return c - 'a'; }
  int get(int x) const { return to[x]; }
  void set(int x, int v) { to[x] = v; }
};

// 字符是任意整数时，改用 map 存出边。
struct MapRow
{
  using Key = int;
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
  // 边 x 表示在末尾接字符 x。to 为正：只有一条边，字符是 c，
  // 通向 to。to 为负：边存在 row[-to] 里。to 为 0：没有边。
  struct State
  {
    // 状态很多，编号和长度用 32 位存，省内存也更快。
    int32_t len = 0, link = -1;
    int ends = 0;
    int32_t to = 0;
    typename Row::Key c = 0;
  };
  vector<State> st{{}};
  // row[0] 不用，因为 0 表示没有边。
  vector<Row> row{{}};
  // total 是不同子串的个数。
  int total = 0;

  explicit BasicSam(string_view s = {})
  {
    st.reserve(2 * s.size() + 1);
    row.reserve(s.size());
    insert(s);
  }

  // 把字符换成边上的编号。
  static int symbol(char c) { return Row::symbol(c); }

  // 从状态 p 走字符 x，没有边时返回 0。
  int go(int p, int x) const
  {
    auto& a = st[p];
    if (a.to >= 0) return a.c == x ? a.to : 0;
    return row[-a.to].get(x);
  }

  // 在 p 的最长串后面接字符 x，返回新串所在的状态，次数加 w。
  int extend(int p, int x, int w = 1)
  {
    int q = go(p, x), len = st[p].len + 1;
    // 这个串已经是 q 的最长串，直接用 q。
    if (q && st[q].len == len)
    {
      st[q].ends += w;
      return q;
    }
    int u = st.size();
    // q 非 0：q 里混着更长的串，把较短的部分拆到新状态 u。
    // 拆出的 u 先照抄 q 的边和 link。q 为 0：u 是全新的状态。
    st.push_back(q ? st[q] : State{});
    auto& a = st.back();
    a.len = len;
    a.ends = w;
    if (q) st[q].link = u;
    // 边表不能和 q 共用，要复制一份。
    if (a.to < 0)
    {
      row.push_back(row[-a.to]);
      a.to = 1 - ssize(row);
    }
    // 沿 link 往更短的后缀走，把没有边的补上、指向 q 的改成指向 u。
    do
    {
      auto& t = st[p];
      // 原来只有一条边，现在要加第二条，换成整行来存。
      if (t.to > 0 && !q)
      {
        row.emplace_back();
        row.back().set(t.c, t.to);
        t.to = 1 - ssize(row);
      }
      if (t.to < 0) row[-t.to].set(x, u);
      else
      {
        t.c = x;
        t.to = u;
      }
      p = t.link;
    } while (p >= 0 && go(p, x) == q);
    // 走到一个已有 x 边的状态时，再求 u 的 link。那里边已存在，
    // 所以这次调用最多拆一次，不会继续递归。
    if (!q)
    {
      int v = p < 0 ? 0 : extend(p, x, 0);
      st[u].link = v;
      // u 新带来的子串，长度从 link 的 len+1 到自己的 len。
      total += len - st[v].len;
    }
    return u;
  }

  // 从头插入一个串，每个前缀的次数加 1，返回整串所在的状态。
  int insert(string_view s)
  {
    int p = 0;
    for (char c : s) p = extend(p, symbol(c));
    return p;
  }

  // 算出每个状态的子串总共出现几次：沿 link 把次数加给更短的后缀。
  vector<int> occurrences() const
  {
    int n = st.size();
    vector<int> cnt(n);
    vector<int32_t> deg(n);
    // deg[u] 是还有几个下级（link 指向 u 的状态）没往 u 上交。
    for (int i = 1; i < n; ++i) ++deg[st[i].link];
    // 自己和所有下级都到齐后才往上交，最后到的那一次负责继续走。
    // 判断 deg[u] 是否为 0，随后减一。写在一起实测更快。
    for (int i = n - 1; i; --i)
    {
      cnt[i] += st[i].ends;
      for (int u = i; u && !deg[u]--; u = st[u].link) cnt[st[u].link] += cnt[u];
    }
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
      int x = symbol(c), q = go(p, x);
      // 接不上 x 就丢掉开头几个字符，换成更短的后缀再试。
      while (p && !q)
      {
        p = st[p].link;
        len = st[p].len;
        q = go(p, x);
      }
      len = q ? len + 1 : 0;
      p = q;
      ans.push_back({p, len});
    }
    return ans;
  }
};

using SuffixAutomaton = BasicSam<LetterRow>;
using SparseSam = BasicSam<MapRow>;
} // namespace fast
#endif

#ifndef ACM_STRING_TRIE_FAST
#define ACM_STRING_TRIE_FAST
namespace fast
{
// 字典树：每条边是一个字母，从根走到一个点就拼出一个前缀。
struct Trie
{
  struct Node
  {
    // to 为 0：没有孩子。为正：唯一孩子的编号，边上字母是 c。
    // 为负：孩子不止一个，存在 row[-to] 里。
    // 点很多，用 32 位存，省内存也更快。
    int32_t to = 0;
    char c = 0;
    // terminal 是恰好在此结束的权值和，pass 是经过此处的权值和。
    int terminal = 0, pass = 0;
  };
  // 0 号点是根。row 每行是一张 26 格的孩子表，row[0] 只用来占位。
  vector<Node> tr{{}};
  vector<array<int32_t, 26>> row{{}};
  // 从点 u 沿字母 c 走一步，没有这条边返回 0。
  int step(int u, char c) const
  {
    auto& t = tr[u];
    if (t.to < 0) return row[-t.to][c - 'a'];
    return t.c == c ? t.to : 0;
  }
  // 插入 s，权值加 w，返回终点编号。
  int insert(string_view s, int w = 1)
  {
    int u = 0;
    tr[u].pass += w;
    for (char c : s)
    {
      int v = step(u, c);
      if (!v)
      {
        // 空间满了就一次多留一些，免得反复扩容。
        if (tr.size() == tr.capacity()) tr.reserve(tr.size() + max(s.size(), tr.size()));
        auto& t = tr[u];
        v = tr.size();
        // 要有第二个孩子了，开一行 26 格的表，把旧孩子搬进去。
        if (t.to > 0)
        {
          row.emplace_back()[t.c - 'a'] = t.to;
          t.to = 1 - ssize(row);
        }
        // 孩子存在表里时 c 用不到，改了也没关系。
        t.c = c;
        if (t.to < 0) row[-t.to][c - 'a'] = v;
        else t.to = v;
        tr.emplace_back();
      }
      u = v;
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
} // namespace fast
#endif

#ifndef ACM_STRING_GENERALIZED_SAM_FAST
#define ACM_STRING_GENERALIZED_SAM_FAST
namespace fast
{
// 把字典树里所有词的子串放进同一个后缀自动机。
inline SuffixAutomaton generalized_sam(const Trie& trie)
{
  SuffixAutomaton sam;
  sam.st.reserve(2 * trie.tr.size());
  sam.row.reserve(trie.tr.size());
  // 栈存一对编号：字典树的点，和它在自动机里对应的状态。
  // 只有根和分叉点进栈，分叉点就是有至少两个孩子的点。
  // 后进先出能接着刚走完的地方往下走。换成队列会来回跳，可能很慢。
  vector<array<int, 2>> stk{{0, 0}};
  while (!stk.empty())
  {
    auto [u, p] = stk.back();
    stk.pop_back();
    for (int x = 0; x < 26; ++x)
    {
      // 沿字符 x 的孩子一直往下，直到遇见下一个分叉或走到头。
      int s = p, y = x;
      for (int v = trie.step(u, 'a' + x); v > 0;)
      {
        auto& t = trie.tr[v];
        // pass 是经过这个点的词的权值和，当作这个前缀的次数。
        // 换题改这里：每个前缀的次数不按 pass 算时，改第三个参数。
        s = sam.extend(s, y, t.pass);
        if (t.to < 0) stk.push_back({v, s});
        // 只有一个孩子时 to 为正，接着走。分叉或叶子就停。
        y = t.c - 'a';
        v = t.to;
      }
    }
  }
  return sam;
}
} // namespace fast
#endif
