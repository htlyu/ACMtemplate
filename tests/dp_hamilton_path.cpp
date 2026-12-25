#include "tests/test.hpp"
#include "algo/dp/hamilton_path.hpp"

using CostTable = vector<vector<int>>;

// 按每种次序走一遍。free 为 true 时起点随便选。走不通返回 inf。
static int naive_hamilton(const CostTable& w, bool back, bool free = false)
{
  int n = ssize(w) - 1, best = inf;
  if (n == 1) return 0;
  vector<int> p(n);
  iota(p.begin(), p.end(), 1LL);
  do
  {
    if (!free && p[0] != 1) break;
    int sum = 0;
    bool ok = true;
    for (int i = 0; i + 1 < n + back; ++i)
    {
      int x = w[p[i]][p[(i + 1) % n]];
      if (x == inf) ok = false;
      else sum += x;
    }
    if (ok) best = min(best, sum);
  } while (ranges::next_permutation(p).found);
  return best;
}

void test()
{
  // 一个点不用走，对角线填什么都不影响。
  CHECK(shortest_hamilton({{}, {0, inf}}, false) == 0);
  CHECK(shortest_hamilton({{}, {0, 7}}, true) == 0);
  // 单行道：能走到 2，回不来。
  CostTable one{{}, {0, 0, 5}, {0, inf, 0}};
  CHECK(shortest_hamilton(one, false) == 5);
  CHECK(shortest_hamilton(one, true) == inf);
  // 有负费用、走不通，也要正好返回 inf。
  CostTable bad{{}, {0, 0, -9, -9}, {0, -9, 0, inf}, {0, -9, inf, 0}};
  CHECK(shortest_hamilton(bad, false) == inf && shortest_hamilton(bad, true) == inf);

  stress("dp_hamilton_path",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 7), low = rnd(rng, 0, 1) ? -1000000000 : 0;
           int top = rnd(rng, 0, 1) ? 1000000000 : 5, miss = rnd(rng, 0, 6);
           CostTable w(n + 1, vector<int>(n + 1));
           for (int u = 1; u <= n; ++u)
             for (int v = 1; v <= n; ++v)
               w[u][v] = rnd(rng, 0, 9) < miss ? inf : rnd(rng, low, top);
           record_case(w);
           for (bool back : {false, true})
             CHECK(shortest_hamilton(w, back) == naive_hamilton(w, back));
           // 说明里的做法：点 1 当假起点，到谁都不花钱，起点就随便选。
           if (n == 1) return;
           CostTable rest(n, vector<int>(n));
           for (int u = 1; u < n; ++u)
             for (int v = 1; v < n; ++v) rest[u][v] = w[u + 1][v + 1];
           ranges::fill(w[1], 0);
           CHECK(shortest_hamilton(w, false) == naive_hamilton(rest, false, true));
         });
}
