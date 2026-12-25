// 输入 q 次 x y a b。每次先插入点 (x,y)，再输出所有已有点中最大的 aX+bY。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

// 每项 (x,y,a,b)：先加入点 (x,y)，再求已有点中 ax + by 的最大值。
// b 为正时答案在上凸壳，b 为负时在下凸壳，b 为 0 只看 x 的极值。
inline vector<int> prefix_dot_product(const vector<array<int, 4>>& ops)
{
  using Dir = pair<int, int>;
  // 凸壳上的点，按 x 排序，next 指向右边相邻的点。
  // y 和 next 不参与排序，标成 mutable 后可在 set 里直接改。
  struct Point
  {
    int x;
    mutable int y;
    mutable const Point* next = nullptr;
    int value(Dir d) const { return x * d.first + y * d.second; }
    bool operator<(const Point& p) const { return x < p.x; }
    // 走到右邻点会更大，说明最大值还在右边，供二分使用。
    bool operator<(Dir d) const { return next && value(d) < next->value(d); }
  };
  vector<int> ans(ops.size());
  // end[0]、end[1] 是 b 为正、为负的最后一次查询是第几项，
  // 更后面的点不会再被问到，不必加入对应的凸壳。
  int end[2]{}, min_x = inf, max_x = -inf;
  for (int i = 0; i < ssize(ops); ++i)
  {
    auto [x, y, a, b] = ops[i];
    min_x = min(min_x, x);
    max_x = max(max_x, x);
    if (b) end[b < 0] = i + 1;
    else ans[i] = a * (a < 0 ? min_x : max_x);
  }
  // sign 为 1 建上凸壳，为 -1 建下凸壳。
  for (int sign : {1, -1})
  {
    set<Point, less<>> s;
    // 中间点 q 没有凸出来，可以删掉，三点共线也删。
    // 即 p 到 q 的斜率不大于 q 到 r 的斜率（下凸壳则相反）。
    // 比较斜率时两边交叉相乘，避免除法。
    auto bad = [&](auto p, auto q, auto r)
    {
      int a = sign * (q->y - p->y), b = sign * (r->y - q->y);
      return a * (r->x - q->x) <= b * (q->x - p->x);
    };
    for (int i = 0; i < end[sign < 0]; ++i)
    {
      auto [x, y, a, b] = ops[i];
      // 已有同 x 的点时，insert 不会插入，返回的是旧点。
      // 旧点比新点更靠外就不用改，否则把 y 换成新的。
      auto q = s.insert(s.end(), Point{x, y});
      if (sign > 0 ? y >= q->y : y <= q->y)
      {
        q->y = y;
        auto r = next(q);
        if (q != s.begin() && r != s.end() && bad(prev(q), q, r))
        {
          s.erase(q);
        }
        else
        {
          // 删掉左边被 q 盖住的点，再接上左邻点。
          while (q != s.begin())
          {
            auto p = prev(q);
            if (p == s.begin() || !bad(prev(p), p, q))
            {
              p->next = &*q;
              break;
            }
            s.erase(p);
          }
          // 右边同样处理。
          while (r != s.end() && next(r) != s.end() && bad(q, r, next(r))) r = s.erase(r);
          q->next = r == s.end() ? nullptr : &*r;
        }
      }
      // b 和 sign 同号，说明这次查询归现在这个凸壳管。
      if (b * sign > 0)
      {
        // 往右走不再变大的第一个点，就是最大值所在。
        Dir d{a, b};
        ans[i] = s.lower_bound(d)->value(d);
      }
    }
  }
  return ans;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int q;
  cin >> q;
  vector<array<int, 4>> ops(q);
  for (auto& [x, y, a, b] : ops) cin >> x >> y >> a >> b;
  for (auto ans : prefix_dot_product(ops)) cout << ans << '\n';
}
