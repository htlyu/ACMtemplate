#ifndef ACM_DP_SLOPE_TRICK
#define ACM_DP_SLOPE_TRICK
// 存一个先降后升的折线函数 f(x)，一开始处处是 0。
// 只记拐点：每个拐点处，斜率恰好加 1，同一位置可以记多次。
struct SlopeTrick
{
  // L 是最低段左边的拐点，堆顶最大。R 是右边的拐点，堆顶最小。
  // 暴露只读堆数组，求和不要求按大小弹出。
  template <class C> struct Heap : priority_queue<int, vector<int>, C>
  {
    const auto& data() const { return this->c; }
  };
  Heap<less<>> L;
  Heap<greater<>> R;
  // low 是 f 的最小值。真实拐点 = 堆里的数 + 整堆的偏移 dl 或 dr。
  int low = 0, dl = 0, dr = 0;

  // f(x) 加上 max(0, x-a)：a 右边的斜率都加 1。
  void add_right(int a)
  {
    // a 落在左边时，换出 L 最大的拐点 p，它变成右边的拐点。
    int p = a;
    if (!L.empty()) p = max(a, L.top() + dl);
    if (p > a) L.pop(), L.push(a - dl);
    low += p - a;
    R.push(p - dr);
  }
  // f(x) 加上 max(0, a-x)，和上面左右对称。
  void add_left(int a)
  {
    int p = a;
    if (!R.empty()) p = min(a, R.top() + dr);
    if (p < a) R.pop(), R.push(a - dr);
    low += a - p;
    L.push(p - dl);
  }
  // f(x) 加上 |x-a|。
  void add_abs(int a) { add_right(a), add_left(a); }

  // 新 f(x) = 旧 f(y) 的最小值，y ≤ x。上升的部分被压平。
  void prefix_min() { R = {}, dr = 0; }
  // 新 f(x) = 旧 f(y) 的最小值，y ≥ x。下降的部分被压平。
  void suffix_min() { L = {}, dl = 0; }
  // 新 f(x) = 旧 f(y) 的最小值，a ≤ x-y ≤ b。左半平移 a，右半平移 b。
  void slide(int a, int b) { dl += a, dr += b; }

  // 取到最小值的 x 是一段区间，返回两端。没有边界的一端是 -inf 或 inf。
  pair<int, int> argmin() const
  {
    return {L.empty() ? -inf : L.top() + dl, R.empty() ? inf : R.top() + dr};
  }
  // 求 f(x)：从最低段走到 x，路过的每个拐点贡献它到 x 的距离。
  int at(int x) const
  {
    int s = low;
    if (!L.empty() && x < L.top() + dl)
      for (int p : L.data()) s += max(0LL, p + dl - x);
    else if (!R.empty() && x > R.top() + dr)
      for (int p : R.data()) s += max(0LL, x - (p + dr));
    return s;
  }
  // f += g。g 不变，合并时尽量把拐点少的函数作为参数。
  void add(const SlopeTrick& g)
  {
    if (this == &g) return add(SlopeTrick(g));
    low += g.low;
    for (int p : g.L.data()) add_left(p + g.dl);
    for (int p : g.R.data()) add_right(p + g.dr);
  }
};
// 把 a[1..n] 改成不降序列，每个数加 1 或减 1 花 1。
// 返回 {最小总代价, 改后的序列}。
inline pair<int, vector<int>> make_nondecreasing(const vector<int>& a)
{
  int n = ssize(a) - 1, cost = 0;
  vector<int> b(n + 1);
  // 相当于每步做 add_abs 再 prefix_min。右堆总被清空，只留左堆。
  priority_queue<int> q;
  for (int i = 1; i <= n; ++i)
  {
    q.push(a[i]);
    if (q.top() > a[i]) cost += q.top() - a[i], q.pop(), q.push(a[i]);
    // 只看前 i 个数时，最后一个数改成 b[i] 最省。
    b[i] = q.top();
  }
  // 倒着定方案：不能超过后一个数，超过就压到和它一样。
  for (int i = n - 1; i >= 1; --i) b[i] = min(b[i], b[i + 1]);
  return {cost, move(b)};
}
#endif
