#include "tests/test.hpp"
#include "algo/geometry/point.hpp"
#include "algo/geometry/delaunay.hpp"

using P = Point<int>;

// d 在三角形 abc 的外接圆内返回 -1，圆上 0，圆外 1。先求圆心再比，和模板写法不同。
static int circle_side(P a, P b, P c, P d)
{
  b = b - a, c = c - a, d = d - a;
  i128 w = cross(b, c);
  i128 x = i128(c.y) * b.len2() - i128(b.y) * c.len2();
  i128 y = i128(b.x) * c.len2() - i128(c.x) * b.len2();
  // a 移到原点后，圆心的两倍是 (x/w, y/w)。
  i128 v = w * d.len2() - (x * d.x + y * d.y);
  if (w < 0) v = -v;
  return (v > 0) - (v < 0);
}

// 稠密 Prim，返回从小到大的树边长度平方。
static vector<int> brute_mst(const vector<P>& p)
{
  int n = p.size();
  // 距离平方最大 8e18，比 inf 还大。
  vector<int> d(n, LLONG_MAX), used(n), res;
  for (int i = 0, u = 0; i < n; ++i)
  {
    used[u] = 1;
    int best = -1;
    for (int v = 0; v < n; ++v)
    {
      if (used[v]) continue;
      d[v] = min(d[v], (p[u] - p[v]).len2());
      if (best < 0 || d[v] < d[best]) best = v;
    }
    if (best >= 0) res.push_back(d[best]), u = best;
  }
  sort(res.begin(), res.end());
  return res;
}

static vector<int> mst(const vector<P>& p, vector<pair<int, int>> e)
{
  auto len2 = [&](auto e) { return (p[e.first] - p[e.second]).len2(); };
  sort(e.begin(), e.end(), [&](auto a, auto b) { return len2(a) < len2(b); });
  vector<int> f(p.size()), res;
  iota(f.begin(), f.end(), 0);
  auto find = [&](int x)
  {
    while (f[x] != x) x = f[x];
    return x;
  };
  for (auto [u, v] : e)
  {
    int len = (p[u] - p[v]).len2();
    u = find(u), v = find(v);
    if (u != v) f[u] = v, res.push_back(len);
  }
  return res;
}

// 核对边和三角形互相对应、面积等于凸包、外接圆内为空、最小生成树正确。
static void verify(const vector<P>& p)
{
  Delaunay d(p);
  auto tri = d.triangles();
  int n = p.size();
  set<P> pts(p.begin(), p.end());
  int k = pts.size();
  set<pair<int, int>> edges, dir;
  for (auto [u, v] : d.edges)
  {
    CHECK(u >= 0 && v >= 0 && u < n && v < n && u != v);
    CHECK(edges.insert(minmax(u, v)).second);
  }
  i128 area = 0;
  for (auto [a, b, c] : tri)
  {
    CHECK(cross(p[a], p[b], p[c]) > 0);
    area += cross(p[a], p[b], p[c]);
    for (auto [u, v] : {pair{a, b}, pair{b, c}, pair{c, a}})
    {
      CHECK(dir.insert({u, v}).second);
      CHECK(edges.count(minmax(u, v)));
    }
    for (P q : p) CHECK(circle_side(p[a], p[b], p[c], q) >= 0);
  }
  // 凸包边界上的边数与面积：有向边右侧没有点，且中间不夹别的点。
  int hull = 0;
  i128 want = 0;
  for (P a : pts)
    for (P b : pts)
    {
      if (a == b) continue;
      bool ok = true;
      for (P c : pts)
      {
        int s = sgn(cross(a, b, c));
        if (s < 0 || (!s && c != a && c != b && on_seg(a, b, c))) ok = false;
      }
      if (ok) ++hull, want += i128(a.x) * b.y - i128(a.y) * b.x;
    }
  bool line = !tri.size();
  CHECK(area == want);
  // 平面图的公式：点数固定时，边数和三角形数由外圈决定。
  int zero = n - k, m = edges.size() - zero;
  if (k < 2) CHECK(!m && line);
  else if (line) CHECK(m == k - 1 && hull == 2 * m);
  else CHECK(m == 3 * k - 3 - hull && (int)tri.size() == 2 * k - 2 - hull);
  CHECK(mst(p, d.edges) == brute_mst(p));
  // 每个点都和自己的某个最近点相连。
  vector<int> near(n, LLONG_MAX);
  for (auto [u, v] : d.edges)
  {
    int len = (p[u] - p[v]).len2();
    near[u] = min(near[u], len), near[v] = min(near[v], len);
  }
  for (int i = 0; i < n; ++i)
  {
    int best = LLONG_MAX;
    for (int j = 0; j < n; ++j)
      if (i != j) best = min(best, (p[i] - p[j]).len2());
    CHECK(near[i] == best);
  }
}

// 点多时用的快速核对：每条内部边两侧的三角形互不进入对方的外接圆，
// 并且三角形铺满凸包，就说明整张剖分正确。
static void verify_large(const vector<P>& p)
{
  Delaunay d(p);
  auto tri = d.triangles();
  set<P> pts(p.begin(), p.end());
  vector<P> v(pts.begin(), pts.end()), h;
  int n = p.size(), k = v.size();
  // 严格凸包，只用来算面积。
  for (int side = 0; side < 2; ++side)
  {
    int low = h.size();
    for (P x : v)
    {
      while ((int)h.size() >= low + 2 && cross(h.end()[-2], h.back(), x) <= 0)
        h.pop_back();
      h.push_back(x);
    }
    h.pop_back();
    reverse(v.begin(), v.end());
  }
  i128 want = 0, area = 0;
  for (int i = 0; i < (int)h.size(); ++i)
    want += cross(h[0], h[i], h[(i + 1) % h.size()]);

  // opp[u, v] 是有向边 uv 左边那个三角形的第三个点。
  map<pair<int, int>, int> opp;
  for (auto [a, b, c] : tri)
  {
    CHECK(cross(p[a], p[b], p[c]) > 0);
    area += cross(p[a], p[b], p[c]);
    CHECK(opp.insert({{a, b}, c}).second);
    CHECK(opp.insert({{b, c}, a}).second);
    CHECK(opp.insert({{c, a}, b}).second);
  }
  CHECK(area == want);
  int hull = 0;
  for (auto [e, c] : opp)
  {
    auto [a, b] = e;
    auto it = opp.find({b, a});
    if (it == opp.end()) ++hull;
    else CHECK(circle_side(p[a], p[b], p[c], p[it->second]) >= 0);
  }
  // 去掉重合点之间的边后，剩下的边和三角形的边一一对应。
  set<pair<int, int>> edges;
  for (auto [a, b] : d.edges)
  {
    if (p[a] == p[b]) continue;
    CHECK(edges.insert(minmax(a, b)).second);
    if (tri.size()) CHECK(opp.count({a, b}) || opp.count({b, a}));
  }
  int m = edges.size();
  CHECK((int)d.edges.size() - m == n - k);
  if (tri.empty()) CHECK(m == k - 1);
  else CHECK(m == 3 * k - 3 - hull && (int)tri.size() == 2 * k - 2 - hull);
}

void test()
{
  verify({});
  verify({{5, 5}});
  verify({{5, 5}, {5, 5}, {5, 5}});
  verify({{0, 0}, {3, 4}});
  verify({{0, 0}, {1, 1}, {2, 2}, {3, 3}, {4, 4}});
  verify({{0, 0}, {0, 1}, {0, 2}, {0, 3}, {0, 4}, {1, 0}});
  verify({{0, 0}, {4, 0}, {4, 3}, {0, 3}, {10, 3}});
  // 坐标取到最大，检查外接圆判断会不会溢出。
  const int c = 1e9;
  verify({{-c, -c}, {c, -c}, {c, c}, {-c, c}, {0, 0}, {c - 1, c - 1}, {1 - c, c}});
  // 十二个点全在同一个圆上。
  verify({{5, 0},
          {4, 3},
          {3, 4},
          {0, 5},
          {-3, 4},
          {-4, 3},
          {-5, 0},
          {-4, -3},
          {-3, -4},
          {0, -5},
          {3, -4},
          {4, -3}});

  stress("geometry_delaunay",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 24), kind = rnd(rng, 0, 5);
           int c = array{1, 2, 4, 30, 1000000000}[rnd(rng, 0, 4)];
           vector<P> p(n);
           for (auto& [x, y] : p)
           {
             x = rnd(rng, -c, c), y = rnd(rng, -c, c);
             // 共线、窄条、两列、全在坐标轴上。
             if (kind == 1) y = -x;
             if (kind == 2) x = rnd(rng, 0, 1);
             if (kind == 3) y = rnd(rng, 0, 1) ? c : -c;
             if (kind == 4) (rnd(rng, 0, 1) ? x : y) = 0;
           }
           record_case(n, c, kind);
           for (auto [x, y] : p) record_case(x, y);
           verify(p);
         });

  // 点数上千，合并十层左右，还有网格、圆周、抛物线、整片重复点。
  stress("geometry_delaunay_large",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, rnd(rng, 0, 9) ? 100 : 1500), kind = rnd(rng, 0, 7);
           int c = array{3, 30, 1000, 1000000000}[rnd(rng, 0, 3)];
           vector<P> p(n);
           for (int i = 0; i < n; ++i)
           {
             int x = rng() % (2 * c + 1) - c, y = rng() % (2 * c + 1) - c;
             if (kind == 1) x = rng() % 2;
             if (kind == 2) y = rng() % 2 ? c : -c;
             if (kind == 3) (rng() % 2 ? x : y) = 0;
             if (kind == 4) x = i, y = i * i;
             if (kind == 5) x = i % 30, y = i / 30;
             if (kind == 6)
             {
               double t = rng() % 1000 * acos(-1) / 500;
               x = c * cos(t), y = c * sin(t);
             }
             // 挤在正方形四角附近，外接圆判断的数值最大。
             if (kind == 7) x = x % 5 + (rng() % 2 ? 999999995 : -999999995);
             if (kind == 7) y = y % 5 + (rng() % 2 ? 999999995 : -999999995);
             p[i] = {x, y};
           }
           shuffle(p.begin(), p.end(), rng);
           record_case(n, c, kind);
           verify_large(p);
         });
}
