#ifndef ACM_STRING_KMP_AUTOMATON_FAST
#define ACM_STRING_KMP_AUTOMATON_FAST
namespace fast
{
// 可撤销的 KMP 自动机。状态 i 表示已经对上 s 的前 i 个字符。
// 某个串的 fail：相同的开头与结尾最长多长，不算整个串。
struct KmpAutomaton
{
  // 第 i 行存状态 i-1 读入各字母后到哪个状态，0 号行全空。
  // 26 个字母拆成三位三进制数，分三层查：top、mid 里存下一层
  // 在哪一行，to 里存最终到达的状态。
  // fail_row 是前 i 个字符的 fail 加 1，也就是状态 fail 的行号。
  // 用 32 位存，省内存也更快。
  struct Row
  {
    array<int32_t, 3> top{}, mid{}, to{};
    int32_t fail_row = 0;
  };
  deque<Row> row{{}};

  explicit KmpAutomaton(string_view s = {})
  {
    for (char c : s) append(c);
  }

  // 状态 i 读入第 x 个字母。最末状态还没有自己的行，借用 fail 那一行。
  int go(int i, int x) const
  {
    int u = i + 1 < ssize(row) ? i + 1 : row.back().fail_row;
    u = row[u].top[x / 9];
    u = row[u].mid[x / 3 % 3];
    return row[u].to[x % 3];
  }

  // 末尾加一个字符，返回新串的 fail。
  int append(char c)
  {
    int x = c - 'a', n = row.size();
    // i、j、k 是字母编号的三位三进制数。
    int i = x / 9, j = x / 3 % 3, k = x % 3;
    // 新行照抄 fail 状态的转移。三层各复制 3 个数，其余与旧行共用。
    Row r = row[row.back().fail_row];
    r.mid = row[r.top[i]].mid;
    r.to = row[r.mid[j]].to;
    // 这一格的旧值，正好是新串的 fail。
    int fail = r.to[k];
    // 前两层指向新行自己（行号是 n），最后一层走到状态 n。
    r.top[i] = r.mid[j] = r.to[k] = n;
    r.fail_row = fail + 1;
    row.push_back(r);
    return fail;
  }

  // 旧行从未被改过，删末尾字符时去掉最后一行即可。
  void pop()
  {
    if (row.size() > 1) row.pop_back();
  }

  // 假设把 t 接在末尾，返回这些新位置的 fail，不改动原表。
  vector<int> query(string_view t) const
  {
    // n 是原串长度，j 是当前对上的长度，p 只存 t 这部分的答案。
    int n = ssize(row) - 1, j = n;
    vector<int> p(t.size());
    for (int i = 0; i < ssize(t); ++i)
    {
      char c = t[i];
      // 对上的长度超过 n 时，下一个要比的字符在 t 里，用 p 回退。
      while (j > n && t[j - n] != c) j = p[j - n - 1];
      // 能接上 t 里的字符就加一，否则查原表。i 为 0 时那个字符是自己。
      if (i && j >= n && t[j - n] == c) ++j;
      else j = go(j, c - 'a');
      p[i] = j;
    }
    return p;
  }
};
} // namespace fast
#endif
