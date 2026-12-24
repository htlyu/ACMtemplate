// 读操作数 n 和 n 组 (op,x)。1 插入、2 删除一个、3 查排名、4 查第 x 小、5 前驱、6 后继。
// 删除不存在的值不改变集合，查询无解输出 None。
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;

#define int long long
using u64 = unsigned long long;

struct OrderedBag {
    using Key = pair<int, u64>;
    __gnu_pbds::tree<Key, __gnu_pbds::null_type, less<Key>, __gnu_pbds::rb_tree_tag,
                     __gnu_pbds::tree_order_statistics_node_update>
        tree;
    u64 id = 0;
    void insert(int x) { tree.insert({x, ++id}); }
    bool erase(int x) {
        auto p = tree.lower_bound({x, 0});
        if (p == tree.end() || p->first != x) return false;
        tree.erase(p);
        return true;
    }
    int rank(int x) const { return tree.order_of_key({x, 0}) + 1; }
    optional<int> kth(int k) const {
        if (u64(k) - 1 >= tree.size()) return nullopt;
        return tree.find_by_order(k - 1)->first;
    }
    optional<int> predecessor(int x) const {
        auto p = tree.lower_bound({x, 0});
        if (p == tree.begin()) return nullopt;
        return (--p)->first;
    }
    optional<int> successor(int x) const {
        auto p = tree.upper_bound({x, id});
        if (p == tree.end()) return nullopt;
        return p->first;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    OrderedBag a;
    while (n--) {
        int op, x;
        cin >> op >> x;
        if (op == 1)
            a.insert(x);
        else if (op == 2)
            a.erase(x);
        else {
            optional<int> ans;
            if (op == 3) ans = a.rank(x);
            if (op == 4) ans = a.kth(x);
            if (op == 5) ans = a.predecessor(x);
            if (op == 6) ans = a.successor(x);
            if (ans)
                cout << *ans << '\n';
            else
                cout << "None\n";
        }
    }
}
