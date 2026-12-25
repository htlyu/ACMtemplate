#include "tests/test.hpp"
#include "algo/data_structure/box_sum.hpp"
#include "algo/data_structure/dominance_chain.hpp"
#include "algo/data_structure/offline_rectangle_sum.hpp"
#include "algo/data_structure/parallel_kth.hpp"
#include "algo/data_structure/rectangle_sum.hpp"
#include "algo/data_structure/rectangle_union.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/data_structure/box_sum_fast.hpp"
#include "algo/data_structure/dominance_chain_fast.hpp"
#include "algo/data_structure/offline_rectangle_sum_fast.hpp"
#include "algo/data_structure/parallel_kth_fast.hpp"
#include "algo/data_structure/rectangle_sum_fast.hpp"
#include "algo/data_structure/rectangle_union_fast.hpp"
} // namespace fast

const int M = 1000000000;

// 随机数的范围：很小容易重复，也有到 ±1e9 的，有时只取两个极端值。
struct Range
{
  int c;
  Range(auto& rng) : c(array<int, 6>{0, 2, 8, 1000, M, -1}[rnd(rng, 0, 5)]) {}
  int operator()(auto& rng) const
  {
    if (c < 0) return rnd(rng, 0, 1) ? M : -M;
    return rnd(rng, -c, c);
  }
};

// 前 d 项是下界，后 d 项是上界，写反的换回来。
void order(auto& t, int d)
{
  for (int i = 0; i < d; ++i)
    if (t[i] > t[i + d]) swap(t[i], t[i + d]);
}

void test()
{
  stress("fast_sums",
         [](auto& rng)
         {
           // 规模跨过三维版本里小段直接枚举的界限 20。
           int n = rnd(rng, 0, 40), m = rnd(rng, 0, 20);
           // 偶尔放大，让分治和树状数组多走几层。
           if (!rnd(rng, 0, 9)) n = rnd(rng, 40, 400), m = rnd(rng, 0, 100);
           Range c(rng), w(rng);
           vector<array<int, 3>> p(n);
           vector<array<int, 4>> q(m), p3(n);
           vector<array<int, 6>> q3(m);
           for (int i = 0; i < n; ++i)
           {
             p3[i] = {c(rng), c(rng), c(rng), w(rng)};
             p[i] = {p3[i][0], p3[i][1], p3[i][3]};
           }
           for (int i = 0; i < m; ++i)
           {
             for (int& x : q3[i]) x = c(rng);
             order(q3[i], 3);
             q[i] = {q3[i][0], q3[i][1], q3[i][3], q3[i][4]};
           }
           record_case(p3, q3);
           CHECK(fast::rectangle_sum(p, q) == rectangle_sum(p, q));
           CHECK(fast::box_sum(p3, q3) == box_sum(p3, q3));
         });
  stress("fast_offline_rectangle_sum",
         [](auto& rng)
         {
           int n = rnd(rng, 0, 25), m = rnd(rng, 0, 25);
           if (!rnd(rng, 0, 9)) n = rnd(rng, 25, 200), m = rnd(rng, 1, 100);
           Range c(rng);
           vector<array<int, 5>> p(n);
           vector<array<int, 4>> q(m);
           for (auto& t : p)
           {
             for (int& x : t) x = c(rng);
             order(t, 2);
             t[4] = rnd(rng, -M, M);
           }
           // 坐标很大时查询只取窄矩形，保证答案在 long long 内。
           bool narrow = c.c < 0 || c.c == M;
           for (auto& t : q)
           {
             for (int& x : t) x = c(rng);
             order(t, 2);
             if (narrow)
               for (int i : {0, 1}) t[i + 2] = min(t[i + 2], t[i] + rnd(rng, 0, 3));
           }
           record_case(p, q);
           CHECK(fast::offline_rectangle_sum(p, q) == offline_rectangle_sum(p, q));
         });
  stress("fast_rectangle_union",
         [](auto& rng)
         {
           int n = rnd(rng, 0, 40);
           if (!rnd(rng, 0, 9)) n = rnd(rng, 40, 300);
           Range c(rng);
           vector<array<int, 4>> p(n);
           // 一半数据用小矩形，减少互相盖住。
           bool small = rnd(rng, 0, 1);
           for (auto& t : p)
           {
             for (int& x : t) x = c(rng);
             if (small)
               for (int i : {0, 1}) t[i + 2] = t[i] + rnd(rng, -3, 3);
           }
           record_case(p);
           CHECK(fast::rectangle_union_area(p) == rectangle_union_area(p));
         });
  stress("fast_dominance_chain",
         [](auto& rng)
         {
           // 规模跨过小段直接枚举的界限 44。
           int n = rnd(rng, 0, 3) ? rnd(rng, 0, 60) : rnd(rng, 60, 250);
           Range c(rng), w(rng);
           // 每一维可以随机、随编号变大或随编号变小，w 有时全不是正数。
           array<int, 4> dir;
           for (int& x : dir) x = rnd(rng, 0, 3);
           int sign = rnd(rng, 0, 5);
           vector<array<int, 5>> p(n);
           for (int i = 0; i < n; ++i)
           {
             for (int d = 0; d < 4; ++d)
               p[i][d] = dir[d] == 1 ? i : dir[d] == 2 ? -i : c(rng);
             p[i][4] = w(rng);
             if (!sign) p[i][4] = -abs(p[i][4]);
             if (sign > 2) p[i][4] = abs(p[i][4]);
           }
           ranges::shuffle(p, rng);
           record_case(p);
           CHECK(fast::dominance_chain(p) == dominance_chain(p));
         });
  stress("fast_parallel_kth",
         [](auto& rng)
         {
           int n = rnd(rng, 0, 40), m = n ? rnd(rng, 0, 40) : 0;
           int change = rnd(rng, 0, 4);
           if (!rnd(rng, 0, 9)) n = rnd(rng, 40, 200), m = rnd(rng, 40, 200);
           // 只比大小，数值到 1e18 也要对。
           int big = rnd(rng, 0, 4) ? 1 : M;
           Range c(rng);
           // 有时大半位置是同一个数，走多数元素那条切法。
           int same = c(rng) * big, often = rnd(rng, 0, 4);
           auto value = [&] { return rnd(rng, 1, 5) <= often ? same : c(rng) * big; };
           vector<int> a(n + 1);
           for (int& x : a) x = value();
           vector<array<int, 4>> ops(m);
           for (auto& t : ops)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             // 修改用什么字母都行。
             if (rnd(rng, 1, 4) <= change) t = {"CRM"[rnd(rng, 0, 2)], l, value(), 0};
             else t = {'Q', l, r, rnd(rng, 1, r - l + 1)};
           }
           record_case(a, ops);
           CHECK(fast::parallel_kth(a, ops) == parallel_kth(a, ops));
         });
}
