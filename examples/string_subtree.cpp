// 读 n、点权以及节点 2..n 的父节点。每棵子树将点权加上到子树根的距离，
// 对增量后的值求异或，再输出所有子树答案的和。每个加法结果须小于 2^32。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

// 对每个 u，求子树内所有 a[v]+dist(u,v) 的异或和，边长为 1。
template <int Bits = 64>
vector<u64> subtree_distance_xor(const vector<int>& p, const vector<u64>& a)
{
  constexpr u64 mask = ~0ULL >> (64 - Bits);
  int n = ssize(p) - 1;
  // 称 a[v] 加 v 的深度为键，根的深度是 0。
  // t[r] 的第 k 位：有奇数个键的低 k 位等于 r 时为 1，k 从 0 数。
  vector<u64> t, ans(n + 1);
  // add 为真：把键 x 登记进 t。
  // 否则返回一个数，第 k 位表示低 k 位与 x 相同的键是否有奇数个。
  auto parity = [&](u64 x, bool add = false)
  {
    // todo 里的 1 表示还没处理的 k。rest 是 x 去掉最低的几个 1
    // 之后剩下的，x ^ rest 就是被去掉的部分。
    u64 res = 0, todo = mask;
    for (u64 rest = x; todo && (x ^ rest) < t.size(); rest &= rest - 1)
    {
      // k 从上次停下的地方到 rest 最低的 1 为止，
      // x 的低 k 位都等于 x ^ rest，所以这几个 k 一次处理。
      u64 same = (rest ^ (rest - 1)) & todo;
      if (add) t[x ^ rest] ^= same;
      res |= t[x ^ rest] & same;
      todo ^= same;
    }
    return res;
  };
  // 先序中 u 的下一个点，末尾是 n+1，还没接入是 0。用 32 位存更快。
  vector<int32_t> next(n + 1);
  next[0] = n + 1;
  for (int i = 1, v = 0; i <= n; ++i)
  {
    // 沿父亲往上走，把还没接入的点倒着串起来，v 是最上面的。
    for (int u = i; !next[u]; u = p[u]) next[u] = exchange(v, u);
    // 再从上往下，把每个点插到它父亲的紧后面。
    for (int below; v; v = below)
    {
      below = next[v];
      next[v] = exchange(next[p[v]], v);
    }
  }
  // h 是 u 的深度。每轮结束时 u 退到 v 的父亲，换成 v 后深度加一。
  for (int h = 0, u = next[0], v; u <= n; u = v, ++h)
  {
    v = next[u];
    // stop 是 v 的父亲。从 u 往上到 stop 之前，子树都已走完，可以结算。
    int stop = v <= n ? p[v] : 0;
    // u 有孩子：进入和离开时各读一次，两次异或只剩后代的贡献。
    if (u == stop) ans[u] = parity(h);
    while (u != stop)
    {
      // 已登记的键以后只对祖先有用，祖先深度小于 h，多的格子丢掉。
      t.resize(h);
      ans[u] ^= a[u] & mask;
      parity(a[u] + h, true);
      // ans[u] 已算好，并入父亲。距离加一的影响由父亲读表补上。
      if (p[u]) ans[p[u]] ^= ans[u];
      u = p[u];
      --h;
      if (u != stop) ans[u] ^= parity(h);
    }
  }
  return ans;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;
  vector<u64> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  vector<int> p(n + 1);
  for (int i = 2; i <= n; ++i) cin >> p[i];
  auto ans = subtree_distance_xor<32>(p, a);
  cout << accumulate(ans.begin(), ans.end(), 0LL) << '\n';
}
