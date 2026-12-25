// 区间异或和（CF1074D）。读 q 次操作。1 l r x 记录异或和，2 l r 查询，未知为 -1。
// 参数均与上次答案异或后解码，初始答案为 0，-1 时改用 1。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 带权并查集：已知一些 a[x]^a[y] 的值，推出别的，并查矛盾。
struct XorDsu
{
  // 把任意整数编号换成 t 的下标，第一次见到才分配。
  map<int, int> id;
  // p 为负：代表，-p 是组的大小。否则 p 是上级。
  // d 是自己的值与上级的值的异或，代表的 d 为 0。
  struct Node
  {
    int p = -1, d = 0;
  };
  vector<Node> t;

  // 返回代表的下标，以及自己与代表的异或值。
  pair<int, int> root(int i)
  {
    auto& [p, d] = t[i];
    if (p < 0) return {i, 0};
    auto [r, v] = root(p);
    // 直接挂到代表名下，d 也改成与代表的异或值。
    p = r;
    d ^= v;
    return {p, d};
  }
  // 编号没出现过就新建一个单独成组的点。
  auto find(int x)
  {
    auto [it, fresh] = id.try_emplace(x, t.size());
    if (fresh) t.emplace_back();
    return root(it->second);
  }
  // 返回 a[x]^a[y]，还推不出来时没有值。
  optional<int> difference(int x, int y)
  {
    auto [a, u] = find(x);
    auto [b, v] = find(y);
    if (a != b) return nullopt;
    // 两边都异或了同一个代表，代表的值会抵消。
    return u ^ v;
  }
  // 加入条件 a[x]^a[y]=w，矛盾时返回 false。
  bool unite(int x, int y, int w)
  {
    auto [a, u] = find(x);
    auto [b, v] = find(y);
    // 关系早已确定，只检查新条件与它是否一致。
    if (a == b) return (u ^ v) == w;
    // 让 b 是较大组的代表，再把 a 挂到 b 下面。
    if (t[a].p < t[b].p) swap(a, b);
    t[b].p += t[a].p;
    // 由三段已知的异或值，算出两个代表之间的异或值。
    t[a] = {b, u ^ v ^ w};
    return true;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int q, last = 0;
  cin >> q;
  XorDsu d;
  while (q--)
  {
    int op, l, r;
    cin >> op >> l >> r;
    l ^= last;
    r ^= last;
    if (l > r) swap(l, r);
    if (op == 1)
    {
      int x;
      cin >> x;
      d.unite(l - 1, r, x ^ last);
    }
    else
    {
      auto ans = d.difference(l - 1, r);
      cout << ans.value_or(-1) << '\n';
      last = ans.value_or(1);
    }
  }
}
