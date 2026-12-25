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
