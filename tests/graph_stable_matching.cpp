#include "tests/test.hpp"
#include "algo/graph/stable_matching.hpp"

using WishList = vector<vector<int>>;

// 在名单里排第几。单身比名单里的谁都差，不在名单里的比单身还差。
static int place(const vector<int>& list, int x)
{
  if (!x) return ssize(list);
  for (int k = 1; k < ssize(list); ++k)
    if (list[k] == x) return k;
  return inf;
}

// 每个人都不比单身差，也没有一对都更想要对方。
static bool stable(const WishList& a, const WishList& b, const vector<int>& ans)
{
  vector<int> to(b.size());
  for (int i = 1; i < ssize(a); ++i)
  {
    if (place(a[i], ans[i]) == inf) return false;
    if (!ans[i]) continue;
    if (to[ans[i]] || place(b[ans[i]], i) == inf) return false;
    to[ans[i]] = i;
  }
  for (int i = 1; i < ssize(a); ++i)
    for (int j = 1; j < ssize(b); ++j)
      if (place(a[i], j) < place(a[i], ans[i]) && place(b[j], i) < place(b[j], to[j]))
        return false;
  return true;
}

static WishList random_lists(mt19937_64& rng, int n, int m, bool full)
{
  WishList a(n + 1);
  for (int i = 1; i <= n; ++i)
  {
    a[i].resize(m + 1);
    iota(a[i].begin(), a[i].end(), 0LL);
    for (int k = m; k > 1; --k) swap(a[i][k], a[i][rnd(rng, 1, k)]);
    if (!full) a[i].resize(rnd(rng, 1, m + 1));
  }
  return a;
}

void test()
{
  CHECK(stable_matching({{}}, {{}}) == vector<int>{0});
  CHECK(stable_matching({{}, {0, 1}}, {{}, {0, 1}}) == vector<int>{0, 1});
  // 女方不愿意、男方多一个人，都会有人单身。
  CHECK(stable_matching({{}, {0, 1}}, {{}, {0}}) == vector<int>{0, 0});
  CHECK(stable_matching({{}, {0, 1}, {0, 1}}, {{}, {0, 2, 1}}) == vector<int>{0, 0, 1});
  // 有两种稳定方案，各自最喜欢的不冲突，求婚的一方都配到第一名。
  WishList a{{}, {0, 1, 2}, {0, 2, 1}}, b{{}, {0, 2, 1}, {0, 1, 2}};
  CHECK(stable_matching(a, b) == vector<int>{0, 1, 2});
  CHECK(stable_matching(b, a) == vector<int>{0, 2, 1});

  stress("graph_stable_matching",
         [](mt19937_64& rng)
         {
           // 一半的数据人数相等、名单写全，另一半随意。
           bool full = rnd(rng, 0, 1);
           int n = rnd(rng, 1, 5), m = full ? n : rnd(rng, 1, 5);
           auto a = random_lists(rng, n, m, full), b = random_lists(rng, m, n, full);
           record_case(a, b);
           auto ans = stable_matching(a, b);
           CHECK(ssize(ans) == n + 1 && !ans[0] && stable(a, b, ans));
           if (full) CHECK(count(ans.begin(), ans.end(), 0) == 1);
           // 枚举所有配法。对男方来说，没有哪个稳定方案更好。
           vector<int> now(n + 1);
           auto go = [&](auto&& self, int i) -> void
           {
             if (i > n)
             {
               if (!stable(a, b, now)) return;
               for (int k = 1; k <= n; ++k)
                 CHECK(place(a[k], ans[k]) <= place(a[k], now[k]));
               return;
             }
             for (int j = 0; j <= m; ++j)
             {
               if (j && find(now.begin() + 1, now.begin() + i, j) != now.begin() + i)
                 continue;
               now[i] = j;
               self(self, i + 1);
             }
             now[i] = 0;
           };
           go(go, 1);
         });
}
