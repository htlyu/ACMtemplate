// 前缀函数询问。读主串和 q 个后缀，分别输出临时追加后各新位置的前缀函数值。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 可撤销的 KMP 自动机。状态 i 表示已经对上 s 的前 i 个字符。
// 某个串的 fail：相同的开头与结尾最长多长，不算整个串。
struct KmpAutomaton
{
  string s;
  // nxt[i][x] 是状态 i 读入第 x 个字母后到的状态，存 32 位省内存。
  // fail[i] 是 s 的前 i 个字符的 fail。
  vector<array<int32_t, 26>> nxt{{}};
  vector<int> fail{0};

  // 这里的 s 是参数，append 会把字符加进同名的成员。
  explicit KmpAutomaton(string_view s = {})
  {
    nxt.reserve(s.size() + 1);
    fail.reserve(s.size() + 1);
    for (char c : s) append(c);
  }

  // 换题改这里：字符集。范围不是 26 时，上面的 26 也要改。
  static int id(char c) { return c - 'a'; }

  // 从状态 i 读入第 x 个字母，返回新状态。
  int go(int i, int x) const { return nxt[i][x]; }

  // 末尾加一个字符，返回新串的 fail。
  int append(char c)
  {
    // 这一格的旧值是对不上时去的状态，正好是新串的 fail。
    int n = s.size(), x = id(c), f = nxt[n][x];
    nxt[n][x] = n + 1;
    // 新状态后面还没有字符，读入什么都算对不上，照抄 fail 那一行。
    nxt.push_back(nxt[f]);
    fail.push_back(f);
    s.push_back(c);
    return f;
  }

  // 删掉末尾字符，把 append 改过的那一格还原。空串时什么都不做。
  void pop()
  {
    if (s.empty()) return;
    int f = fail.back(), x = id(s.back());
    s.pop_back();
    nxt.pop_back();
    fail.pop_back();
    nxt.back()[x] = f;
  }

  // 假设把 t 接在末尾，返回这些新位置的 fail，不改动原表。
  vector<int> query(string_view t) const
  {
    // n 是原串长度，j 是当前对上的长度，p 只存 t 这部分的答案。
    int n = s.size(), j = n;
    vector<int> p(t.size());
    for (int i = 0; i < ssize(t); ++i)
    {
      // 对上的长度超过 n 时，下一个要比的字符在 t 里，用 p 回退。
      while (j > n && t[j - n] != t[i]) j = p[j - n - 1];
      // 能接上 t 里的字符就加一，否则查原表。
      // i 为 0 时不能比，因为 t[0] 就是正在加的字符自己。
      if (i && j >= n && t[j - n] == t[i]) ++j;
      else j = nxt[j][id(t[i])];
      p[i] = j;
    }
    return p;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  string s;
  int q;
  cin >> s >> q;
  KmpAutomaton automaton(s);
  while (q--)
  {
    string t;
    cin >> t;
    auto pi = automaton.query(t);
    for (int i = 0; i < ssize(pi); ++i) cout << (i ? " " : "") << pi[i];
    cout << '\n';
  }
}
