// 输入 n,p,q,r 及 n 张牌的三元属性。候选牌各属性为从 1 到对应上界的整数。
// 输出能够对每张已知牌都至少有两项严格更大的候选牌数。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 数出三项在 [1,p]、[1,q]、[1,r] 内，对每张已知牌都至少胜两项的牌。
inline int winning_cards(int p, int q, int r, const vector<array<int, 3>>& input)
{
  // col 里的 (y, k) 表示：第二项 ≤ y 时，第三项最多有 k 种选法。
  // 开头放两个没有限制的边界。
  vector<pair<int, int>> col{{0, r}, {q, r}};
  vector<array<int, 3>> cards;
  col.reserve(input.size() + 2);
  cards.reserve(input.size());
  // 对每两项，记住见过的乘积最大的一对。good 返回这张牌是否有用。
  pair<int, int> best[3]{};
  auto good = [&](int i, int x, int y)
  {
    auto& [a, b] = best[i];
    // 两项都不超过同一张旧牌，它的限制已被包含，可以跳过。
    if (x <= a && y <= b) return false;
    if (x * y > a * b) best[i] = {x, y};
    return true;
  };
  int n = input.size();
  for (int i = 1; i <= n; ++i)
  {
    // 从头尾轮流取，输入有序时也容易早点遇到大牌。
    auto [x, y, z] = input[i & 1 ? i / 2 : n - i / 2];
    // 超出范围的数改成 0 或上限，胜负不变。
    x = clamp(x, 0LL, p);
    y = clamp(y, 0LL, q);
    z = clamp(z, 0LL, r);
    // 先算好再判断，两个 good 都要执行。
    bool xy = good(0, x, y), xz = good(1, x, z);
    if (xy || xz) cards.push_back({x, y, z});
    // 第二、三项不能同时输：第二项 ≤ y 时，第三项要大于 z。
    if (good(2, y, z)) col.emplace_back(y, r - z);
  }
  ranges::sort(col);
  ranges::sort(cards, greater{}, [](auto& c) { return c[0]; });
  // 把第二项的取值切成一列列，第 i 列是 col[i-1] 的 y 之后，
  // 到 col[i] 的 y 为止，高度是第三项的选法数。area 是一列的面积。
  auto area = [&](int i) { return (col[i].first - col[i - 1].first) * col[i].second; };
  // sum 是第 left+1 到 right 列的总面积，再往右的列都恰好 cap 高。
  int left = 0, right = ssize(col) - 1, cap = r, sum = 0, ans = 0;
  // 第二项更小时，右边的限制也都要遵守，所以从右往左取最小值。
  for (int i = right; i; --i)
  {
    col[i - 1].second = min(col[i - 1].second, col[i].second);
    sum += area(i);
  }
  // 第一项固定时，第二、三项共有多少种选法。
  auto count = [&]() { return sum + (q - col[right].first) * cap; };
  // 第一项从大到小扫，p 改为表示还没数过的最大值。
  // 第一项在 (x, p] 内时，限制都一样，一次算完。
  for (auto [x, y, z] : cards)
  {
    ans += count() * (p - x);
    p = x;
    // 往后第一项都不超过 x，第二项必须大于 y，第三项必须大于 z。
    cap = min(cap, r - z);
    // 从左边删掉第二项 ≤ y 的部分，最后一列可能只删一半。
    for (; left < right && col[left + 1].first <= y; ++left) sum -= area(left + 1);
    if (col[left].first < y)
    {
      if (left < right) sum -= (y - col[left].first) * col[left + 1].second;
      col[left].first = y;
    }
    // 右边高于 cap 的列都改按 cap 算。
    for (; right > left && col[right].second > cap; --right) sum -= area(right);
  }
  return ans + count() * p;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, p, q, r;
  cin >> n >> p >> q >> r;
  vector<array<int, 3>> cards(n);
  for (auto& [x, y, z] : cards) cin >> x >> y >> z;
  cout << winning_cards(p, q, r, cards) << '\n';
}
