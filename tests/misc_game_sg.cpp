#include "tests/test.hpp"
#include "algo/misc/game_sg.hpp"

using Piles = vector<int>;

// 按定义判断先手能不能赢：有一步能让对方输就赢。
// next(p) 列出 p 走一步能到的局面，stuck 是走不动时先手算不算赢。
struct BruteGame
{
  function<vector<Piles>(const Piles&)> next;
  bool stuck = false;
  map<Piles, bool> memo;
  bool win(const Piles& p)
  {
    if (auto it = memo.find(p); it != memo.end()) return it->second;
    auto to = next(p);
    bool res = to.empty() && stuck;
    for (auto& q : to)
      if (!win(q))
      {
        res = true;
        break;
      }
    return memo[p] = res;
  }
};

// 选一堆拿走若干个，ok(x) 表示一次能不能拿 x 个。
static auto take(function<bool(int)> ok)
{
  return [=](const Piles& p)
  {
    vector<Piles> to;
    for (int i = 0; i < ssize(p); ++i)
      for (int x = 1; x <= p[i]; ++x)
        if (ok(x))
        {
          to.push_back(p);
          to.back()[i] -= x;
        }
    return to;
  };
}

static int xor_all(const Piles& p)
{
  int s = 0;
  for (int x : p) s ^= x;
  return s;
}

// 枚举 k 堆、每堆 0 到 top 个的所有局面。
static void each_piles(int k, int top, auto visit)
{
  Piles p(k);
  while (true)
  {
    visit(p);
    int i = 0;
    while (i < k && p[i] == top) p[i++] = 0;
    if (i == k) return;
    ++p[i];
  }
}

void test()
{
  CHECK(sg_table(0, {1}) == vector<int>{0});
  CHECK(sg_table(3, {}) == vector<int>{0, 0, 0, 0});
  // 重复的、比 n 还大的拿法不影响结果。
  CHECK(sg_table(4, {2, 9, 2}) == vector<int>{0, 0, 1, 1, 0});
  CHECK(sg_table(8, {4, 1, 3}) == vector<int>{0, 1, 0, 1, 2, 3, 2, 0, 1});

  // 普通 Nim：想拿几个都行，异或和不为 0 先手胜。
  BruteGame nim{take([](int) { return true; })};
  // 最后拿的人输：每堆都不超过 1 时看堆数，否则仍看异或和。
  BruteGame misere{take([](int) { return true; }), true};
  each_piles(3, 7,
             [&](const Piles& p)
             {
               int x = xor_all(p);
               CHECK(nim.win(p) == (x != 0));
               CHECK(misere.win(p) == (ranges::max(p) <= 1 ? x == 0 : x != 0));
               // 说明里的走法：把一堆从 a 变成 a ^ x，对方就必输。
               if (!x) return;
               int i = 0;
               while ((p[i] ^ x) >= p[i]) ++i;
               auto q = p;
               q[i] ^= x;
               CHECK(!nim.win(q));
             });
  // 每次最多拿 m 个：SG 值是 n % (m + 1)。
  for (int m = 1; m <= 6; ++m)
  {
    vector<int> moves(m);
    iota(moves.begin(), moves.end(), 1LL);
    auto sg = sg_table(40, moves);
    BruteGame bash{take([=](int x) { return x <= m; })};
    for (int n = 0; n <= 40; ++n)
    {
      CHECK(sg[n] == n % (m + 1));
      CHECK(bash.win({n}) == (n % (m + 1) != 0));
    }
  }
  // 阶梯 Nim：第 i 级拿若干个放到第 i-1 级，只看奇数级的异或和。
  BruteGame stairs{[](const Piles& p)
                   {
                     vector<Piles> to;
                     for (int i = 0; i < ssize(p); ++i)
                       for (int x = 1; x <= p[i]; ++x)
                       {
                         to.push_back(p);
                         to.back()[i] -= x;
                         if (i) to.back()[i - 1] += x;
                       }
                     return to;
                   }};
  // p[0] 是第 1 级，p[2] 是第 3 级。
  each_piles(4, 3, [&](const Piles& p) { CHECK(stairs.win(p) == ((p[0] ^ p[2]) != 0)); });
  // 威佐夫：从一堆拿任意个，或者从两堆拿同样多个。
  BruteGame wythoff{[](const Piles& p)
                    {
                      auto to = take([](int) { return true; })(p);
                      for (int x = 1; x <= min(p[0], p[1]); ++x)
                        to.push_back({p[0] - x, p[1] - x});
                      return to;
                    }};
  each_piles(2, 40,
             [&](const Piles& p)
             {
               int a = min(p[0], p[1]), k = max(p[0], p[1]) - a;
               CHECK(wythoff.win(p) == (a != (int)(k * (1 + sqrtl(5)) / 2)));
             });
  // 每步可以拿一个以上，也可以把一堆拆成两堆：
  // 按说明改标记那一句，拆成 a 和 b 就标记 sg[a] ^ sg[b]。
  {
    int n = 14;
    vector<int> sg(n + 1), seen(n + 2);
    for (int i = 1; i <= n; ++i)
    {
      for (int x = 1; x <= i; ++x) seen[sg[i - x]] = i;
      for (int x = 1; x < i; ++x) seen[sg[x] ^ sg[i - x]] = i;
      while (seen[sg[i]] == i) ++sg[i];
    }
    BruteGame split{[](Piles p)
                    {
                      // 次序和空堆不影响输赢，统一写法好记忆化。
                      vector<Piles> to;
                      auto add = [&](Piles q)
                      {
                        erase(q, 0LL);
                        ranges::sort(q);
                        to.push_back(q);
                      };
                      for (int i = 0; i < ssize(p); ++i)
                        for (int x = 1; x <= p[i]; ++x)
                        {
                          auto q = p;
                          q[i] -= x;
                          add(q);
                          q.push_back(x);
                          if (q[i]) add(q);
                        }
                      return to;
                    }};
    for (int a = 1; a <= n; ++a)
      for (int b = a; a + b <= n; ++b) CHECK(split.win({a, b}) == (sg[a] != sg[b]));
  }

  stress("misc_game_sg",
         [](mt19937_64& rng)
         {
           // 随便给几种拿法，几堆的输赢等于 SG 值的异或和是否为 0。
           vector<int> moves(rnd(rng, 0, 4));
           for (int& x : moves) x = rnd(rng, 1, 7);
           Piles p(rnd(rng, 1, 3));
           for (int& x : p) x = rnd(rng, 0, 9);
           record_case(moves, p);
           auto sg = sg_table(9, moves);
           int s = 0;
           for (int x : p) s ^= sg[x];
           BruteGame g{take([&](int x) { return ranges::count(moves, x) > 0; })};
           CHECK(g.win(p) == (s != 0));
         });
}
