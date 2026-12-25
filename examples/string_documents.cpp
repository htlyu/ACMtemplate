// CF666E。读文本、m 个文档和 q 条询问 l,r,i,j（从 1 起的闭区间）。
// 在文档 l..r 中寻找文本子串 i..j 出现最多的文档，输出最小编号和出现次数。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

// 多个文档：查子串在第 l 到 r 个文档里出现几次、哪个最多。
// 单个串：把文档号换成子串的结束位置，还能求区间内最长匹配。
struct SamEndpos
{
  // 转移表和标签树很大，用 32 位整数省内存。
  using I = int32_t;
  // 后缀自动机的状态，装着一批起点集合完全相同的子串。
  // len 是其中最长的长度，link 是父亲，装的是它们更短的前缀。
  // root 是标签树的根，jump 是能一次跨过多级的祖先。
  // 建图途中 root 暂存标签链，jump 暂存第一个孩子。
  struct State
  {
    int len = 0, link = -1, root = 0, jump = 0;
  };
  // 标签树的节点，按标签的二进制位分左右。
  // data 存 次数*32+高度，两个数挤在一起省内存。
  // win 在分叉处是出现最多的叶子，在叶子上是标签本身。
  struct Node
  {
    array<I, 2> ch{};
    I data = 0, win = 0;
  };
  vector<State> st{{}};
  // match[i] 是从 text[i] 往右的最长匹配：所在状态和长度。
  vector<array<int, 2>> match;
  vector<Node> tr{{}};
  // m 是最大标签。positions 为真表示单串，标签是位置。
  int m;
  bool positions;

  int node(Node t)
  {
    tr.push_back(t);
    return ssize(tr) - 1;
  }

  // 编号为负的 -i 表示标签 i 只出现一次，不必开节点。
  int cnt(int p) const { return p < 0 ? 1 : tr[p].data >> 5; }
  // 子树内的标签只有最低几位可能不同，这个位数叫高度，叶子为 0。
  int height(int p) const { return p < 0 ? 0 : tr[p].data & 31; }
  // 子树里出现最多的叶子。
  int win(int p) const { return p > 0 && tr[p].ch[0] ? tr[p].win : p; }
  // 叶子 w 对应的标签。
  int id(int w) const { return w < 0 ? -w : tr[w].win; }
  // 次数相同取左边，也就是标签更小的。
  int better(int x, int y) const { return cnt(x) >= cnt(y) ? x : y; }
  // 两个标签最高的不同位是第几位（从 1 数），相同为 0。
  static int diff(int x, int y) { return bit_width((u64)(x ^ y)); }
  // 合并两棵标签树，相同标签次数相加。first 是本轮首个新节点。
  int merge(int a, int b, int first)
  {
    if (!a || !b) return a | b;
    int x = id(win(a)), y = id(win(b)), ha = height(a), hb = height(b);
    // 新高度取三者最大：两树各自的高度、两树之间最高的不同位。
    int k = max({diff(x, y), ha, hb});
    Node z;
    z.data = 32 * (cnt(a) + cnt(b)) + k;
    z.win = x;
    if (k)
    {
      // 按第 k 位把一棵树拆成两半，不够高的树整棵归一边。
      auto side = [&](int p, int i, int h)
      {
        if (h == k) return tr[p].ch;
        array<I, 2> c{};
        c[i >> (k - 1) & 1] = p;
        return c;
      };
      auto u = side(a, x, ha), v = side(b, y, hb);
      int p = merge(u[0], v[0], first), q = merge(u[1], v[1], first);
      z.ch[0] = p;
      z.ch[1] = q;
      z.win = better(win(p), win(q));
    }
    // 只改写本轮新建、高度已是 k 的节点，
    // 否则会弄坏孩子还要用的旧树，或让节点指向自己。
    if (a < first || ha != k) return node(z);
    tr[a] = z;
    return a;
  }

  // 单串用法。
  explicit SamEndpos(string_view s) : SamEndpos(s, {}, true) {}
  // 多串用法：words 是文档，s 是以后要查询的文本。
  SamEndpos(string_view s, const vector<string>& words, bool pos = false)
      : m(pos ? s.size() : words.size()), positions(pos)
  {
    // n 是放进自动机的总长度，docs 是非空文档数（单串时等于 n）。
    int n = positions ? m : 0, docs = n;
    if (!positions)
      for (auto& w : words)
      {
        n += w.size();
        docs += !w.empty();
      }
    match.resize(s.size());
    int width = bit_width((u64)m);
    // tag[i] 是 {链上前一项, 标签}，同一状态的标签串成一条链。
    vector<array<int, 2>> tag(1);
    if (!positions) tag.reserve(1 + n);
    // 取链上当前这个标签。
    auto head = [&](int v) { return v > 0 ? tag[v][1] : -v; };
    // bound 是标签树节点数的上限，用来一次申请够内存。
    // 先按每个标签一整条路径算，读串时再扣掉用不到的部分。
    int bound = 1 + n * (width + 1);
    // last[x] 是上次放进字符 x 时用的标签。
    int last[26]{};
    // 转移表，建完就释放。
    vector<array<I, 26>> go(1);
    // cap 是状态数的上限，也用来一次申请够内存。
    int cap = positions ? 2 * n + 1 : 2 * (n - docs) + min(docs, 26LL) + 1;
    go.reserve(cap);
    st.reserve(cap);
    // 在状态 p 后接字符 x。q 为 0 就新建状态，长度不合就复制 q。
    auto extend = [&](auto&& self, int p, int x) -> int
    {
      if (p < 0) return 0;
      int q = go[p][x], len = st[p].len + 1, u = st.size();
      if (q && st[q].len == len) return q;
      st.push_back({len, st[q].link});
      go.push_back(q ? go[q] : array<I, 26>{});
      if (q) st[q].link = u;
      // 把 p 和祖先中原本指向 q 的转移都改到 u。
      do
      {
        go[p][x] = u;
        p = st[p].link;
      } while (p >= 0 && go[p][x] == q);
      if (!q) st[u].link = self(self, p, x);
      return u;
    };
    // 全部倒着读，这样状态按起点归类，往父亲走就是从尾部缩短。
    // 标签：单串用起点（从 1 数），多串用文档号 t。
    // t 为 0 是文本。多串的文本最后读，只求匹配，不放进自动机。
    for (int t = positions ? 0 : m; t >= 0; --t)
    {
      string_view w = t ? string_view(words[t - 1]) : s;
      int p = 0, len = 0;
      for (int j = ssize(w); j--;)
      {
        int x = w[j] - 'a';
        if (t || positions)
        {
          int id = t ? t : j + 1, prev = last[x];
          last[x] = id;
          bound -= prev ? diff(id, prev) : width + 1;
          p = extend(extend, p, x);
          auto& r = st[p].root;
          // 只有一个标签时直接存负数，来了第二个才串链。
          if (r)
          {
            bound -= width - diff(id, head(r));
            tag.push_back({r, id});
            r = ssize(tag) - 1;
          }
          else r = -id;
          ++len;
        }
        else
        {
          // 接不上 x 就退到父亲，用更短的匹配再试。
          while (p && !go[p][x])
          {
            p = st[p].link;
            len = st[p].len;
          }
          p = go[p][x];
          len = p ? len + 1 : 0;
        }
        if (!t) match[j] = {p, len};
      }
    }
    decltype(go)().swap(go);
    tr.reserve(bound);
    // 把标签链变成标签树。链上标签从小到大，先合并更接近的。
    // 相邻标签的差异达到 lim 位就停下，留给外层处理。
    auto unpack = [&](auto&& self, int& p, int lim) -> int
    {
      int u = -head(p);
      while (p > 0)
      {
        int t = tag[p][0], k = diff(tag[p][1], head(t));
        if (k >= lim) break;
        p = t;
        int v = self(self, p, k);
        Node z;
        z.ch[0] = u;
        z.ch[1] = v;
        z.data = 32 * (cnt(u) + cnt(v)) + k;
        z.win = win(u);
        u = node(z);
      }
      return u;
    };
    // wait[u] 是还没处理完的孩子数，-1 表示 u 已处理。
    // 孩子串成链：第一个暂存在父亲的 jump，next 是下一个兄弟。
    int size = st.size();
    vector<I> wait(size), next(size), order;
    order.reserve(size);
    for (int i = 1; i < size; ++i) ++wait[st[i].link];
    for (int i = size - 1; i; --i)
      // 处理完 u，再看父亲的孩子是不是也齐了。
      for (int u = i; u && !wait[u];)
      {
        int p = st[u].link, first = tr.size();
        auto& r = st[u].root;
        // 先建自己的标签树，再并入每个孩子的。
        if (r > 0) r = unpack(unpack, r, width + 1);
        for (int v = st[u].jump; v; v = next[v]) r = merge(r, st[v].root, first);
        order.push_back(u);
        next[u] = st[p].jump;
        st[p].jump = u;
        wait[u] = -1;
        --wait[p];
        u = p;
      }
    st[0].jump = 0;
    // 顺序倒过来就是父亲在前，给每个状态选 jump。父亲的前两跳
    // 等长，就连同当前边并成一跳，否则只跳到父亲。跳长是 1、3、7 等。
    vector<I> depth(size);
    for (int u : views::reverse(order))
    {
      int p = st[u].link, q = st[p].jump, r = st[q].jump;
      st[u].jump = depth[p] - depth[q] == depth[q] - depth[r] ? r : p;
      depth[u] = depth[p] + 1;
    }
  }

  // 走到仍满足 ok 的最高祖先，能远跳就远跳。
  // 要求一旦某个祖先不满足，再往上也都不满足。
  int climb(int u, auto ok) const
  {
    while (true)
    {
      int far = st[u].jump, up = st[u].link;
      if (ok(far)) u = far;
      else if (far != up && ok(up)) u = up;
      else return u;
    }
  }
  // 在标签树 p 中查 [l,r]，次数加进 sum，返回出现最多的叶子。
  // first 为真时改成找不小于 l 的最小标签。
  template <bool first = false> int pick(int p, int l, int r, int& sum) const
  {
    int u = win(p);
    // 这棵子树的标签都在 [L,R] 内：把最低 w 位全变 0 是 L。
    int tag = id(u), w = height(p), L = tag >> w << w, R = L + (1LL << w) - 1;
    if (l > R || r < L) return 0;
    if (first && tag >= l) return u;
    if (l <= L && R <= r)
    {
      sum += cnt(p);
      return u;
    }
    int a = pick<first>(tr[p].ch[0], l, r, sum);
    if (first && a) return a;
    int b = pick<first>(tr[p].ch[1], l, r, sum);
    return better(a, b);
  }
  // 返回 {总次数, 最高次数, 达到最高的最小标签}。
  array<int, 3> query(int l, int r, int i, int j) const
  {
    // 单串的树里存起点，结束标签 = 起点 + shift。
    int k = j - i, shift = positions ? k - 1 : 0;
    auto [u, n] = match[i];
    if (n < k) return {};
    // 从最长匹配往上缩短，找到长度 k 的子串所在状态。
    u = climb(u, [&](int x) { return st[x].len >= k; });
    int v = st[u].root, tag = id(win(v));
    // 个数正好填满最早起点到最晚可能的起点，说明起点连成一片，
    // 直接取区间交集，不用查树。
    if (positions && m + 2 - tag - cnt(v) == st[u].len)
    {
      int x = max(l, tag + shift), y = min(r, tag + shift + cnt(v) - 1);
      if (x > y) return {};
      return {y - x + 1, 1, x};
    }
    int sum = 0, p = pick(v, l - shift, r - shift, sum);
    return {sum, cnt(p), p ? id(p) + shift : 0};
  }
  // [c,d) 的前缀中，能在 [a,b) 里完整出现的最长长度。
  int longest_prefix(int a, int b, int c, int d) const
  {
    int k = min(b - a, d - c);
    if (!k || (a <= c && c + k <= b)) return k;
    // u 的串在 a 或 a 之后最早的一次出现，到 b 为止放得下几个字符。
    auto cap = [&](int u)
    {
      int v = st[u].root, tag = id(win(v));
      if (m + 2 - tag - cnt(v) == st[u].len && a + st[u].len <= m)
        return b + 1 - max(a + 1, tag);
      // 只要位置，不关心次数，sum 用不上。
      int sum = 0, p = pick<true>(v, a + 1, m, sum);
      return p ? b + 1 - id(p) : 0;
    };
    // 先看全长 k 行不行，不行再找最长串仍放不下的最高祖先。
    int u = climb(match[c][0], [&](int x) { return st[x].len >= k; });
    if (cap(u) >= k) return k;
    u = climb(u, [&](int x) { return st[x].len > cap(x); });
    // 要么是父亲的最长串，要么是 u 的串被 b 截断后剩下的长度。
    return max(st[st[u].link].len, cap(u));
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  string text;
  int m;
  cin >> text >> m;
  vector<string> words(m);
  for (auto& s : words) cin >> s;
  SamEndpos index(text, words);
  int q;
  cin >> q;
  while (q--)
  {
    int l, r, i, j;
    cin >> l >> r >> i >> j;
    auto [total, best, id] = index.query(l, r, i - 1, j);
    cout << (best ? id : l) << ' ' << best << '\n';
  }
}
