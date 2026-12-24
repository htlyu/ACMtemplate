#pragma push_macro("int")
#undef int
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#pragma pop_macro("int")

#ifndef ACM_MISC_ORDERED_BAG
#define ACM_MISC_ORDERED_BAG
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
#endif
