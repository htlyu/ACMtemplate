#include "tests/test.hpp"
#include "algo/data_structure/rectangle_union.hpp"
void test()
{
  const int L = -1000000000, R = 1000000000, full = R - L;
  CHECK(rectangle_union_area({{R, L, L, R}}) == full * full);
  CHECK(rectangle_union_area(
            {{L, L, -1, R}, {0, R, -1, L}, {R, L, 0, R}, {R, L, 0, R}, {L, L, L, R}}) ==
        full * full);
  vector<array<int, 4>> same(65537, {L, 0, R, 1});
  CHECK(rectangle_union_area(same) == full);
}
