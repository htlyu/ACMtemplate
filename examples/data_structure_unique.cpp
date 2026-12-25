// ABC346G。输入 n 和数组，输出至少有一个值恰好出现一次的非空子数组个数。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 统计至少含一个“只出现一次的值”的子数组个数。a[0] 是占位。
inline int unique_subarrays(const vector<int>& a)
{
  int n = max<int>(0, ssize(a) - 1);
  // prev[i] 是 a[i] 上一次出现的位置，没有则为 0。
  // 不同的值很多时，全用 map 会慢一两倍，所以先按余数查 slot。
  // 一格只归最先来的值，存它最近的位置，撞上的其他值才查 map。
  vector<int> prev(n + 1), slot(n + 1);
  map<int, int> last;
  for (int i = 1; i <= n; ++i)
  {
    int& v = slot[abs(a[i]) % (n + 1)];
    if (!v || a[v] == a[i]) prev[i] = exchange(v, i);
    else prev[i] = exchange(last[a[i]], i);
  }
  // 右端固定时，某个值恰好出现一次的那些起点，说成被这个值盖住。
  // 起点减一，从 0 编号。t 是线段树，管 [L,R) 的节点放在 t[L + R]。
  // 节点存：记在它上面的整段覆盖次数乘段长，加两孩子被盖长度。
  vector<int> t(2 * n);
  // len 是右端为 i 时被盖住的起点个数，也就是合格的起点个数。
  int ans = 0, len = 0;
  for (int i = 1; i <= n; ++i)
  {
    // 走到 i 时，有些右端为 i、长为 2w 的块刚好凑齐，由两个孩子算出。
    for (int w = 1; !(i & w); w *= 2)
    {
      int k = 2 * (i - w);
      t[k] = min(w, t[k - w]) + min(w, t[k + w]);
    }
    // p 是这个值上一次的位置，q 是上上次的位置。
    // [q,p) 里的起点少盖一次，[p,i) 里的多盖一次。
    int p = prev[i], q = prev[p];
    // 修改节点 [L,R)，返回它被盖住的长度变化了多少。
    auto add = [&](auto&& self, int L, int R) -> int
    {
      int k = L + R, w = R - L, old = min(w, t[k]);
      if (q <= L && R <= p) t[k] -= w;
      else if (p <= L) t[k] += w;
      else
      {
        int mid = k / 2;
        if (q < mid) t[k] += self(self, L, mid);
        t[k] += self(self, mid, R);
      }
      return min(w, t[k]) - old;
    };
    // 前 i 个起点拆成若干块，从右往左更新与 [q,i) 相交的块。
    // r & (r - 1) 去掉 r 最低的 1，正好是以 r 结尾的那块的左端。
    for (int r = i; r > q; r &= r - 1) len += add(add, r & (r - 1), r);
    ans += len;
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
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  cout << unique_subarrays(a) << '\n';
}
