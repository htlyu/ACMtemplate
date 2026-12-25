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
