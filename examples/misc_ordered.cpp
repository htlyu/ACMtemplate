// 读操作数 n 和 n 组 (op,x)。1 插入、2 删除一个、3 查排名、4 查第 x 小、5 前驱、6 后继。
// 删除不存在的值不改变集合，查询无解输出 None。
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;

#define int long long

// 可以存重复数的有序集合，能查排名和第 k 小。
struct OrderedBag
{
  // 树里不能有相同的键，所以每个数配一个不同的编号。
  // 先比数值，再比编号。
  using Key = pair<int, int>;
  __gnu_pbds::tree<Key, __gnu_pbds::null_type, less<Key>, __gnu_pbds::rb_tree_tag,
                   __gnu_pbds::tree_order_statistics_node_update>
      tree;
  // id 是最近一次用掉的编号，第一个编号是 1。
  int id = 0;
  void insert(int x) { tree.insert({x, ++id}); }
  // 只删一个 x，没有 x 就返回 false。
  bool erase(int x)
  {
    // 编号都大于 0，所以 (x, 0) 排在所有 x 的前面。
    // 从这里往后的第一项若是 x，就删掉它。
    auto p = tree.lower_bound({x, 0});
    if (p == tree.end() || p->first != x) return false;
    tree.erase(p);
    return true;
  }
  // x 的排名，即比 x 小的个数加 1。order_of_key 数出有多少项更小。
  int rank(int x) const { return tree.order_of_key({x, 0}) + 1; }
  // 第 k 小。k 从 1 开始，树的名次从 0 开始，所以查的时候要减一。
  optional<int> kth(int k) const
  {
    if (k < 1 || k > ssize(tree)) return nullopt;
    return tree.find_by_order(k - 1)->first;
  }
  // 比 x 小的最大数：找到首个不小于 x 的项，前面那一项就是。
  optional<int> predecessor(int x) const
  {
    auto p = tree.lower_bound({x, 0});
    if (p == tree.begin()) return nullopt;
    return (--p)->first;
  }
  // 比 x 大的最小数。x 的编号都不超过 id，所以这里会跳过所有的 x。
  optional<int> successor(int x) const
  {
    auto p = tree.upper_bound({x, id});
    if (p == tree.end()) return nullopt;
    return p->first;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  cin >> n;
  OrderedBag a;
  while (n--)
  {
    int op, x;
    cin >> op >> x;
    if (op == 1) a.insert(x);
    else if (op == 2) a.erase(x);
    else
    {
      optional<int> ans;
      if (op == 3) ans = a.rank(x);
      if (op == 4) ans = a.kth(x);
      if (op == 5) ans = a.predecessor(x);
      if (op == 6) ans = a.successor(x);
      if (ans) cout << *ans << '\n';
      else cout << "None\n";
    }
  }
}
